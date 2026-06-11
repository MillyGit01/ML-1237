/********************************************************************
============================================================================
 Name        : RemoteInterfaceNissan.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : %{CurrentDate} %DATE%-%MONTH%-%YEAR%
 Copyright   : %YEAR% DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) %YEAR%, DSI+

All rights reserved.

Redistribution and use in source and/or binary forms, with or without
modification, are NOT permitted without specific prior written permission.

Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

Neither the name of DSI+ nor the names of its contributors
may be used to endorse or promote products derived from this
software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

********************************************************************/
#include "RemoteInterfaceNissan.h"
#include "ui_RemoteInterfaceNissan.h"

#include <QWebEngineView>
#include <QWebEngineProfile>
#include <QWebEngineSettings>
#include <QFileDialog>

#include <22-TcpComm/TCP_Client.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <09-RemoteInterface/RemoteInterface.h>

#include "RemoteInterfaceNissanSupport.h"
#include "nissancoremessage.h"
#include "DbManager.h"

#include <QTimer>
#include <QShortcut>
#include <QInputDialog>
#include <QThread>
#include "TCP_Server_Nissan.h"

/**
 * @brief RemoteInterfaceNissan::RemoteInterfaceNissan
 * Inicializa un servidor de RemoteInterface. Arranca también un navegador de Qt.
 * @param parent
 */
RemoteInterfaceNissan::RemoteInterfaceNissan(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::RemoteInterfaceNissan)
{
    ui->setupUi(this);

    QString path, config1, config2;
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("NissanCorePath#General#Configuration",&mAppPath);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Station1Config#General#Configuration",&mConfig1);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Station2Config#General#Configuration",&mConfig2);

    mStationProcess2 = new QProcess();
	mStationProcess2->setObjectName("Station2");
	connect(mStationProcess2,SIGNAL(stateChanged(QProcess::ProcessState)),this,
			SLOT(onStation2StateChanged(QProcess::ProcessState)));
	connect(mStationProcess2,SIGNAL(errorOccurred(QProcess::ProcessError)),this,
			SLOT(onStationErrorOcurred(QProcess::ProcessError)));
    onStartStation2();
    mStationProcess2->waitForStarted();

    QThread::msleep(5000);


    mStationProcess1 = new QProcess();
	mStationProcess1->setObjectName("Station1");
	connect(mStationProcess1,SIGNAL(stateChanged(QProcess::ProcessState)),this,
			SLOT(onStation1StateChanged(QProcess::ProcessState)));
	connect(mStationProcess1,SIGNAL(errorOccurred(QProcess::ProcessError)),this,
			SLOT(onStationErrorOcurred(QProcess::ProcessError)));
    onStartStation1();
    mStationProcess1->waitForStarted();


    this->secureRemoteInterface = false;
    const RemoteInterface::SecurityMode securityMode = this->secureRemoteInterface ? RemoteInterface::SecureMode : RemoteInterface::NonSecureMode;
    this->remoteInterface = std::make_unique<RemoteInterface>(securityMode);
    this->remoteInterface->SetAppData("RemoteInterfaceServerExample", "0.1");
    this->remoteInterface->StartServers();

    connect(this->remoteInterface.get(), &RemoteInterface::newDataFromClient,
            this, &RemoteInterfaceNissan::on_newControlCommand);

    connect(this->remoteInterface.get(), &RemoteInterface::newClientInterfaceReady,
            this, &RemoteInterfaceNissan::on_newClientInterfaceReady);

    this->setupBrowser();
    this->setupNissanCoreServer();

    this->shortcut = std::make_unique<QShortcut>(QKeySequence("Ctrl+d"), this->view.get());
    QObject::connect(this->shortcut.get(), &QShortcut::activated, [&]()
    {
        QString password = QInputDialog::getText(this,"Developer mode", "Insert admin password", QLineEdit::Password);
        if(password.compare("dsideveloper") == 0)
        {
            // Lanzar mensaje tcp para lanzar ui.

        }
        else
            QMessageBox::warning(this, "Contraseña incorrecta", "Contacte con el servicio técnico.", QMessageBox::Ok, QMessageBox::NoButton);
    });

	DbManager::setDatabase(this->remoteInterface->GetSqliteDb());

	QTimer::singleShot(7000, [&]() {
//		qDebug() << "Mandando pieza de prueba. Comente en produccion por favor ";
//		const auto part = std::make_shared<Part>();
//		part->datetime = QDateTime::currentDateTime();
//		part->reference = "TESTING INTERFACE";
//		part->description = "TESTING INTERFACE";
//		part->repeated = false;
//		part->aborted = false;
//		part->ok = false;
//		part->pattern = false;

//		Defect defect;
//		defect.depth = 123;
//		defect.diameter = 321;
//		defect.limitcontrol = false;
//		defect.pattern = false;
//		defect.pattern_defect_id = -1;
//		defect.result = false;
//		defect.type = "Porito";
//		defect.zone = "bruto";

//		part->defects << defect;

//		this->on_newDisk(part);

//		const auto testLog = std::make_shared<Log>();
//		testLog->datetime = QDateTime::currentDateTime();
//		testLog->logMessage = "nuevo log para ver como se inserta en modal";
//		testLog->type = status;
//		this->on_newLog(testLog);
	});
}

RemoteInterfaceNissan::~RemoteInterfaceNissan()
{
    delete ui;
    mStationProcess1->close();
    mStationProcess2->close();
    delete mStationProcess1;
	delete mStationProcess2;
}

void RemoteInterfaceNissan::sendPartContentsToOperario(const Part &part)
{
	// Primero limpiamos la visualización de cualquier defecto
	this->remoteInterface->ClearContainer(tabladefectos);
	this->remoteInterface->ClearContainer(tablamedidas);
	this->remoteInterface->ClearSchemaImages(schema1);
	this->remoteInterface->ClearSchemaImages(schema2);
	this->remoteInterface->ClearSchemaImages(schema3);

	QMap<QString, QList<QVariant>> xdefects, xmeasures, datadefects, datameasures;
	QSet<QString> defectsZones;  // Zonas de defectos a visualizar

	for (const auto &defect : part.defects) {
		xdefects[defecto_numero] << defect.number;
		datadefects[defecto_diametro] << QString::number(defect.diameter, 'f', 2);
		datadefects[defecto_zona] << defect.zone;
		datadefects[defecto_profundidad] << QString::number(defect.depth, 'f', 2);
		datadefects[defecto_resultado] << (defect.limitcontrol  ? "OK" : "NOK");
		datadefects[rowcolor] << (defect.limitcontrol ? ORANGE : RED);
		datadefects[defecto_tipo] << defect.type;

		if (!defect.limitcontrol) {
			defectsZones << defect.zone.toLower();
		}
	}

	for (const auto &measure : part.measurements) {
		xmeasures[medida_nombre] << measure.name;
		datameasures[medida_nominal] << measure.nominal;
		datameasures[medida_resultado] << (measure.result ? "OK" : "NOK");
		datameasures[medida_tol_inferior] << QString::number(measure.tolinferior, 'f', 2);
		datameasures[medida_tol_superior] << QString::number(measure.tolsuperior, 'f', 2);
		datameasures[medida_valor] << QString::number(measure.value, 'f', 2);
	}

	this->remoteInterface->SendData(xdefects, datadefects, false);
	this->remoteInterface->SendData(xmeasures, datameasures, true);
	this->remoteInterface->UpdateName(tabladefectos, QString(titulo_tabladefectos).arg(part.number));
	this->remoteInterface->UpdateName(tablamedidas, QString(titulo_tablamedidas).arg(part.number));

	this->displayDefectsZone(defectsZones, part.number, operario);
}

int RemoteInterfaceNissan::newLot(QString newLot)
{
	if (newLot == "" || newLot == nullptr) {
		DSI_LOG_WARNING(TR("Nombre de nuevo lote nulo."));
		return -1;
	}

	const int newLotId = DbManager::insertNewLot(newLot);
	if (newLotId > 0) {
		const int currentLotId = DbManager::readProductionVariable(current_lot_id).toInt();
		DbManager::writeProductionVariable(previous_lot_id, QString::number(currentLotId));
		DbManager::writeProductionVariable(current_lot_id, QString::number(newLotId));

		this->clearClient(operario);
	} else if (newLotId == -2) {
		const QString alertMessage = "El lote " + newLot +  " ya existe. Por favor escriba uno nuevo o contacte con el administrador.";
		this->remoteInterface->SendAlert(alertMessage, operario);
	}

	return 0;
}

void RemoteInterfaceNissan::mapZoneParametersToWidgets(QList<Criterion> zoneParametersList, QMap<QString, bool> &checkBoxStates, QMap<QString, QString> &inputContents)
{
    for (auto zoneParameters : zoneParametersList) {
		const QString name = zoneParameters.name;
		const bool enabled = zoneParameters.enabled;
		const QString diameter = QString::number(zoneParameters.diameter, 'f', 2);
		const QString depth = QString::number(zoneParameters.depth, 'f', 2);
		if (name == diametro_externo) {
			checkBoxStates[checkBoxDiametroExterno] = enabled;
			inputContents[inputDiametroExterno_diameter] = diameter;
			inputContents[inputDiametroExterno_depth] = depth;
		} else if (name == pista_superior) {
			checkBoxStates[checkBoxPistaSuperior] = enabled;
			inputContents[inputPistaSuperior_diameter] = diameter;
			inputContents[inputPistaSuperior_depth] = depth;
		} else if (name == judder) {
			checkBoxStates[checkBoxJudder] = enabled;
			inputContents[inputJudder_diameter] = diameter;
			inputContents[inputJudder_depth] = depth;
		} else if (name == exterior_sombrero) {
			checkBoxStates[checkBoxExteriorSombrero] = enabled;
			inputContents[inputExteriorSombrero_diameter] = diameter;
			inputContents[inputExteriorSombrero_depth] = depth;
		} else if (name == cara_amarre_rueda) {
			checkBoxStates[checkBoxCaraAmarreRueda] = enabled;
			inputContents[inputCaraAmarreRueda_diameter] = diameter;
			inputContents[inputCaraAmarreRueda_depth] = depth;
		} else if (name == diametro_encaste) {
			checkBoxStates[checkBoxDiametroEncaste] = enabled;
			inputContents[inputDiametroEncaste_diameter] = diameter;
			inputContents[inputDiametroEncaste_depth] = depth;
		} else if (name == pista_inferior) {
			checkBoxStates[checkBoxPistaInferior] = enabled;
			inputContents[inputPistaInferior_diameter] = diameter;
			inputContents[inputPistaInferior_depth] = depth;
		} else if (name == diametro_interior_sombrero) {
			checkBoxStates[checkBoxDiametroInteriorSombrero] = enabled;
			inputContents[inputDiametroInteriorSombrero_diameter] = diameter;
			inputContents[inputDiametroInteriorSombrero_depth] = depth;
		} else if (name == diametro_interior_pista) {
			checkBoxStates[checkBoxDiametroInteriorPista] = enabled;
			inputContents[inputDiametroInteriorPista_diameter] = diameter;
			inputContents[inputDiametroInteriorPista_depth] = depth;
		} else if (name == bruto) {
			checkBoxStates[checkBoxBruto] = enabled;
			inputContents[inputBruto_diameter] = diameter;
			inputContents[inputBruto_depth] = depth;
		} else if (name == cara_amarre_cubo) {
			checkBoxStates[checkBoxCaraAmarreCubo] = enabled;
			inputContents[inputCaraAmarreCubo_diameter] = diameter;
			inputContents[inputCaraAmarreCubo_depth] = depth;
        }
    }
}

void RemoteInterfaceNissan::readCriterionsFromDatabase()
{
    QMap<QString, bool> checkBoxStates;
    QMap<QString, QString> inputContents;

	const QList<Criterion> zoneParametersList = DbManager::readCriterions();

    this->mapZoneParametersToWidgets(zoneParametersList, checkBoxStates, inputContents);
    this->remoteInterface->SetCheckBoxStates(checkBoxStates);
    this->remoteInterface->SetInputContents(inputContents);
}

void RemoteInterfaceNissan::writeCriterionsToDatabaseAndNissanCores(const QMap<QString, QString> controls)
{
    QList<std::shared_ptr<Criterion>> criterions;

    const auto updateCriterion = [&] (QString commandName, QString enabledCommand, QString diameterCommand, QString depthCommand) {
		Criterion criterion;
		criterion.criterionId = 0;  // Por ahora este id aquí no haría nada
		criterion.name = commandName.toLower();
		criterion.enabled = controls[enabledCommand].toLower() == "true";
		criterion.diameter = controls[diameterCommand].toFloat();
		criterion.depth = controls[depthCommand].toFloat();

		DbManager::updateCriterion(criterion);  // Por ahora solamente actualizamos, no insertamos si no existe
		criterions << std::make_shared<Criterion>(criterion);
    };

	updateCriterion(diametro_externo, enabledDiametroExterno, diameterDiametroExterno, depthDiametroExterno);
	updateCriterion(pista_superior, enabledPistaSuperior, diameterPistaSuperior, depthPistaSuperior);
	updateCriterion(judder, enabledJudder, diameterJudder, depthJudder);
	updateCriterion(exterior_sombrero, enabledExteriorSombrero, diameterExteriorSombrero, depthExteriorSombrero);
	updateCriterion(cara_amarre_rueda, enabledCaraAmarreRueda, diameterCaraAmarreRueda, depthCaraAmarreRueda);
	updateCriterion(diametro_encaste, enabledDiametroEncaste, diameterDiametroEncaste, depthDiametroEncaste);
	updateCriterion(pista_inferior, enabledPistaInferior, diameterPistaInferior, depthPistaInferior);
	updateCriterion(diametro_interior_sombrero, enabledDiametroInteriorSombrero, diameterDiametroInteriorSombrero, depthDiametroInteriorSombrero);
	updateCriterion(diametro_interior_pista, enabledDiametroInteriorPista, diameterDiametroInteriorPista, depthDiametroInteriorPista);
	updateCriterion(bruto, enabledBruto, diameterBruto, depthBruto);
	updateCriterion(cara_amarre_cubo, enabledCaraAmarreCubo, diameterCaraAmarreCubo, depthCaraAmarreCubo);

    this->m_server->sendCriterions(criterions);
}

void RemoteInterfaceNissan::setupBrowser()
{
    // Creación de un navegador que en el que se pueda visualizar la interfaz
    this->view = std::make_unique<QWebEngineView>();
    connect(this->view.get(), &QObject::destroyed, [&]() {
        DSI_LOG_1(TR("Se cierra la ventana del navegador y por tanto terminamos programa."));
        this->destroy();
        exit(0);
    });
    this->view->page()->profile()->clearHttpCache();
    this->view->page()->settings()->setAttribute(QWebEngineSettings::AutoLoadImages, true);
    const QString webServerIp = "127.0.0.1";
    const uint webServerPort = 8080;
    const QString http = this->secureRemoteInterface ? "https" : "http";
    this->webServerUrl = http + "://" + webServerIp + ":" + QString::number(webServerPort); // Insertar aquí la ip del servidor dentro de la red (ver ifconfig en terminal)
    this->view->load(QString(""));  // Parece que es necesario cargar algo para que se muestre la ventana
//    this->view->showMaximized();
	this->view->showFullScreen();
    // Manejo de descargas para el navegador
    connect(this->view->page()->profile(), &QWebEngineProfile::downloadRequested, [&] (QWebEngineDownloadItem *download) {
        // Abre un diálogo de guardado cuando el navegador de Qt inicia una descarga de archivo.
        // La descarga se da cuando el usuario clica en un botón de guardar en formato CSV.
        // El diálogo de guardado puede dar problemas,
        // en las opciones suele ir bien con QFileDialog::DontUseNativeDialog|QFileDialog::ShowDirsOnly
        // puede fallar a veces, parece que es un bug de qt o del sistema operativo...
        // al actualizar xubuntu parece que ya desaparece el problema
        const QString path = QFileDialog::getSaveFileName(this, "Guardar como", download->path(), nullptr, nullptr, QFileDialog::DontUseNativeDialog|QFileDialog::ShowDirsOnly);
        if (path.isEmpty())
            return;

        download->setPath(path);
        download->accept();
    });
    QTimer::singleShot(500, [&] {this->view->load(this->webServerUrl);});
    QTimer::singleShot(2000, [&] {this->view->page()->runJavaScript("SendRemoteInterfaceLoginOperario();");});
}

void RemoteInterfaceNissan::setupNissanCoreServer()
{
    const QString nissanCoreServerIp = "127.0.0.1";
    const uint nissanCoreServerPort = 8765;

    this->m_client = std::make_unique<TCP_Client>();
    this->m_server = std::make_unique<TCP_Server_Nissan>();

    connect(this->m_server.get(), &TCP_Server_Nissan::sendDisk, this, &RemoteInterfaceNissan::on_newDisk);
    connect(this->m_server.get(), &TCP_Server_Nissan::sendLog, this, &RemoteInterfaceNissan::on_newLog);
    connect(this->m_server.get(), &TCP_Server_Nissan::sendNewLot, this, &RemoteInterfaceNissan::on_newLot);
    connect(this->m_server.get(), &TCP_Server_Nissan::sendCurrentCriterions, this, &RemoteInterfaceNissan::on_newCurrentCriterions);
	connect(this->m_server.get(), &TCP_Server_Nissan::sendResetOperarioCounters, this, &RemoteInterfaceNissan::on_resetOperarioCounters);
//TODO: AQUI HACER UN CONNECT
    this->m_server->openServer(QHostAddress::Any, nissanCoreServerPort);
    this->m_client->openClient(QHostAddress(nissanCoreServerIp), nissanCoreServerPort);  // Este cliente solo es de simulación, quitar en producción...
}

void RemoteInterfaceNissan::displayDefectsZone(const QSet<QString> &defectsZoneNames, const int diskNumber, QString user)
{
	if (user != operario && user != admin) {
		return;
	}
	const QString schema_1 = user == admin ? schema1hist : schema1;
	const QString schema_2 = user == admin ? schema2hist : schema2;
	const QString schema_3 = user == admin ? schema3hist : schema3;

	this->remoteInterface->UpdateName(schema_1, QString(titulo_schema1).arg(diskNumber));
	this->remoteInterface->UpdateName(schema_2, QString(titulo_schema2).arg(diskNumber));
	this->remoteInterface->UpdateName(schema_3, QString(titulo_schema3).arg(diskNumber));

	for (const QString &nameZone : defectsZoneNames) {
		if (nameZone.startsWith(diametro_externo))
		{
			this->remoteInterface->DisplaySchemaImage(schema_1, img0_DiametroExterno);
			this->remoteInterface->DisplaySchemaImage(schema_2, img1_DiametroExterno);
		}
		else if (nameZone.startsWith(pista_superior))
		{
			this->remoteInterface->DisplaySchemaImage(schema_1, img0_PistaSuperior);
		}
		else if (nameZone.startsWith(judder))
		{
			this->remoteInterface->DisplaySchemaImage(schema_1, img0_Judder);
		}
		else if (nameZone.startsWith(exterior_sombrero))
		{
			this->remoteInterface->DisplaySchemaImage(schema_1, img0_ExteriorSombrero);
		}
		else if (nameZone.startsWith(cara_amarre_rueda))
		{
			this->remoteInterface->DisplaySchemaImage(schema_1, img0_CaraAmarreRueda);
		}
		else if (nameZone.startsWith(diametro_encaste))
		{
			this->remoteInterface->DisplaySchemaImage(schema_1, img0_DiametroEncaste);
			this->remoteInterface->DisplaySchemaImage(schema_2, img1_DiametroEncaste);
		}
		else if (nameZone.startsWith(pista_inferior))
		{
			this->remoteInterface->DisplaySchemaImage(schema_2, img1_PistaInferior);
		}
		else if (nameZone.startsWith(diametro_interior_sombrero))
		{
			this->remoteInterface->DisplaySchemaImage(schema_2, img1_DiametroInteriorSombrero);
		}
		else if (nameZone.startsWith(diametro_interior_pista))
		{
			this->remoteInterface->DisplaySchemaImage(schema_2, img1_DiametroInteriorPista);
		}
		else if (nameZone.startsWith(bruto))
		{
			this->remoteInterface->DisplaySchemaImage(schema_2, img1_Bruto);
		}
		else if (nameZone.startsWith(cara_amarre_cubo))
		{
			this->remoteInterface->DisplaySchemaImage(schema_2, img1_CaraAmarreCubo);
		}
	}
}

void RemoteInterfaceNissan::clearClient(const QString user)
{
	const int currentLotId = DbManager::readProductionVariable(current_lot_id).toInt();
	const QString currentLotName = DbManager::readLotName(currentLotId);

    if (user != operario && user != admin) {
        return;
    }

	if (user == operario) {
		this->remoteInterface->ClearContainer(tabladiscos);
		this->remoteInterface->UpdateName(tabladiscos, QString(titulo_tabladiscos).arg(currentLotName));
		this->remoteInterface->ClearContainer(tabladefectos);
		this->remoteInterface->UpdateName(tabladefectos, QString(titulo_tabladefectos).arg("-"));
		this->remoteInterface->ClearContainer(tablamedidas);
		this->remoteInterface->UpdateName(tablamedidas, QString(titulo_tablamedidas).arg("-"));
		this->remoteInterface->ClearSchemaImages(schema1);
		this->remoteInterface->ClearSchemaImages(schema2);
		this->remoteInterface->ClearSchemaImages(schema3);
		this->remoteInterface->UpdateName(schema1, QString(titulo_schema1).arg("-"));
		this->remoteInterface->UpdateName(schema2, QString(titulo_schema2).arg("-"));
		this->remoteInterface->UpdateName(schema3, QString(titulo_schema3).arg("-"));
		this->remoteInterface->ClearContainer(tabladefectospatron);
		this->remoteInterface->UpdateName(tabladefectospatron, titulo_tabladefectospatron);
		this->remoteInterface->ClearSchemaImages(schemapatron);
		this->remoteInterface->UpdateName(schemapatron, QString(titulo_schemapatron).arg("-"));

	} else if (user == admin) {
		this->remoteInterface->ClearContainer(tabladiscoshist);
		this->remoteInterface->ClearContainer(tablaloteshist);
		this->remoteInterface->UpdateName(tablaloteshist, titulo_tablalotes);
		this->remoteInterface->UpdateName(tabladiscoshist, QString(titulo_tabladiscos).arg("-"));
		this->remoteInterface->ClearContainer(tabladiscospatronhist);
		this->remoteInterface->UpdateName(tabladiscospatronhist, titulo_tabladiscospatron);
		this->remoteInterface->ClearContainer(tabladefectoshist);
		this->remoteInterface->UpdateName(tabladefectoshist, QString(titulo_tabladefectos).arg("-"));
		this->remoteInterface->ClearContainer(tablamedidashist);
		this->remoteInterface->UpdateName(tablamedidashist, QString(titulo_tablamedidas).arg("-"));
		this->remoteInterface->ClearSchemaImages(schema1hist);
		this->remoteInterface->ClearSchemaImages(schema2hist);
		this->remoteInterface->ClearSchemaImages(schema3hist);
		this->remoteInterface->UpdateName(schema1hist, QString(titulo_schema1).arg("-"));
		this->remoteInterface->UpdateName(schema2hist, QString(titulo_schema2).arg("-"));
		this->remoteInterface->UpdateName(schema3hist, QString(titulo_schema3).arg("-"));
		this->remoteInterface->ClearContainer(tabladefectospatronhist);
		this->remoteInterface->UpdateName(tabladefectospatronhist, titulo_tabladefectospatron);
		this->remoteInterface->ClearSchemaImages(schemapatronhist);
		this->remoteInterface->UpdateName(schemapatronhist, QString(titulo_schemapatron).arg("-"));
	}
}

void RemoteInterfaceNissan::updateOperarioCounters()
{
	const QString lastResetOperarioCountersStr = DbManager::readProductionVariable(last_reset_operario_counter);
	QDateTime lastResetOperarioCounters = ::currentDateTimeTodayStart();
	if (lastResetOperarioCountersStr != "") {
		 lastResetOperarioCounters = QDateTime::fromString(lastResetOperarioCountersStr, DATETIME_FORMAT);
	}
	const QDateTime now = QDateTime::currentDateTime();

	const int totalOk = DbManager::readOkFromDateTimeInterval(lastResetOperarioCounters, now);
	const int totalNok = DbManager::readNokFromDateTimeInterval(lastResetOperarioCounters, now);
	const int totalInspected = DbManager::readTotalFromDateTimeInterval(lastResetOperarioCounters, now);
	const int totalAborted = DbManager::readAbortedFromDateTimeInterval(lastResetOperarioCounters, now);
	QMap<QString, QString> inputContents;
	inputContents[input_discos_ok] = QString::number(totalOk);
	inputContents[input_discos_nok] = QString::number(totalNok);
	inputContents[input_discos_inspeccionados] = QString::number(totalInspected);
	inputContents[input_discos_abortados] = QString::number(totalAborted);
	this->remoteInterface->SetInputContents(inputContents);
	this->remoteInterface->UpdateName(schemaproduccion, QString(titulo_schemaproduccion).arg(lastResetOperarioCounters.toString(DATETIME_FORMAT)));
}

QString RemoteInterfaceNissan::generateCsvReport(const int lotId, const QString &user)
{
	QString csvContents;
	QStringList partsAndDefectsCsvReport = DbManager::generateCsvReportOfPartsAndDefects(lotId);
	if (partsAndDefectsCsvReport.size() == 0)
	{
		DSI_LOG_ERROR(TR("No hay piezas para el informe de piezas y defectos que solicita el usuario %1").arg(user));
		csvContents = "No hay piezas para el informe de piezas y defectos.";
	}
	else
	{
		// Si eso sacar las piezas totales del mismo metodo DbManager::generateCsvReportOfPartsAndDefects
		partsAndDefectsCsvReport[0] += "\t\t\t\tPiezasOK\tPiezasNOK\tPiezasTotal\tPiezasAbortadas";
		const int nPartsOk = DbManager::readOkFromLot(lotId);
		const int nPartsNok = DbManager::readNokFromLot(lotId);
		const int nPartsTotal = DbManager::readTotalFromLot(lotId);
		const int nPartsAborted = DbManager::readAbortedFromLot(lotId);
		partsAndDefectsCsvReport[1] += QString("\t\t\t\t%1\t%2\t%3\t%4")
			.arg(QString::number(nPartsOk))
			.arg(QString::number(nPartsNok))
			.arg(QString::number(nPartsTotal))
			.arg(QString::number(nPartsAborted))
		;
		csvContents = partsAndDefectsCsvReport.join("\n");
	}
	return csvContents;
}

void RemoteInterfaceNissan::resetStations()
{

}

/**
 * @brief RemoteInterfaceNissan::onNewControlCommand Trata la llegada de comandos desde un cliente
 * @param controls - QMap de parejas (commandId, valorComando)
 */

void RemoteInterfaceNissan::on_newControlCommand(QMap<QString, QString> controls)
{
	const int currentLotId = DbManager::readProductionVariable(current_lot_id).toInt();
	const QString currentLotName = DbManager::readLotName(currentLotId);

	// Se recomienda recorrer las claves del QMap en busca del id del comando,
	// y recoger el valor asociado al comando, si es necesario

	for (QString commandId : controls.keys()) {
		if (commandId == comandoDisco) {
			const QString rowValues = controls[commandId];
			const int partId = this->remoteInterface->GetValueFromRow("Id", rowValues).toInt();
			this->remoteInterface->SelectTableRow(tabladiscos, QString::number(partId));
			// Cuando el usuario pulsa sobre una fila de la tabla "Discos", recogemos datos de la base de datos y los enviamos.
			const Part part = DbManager::readPart(partId);
			this->sendPartContentsToOperario(part);
		} else if (commandId == comandoLoteHist) {
			this->remoteInterface->ClearContainer(tabladiscoshist);

			// Cuando el usuario admin clica en la tabla interactiva de lotes
			const QString rowValues = controls[commandId];
			const QString histLotId = this->remoteInterface->GetValueFromRow("Id", rowValues);
			const QString histLotName = DbManager::readLotName(histLotId.toInt());
			this->remoteInterface->SelectTableRow(tablaloteshist, histLotId);
			// Limpiamos la visualización de cualquier defecto
			this->remoteInterface->ClearContainer(tabladefectoshist);
			this->remoteInterface->ClearContainer(tablamedidashist);
			this->remoteInterface->ClearSchemaImages(schema1hist);
			this->remoteInterface->ClearSchemaImages(schema2hist);
			this->remoteInterface->ClearSchemaImages(schema3hist);

			DbManager::writeProductionVariable(current_hist_lot_id, histLotId);

			const QList<Part> parts = DbManager::readLot(histLotId.toInt());
			// Leemos los discos del lote correspondiente.
			QMap<QString, QList<QVariant>> disk, dataDisk;

			for (const auto &part : parts) {
				disk[part_id_hist] << part.partId;
				dataDisk[part_numero_hist] << part.number;
				dataDisk[part_datetime_hist] << part.datetime.toString(DATETIME_FORMAT);
				dataDisk[part_referencia_hist] << part.reference;
				dataDisk[part_repetido_hist] << (part.repeated ? "SÍ" : "NO");
				dataDisk[part_resultado_hist] << (part.ok ? "OK" : "NOK");
				dataDisk[part_abortado_hist] << (part.aborted ? "SÍ" : "NO");
				dataDisk[rowcolor] << (part.pattern ? BLUE : (part.aborted ? GREY : (part.ok ? GREEN : RED)));
			}

			this->remoteInterface->SendData(disk, dataDisk, true);
			this->remoteInterface->UpdateName(tabladiscoshist, QString(titulo_tabladiscos).arg(histLotName));
			this->remoteInterface->UpdateName(tabladefectoshist, QString(titulo_tabladefectos).arg("-"));
			this->remoteInterface->UpdateName(tablamedidashist, QString(titulo_tablamedidas).arg("-"));

			this->remoteInterface->UpdateName(schema1hist, QString(titulo_schema1).arg("-"));
			this->remoteInterface->UpdateName(schema2hist, QString(titulo_schema2).arg("-"));
			this->remoteInterface->UpdateName(schema3hist, QString(titulo_schema3).arg("-"));
		} else if (commandId == comandoDiscoHist) {
			const int currentHistLotId = DbManager::readProductionVariable(current_hist_lot_id).toInt();
			if (currentHistLotId <= 0) {return;}

			// Cuando el usuario clica sobre ...
			const QString rowValues = controls[commandId];
			const int partId =  this->remoteInterface->GetValueFromRow("Id", rowValues).toInt();
			this->remoteInterface->SelectTableRow(tabladiscoshist, QString::number(partId));
			this->remoteInterface->ClearContainer(tabladefectoshist);
			this->remoteInterface->ClearContainer(tablamedidashist);
			this->remoteInterface->ClearSchemaImages(schema1hist);
			this->remoteInterface->ClearSchemaImages(schema2hist);
			this->remoteInterface->ClearSchemaImages(schema3hist);
			QSet<QString> defectsZones;  // Zonas de defectos a visualizar

			QMap<QString, QList<QVariant>> defectIds, dataDefect;
			QMap<QString, QList<QVariant>> measureIds, dataMeasure;

			const Part part = DbManager::readPart(partId);

			for (const auto &defect : part.defects) {
				defectIds[defecto_numero_hist] << defect.number;
				dataDefect[defecto_diametro_hist] << QString::number(defect.diameter, 'f', 2);
				dataDefect[defecto_zona_hist] << defect.zone;
				dataDefect[defecto_profundidad_hist] << QString::number(defect.depth, 'f', 2);
				dataDefect[defecto_resultado_hist] << (defect.limitcontrol ? "OK" : "NOK");
				dataDefect[defecto_tipo_hist] << defect.type;
				dataDefect[rowcolor] << (defect.limitcontrol ? ORANGE : RED);

				if (!defect.limitcontrol) {
					defectsZones << defect.zone.toLower();
				}
			}

			for (const auto &measure : part.measurements) {
				measureIds[medida_numero_hist] << measure.number;
				dataMeasure[medida_nominal_hist] << QString::number(measure.nominal, 'f', 2);
				dataMeasure[medida_resultado_hist] << (measure.result ? "OK" : "NOK");
				dataMeasure[medida_tol_inferior_hist] << QString::number(measure.tolinferior, 'f', 2);
				dataMeasure[medida_tol_superior_hist] << QString::number(measure.tolsuperior, 'f', 2);
				dataMeasure[medida_valor_hist] << QString::number(measure.value, 'f', 2);
				dataMeasure[rowcolor] << (measure.result ? GREEN : RED);
			}

			this->remoteInterface->SendData(defectIds, dataDefect, true);
			this->remoteInterface->UpdateName(tabladefectoshist, QString(titulo_tabladefectos).arg(part.number));
			this->remoteInterface->SendData(measureIds, dataMeasure, true);
			this->remoteInterface->UpdateName(tablamedidashist, QString(titulo_tablamedidas).arg(part.number));

			this->displayDefectsZone(defectsZones, part.number, admin);

		} else if (commandId == comandoLote) {
			QMap<QString, QString> inputContents;
			inputContents[inputLote] = "";
			this->remoteInterface->SetInputContents(inputContents);
			// Cuando el usuario introduce un nuevo número de lote, esto pasa...
			const QString lot = controls[commandId];
			this->newLot(lot);
		} else if (commandId == comandoDiscoPatronHist) {
			const QString rowValues = controls[commandId];
			const int partId = this->remoteInterface->GetValueFromRow("Id", rowValues).toInt();
			const Part part = DbManager::readPart(partId);

			if (!part.pattern) {
				DSI_LOG_WARNING(TR("comandoDiscoPatronHist se ha leído pieza que no es patrón"));
			}

			QMap<QString, QList<QVariant>> idDefectPattern, defectsPatternData;
			this->remoteInterface->ClearSchemaImages(schemapatronhist);
			QSet<int> patternDefectIds;

			for (const auto &defect : part.defects) {
				idDefectPattern[defecto_numero_patron_hist] << defect.number;
				defectsPatternData[defecto_tipo_patron_hist] << defect.type;
				defectsPatternData[defecto_zona_patron_hist] << defect.zone;
				defectsPatternData[defecto_diametro_patron_hist] << QString::number(defect.diameter, 'f', 2);
				defectsPatternData[defecto_profundidad_patron_hist] << QString::number(defect.depth, 'f', 2);
				defectsPatternData[defecto_resultado_patron_hist] << (defect.limitcontrol ? "OK" : "NOK");
				const QString color = defect.limitcontrol ? ORANGE : RED;
				defectsPatternData[rowcolor] << (defect.pattern ? BLUE : color);
				defectsPatternData[defecto_marcado_patron_hist] << (defect.pattern ? "true" : "false");
				defectsPatternData[defecto_patron_id_patron_hist] << defect.pattern_defect_id;

				if (defect.pattern) {
					if (defect.pattern_defect_id != -1) {
						patternDefectIds << defect.pattern_defect_id;
						this->remoteInterface->DisplaySchemaImage(schemapatronhist, QString(defecto_patron).arg(defect.pattern_defect_id));
					}
				}
			}

			if (patternDefectIds.size() >= 10) {
				this->remoteInterface->DisplaySchemaImage(schemapatronhist, resultado_patron_ok);
			} else {
				this->remoteInterface->DisplaySchemaImage(schemapatronhist, resultado_patron_nok);
			}
			this->remoteInterface->SendData(idDefectPattern, defectsPatternData, true);
			this->remoteInterface->UpdateName(tabladefectospatronhist, QString(titulo_tabladefectospatron));
			this->remoteInterface->UpdateName(schemapatronhist, QString(titulo_schemapatron).arg(part.datetime.toString(DATETIME_FORMAT)));
		} else if (commandId == comandoContinuarLoteAnterior) {
			QMap<QString, QString> inputContents;
			inputContents[inputLote] = "";
			this->remoteInterface->SetInputContents(inputContents);

			const int previousLotId = DbManager::readProductionVariable(previous_lot_id).toInt();
			const int currentLotId = DbManager::readProductionVariable(current_lot_id).toInt();

			DbManager::writeProductionVariable(previous_lot_id, QString::number(currentLotId));
			DbManager::writeProductionVariable(current_lot_id, QString::number(previousLotId));

			// Volvemos a cargar operario...
			this->on_newClientInterfaceReady(operario);
		} else if (commandId == comandoActualizarZonasEscaneo) {
			this->writeCriterionsToDatabaseAndNissanCores(controls);
		} else if (commandId == comandoDescartarCambios) {
			this->readCriterionsFromDatabase();
		}
		else if (commandId == tabladiscos_informe)
		{
			const int lotId = DbManager::readProductionVariable(current_lot_id).toInt();
			const QString lotName = DbManager::readLotName(lotId);
			const QString csvContents = this->generateCsvReport(lotId, operario);
			const QString csvFileContents = "data:text/csv;charset=utf-8," + csvContents;
			const QString csvFileName = QString("Informe_Lote_%1.csv").arg(lotName).remove("/").remove(":");
			this->remoteInterface->SendSaveFile(csvFileName, csvFileContents, operario);
		}
		else if (commandId == tabladiscoshist_informe)
		{
			const int lotId = DbManager::readProductionVariable(current_hist_lot_id).toInt();
			const QString lotName = DbManager::readLotName(lotId);
			const QString csvContents = this->generateCsvReport(lotId, admin);
			const QString csvFileContents = "data:text/csv;charset=utf-8," + csvContents;
			const QString csvFileName = QString("Informe_Lote_%1.csv").arg(lotName).remove("/").remove(":");
			this->remoteInterface->SendSaveFile(csvFileName, csvFileContents, admin);
		}
	}
}

void RemoteInterfaceNissan::on_newClientInterfaceReady(QString user)
{
	const int currentLotId = DbManager::readProductionVariable(current_lot_id).toInt();
	const QString currentLotName = DbManager::readLotName(currentLotId);

	QString logStatus, logWarning, logError;

	// Llenamos la tabla con los discos del lote actual en la interfaz de operario
	if (user == operario) {
		this->clearClient(operario);

		QMap<QString, QList<QVariant>> diskId, dataDisk;

		Part lastPart;
		const QList<Part> parts = DbManager::readLot(currentLotId, lastPart, 1000);

		for (const auto &part : parts) {
			diskId[part_id] << part.partId;
			dataDisk[part_numero] << part.number;
			dataDisk[part_datetime] << part.datetime.toString(DATETIME_FORMAT);
			dataDisk[part_referencia] << part.reference;
			dataDisk[part_repetido] << (part.repeated ? "SÍ" : "NO");
			dataDisk[part_resultado] << (part.ok ? "OK" : "NOK");
			dataDisk[part_abortado] << (part.aborted ? "SÍ" : "NO");
			dataDisk[rowcolor] << (part.pattern ? BLUE : (part.aborted ? GREY : (part.ok ? GREEN : RED)));
		}
		this->remoteInterface->SendData(diskId, dataDisk, true);

		// Enviamos defectos y medidas del último disco
		QSet<QString> defectsZones;  // Zonas de defectos a visualizar
		QMap<QString, QList<QVariant>> xdefects, datadefects, xmeasures, datameasures;
		for (const auto &defect : lastPart.defects) {
			xdefects[defecto_numero] << defect.number;
			datadefects[defecto_diametro] << QString::number(defect.diameter, 'f', 2);
			datadefects[defecto_zona] << defect.zone;
			datadefects[defecto_profundidad] << QString::number(defect.depth, 'f', 2);
			datadefects[defecto_resultado] << (defect.limitcontrol  ? "OK" : "NOK");
			datadefects[rowcolor] << (defect.limitcontrol ? ORANGE : RED);
			datadefects[defecto_tipo] << defect.type;

			if (!defect.limitcontrol) {
				defectsZones << defect.zone.toLower();
			}
		}

		for (const auto &measure : lastPart.measurements) {
			xmeasures[medida_nombre] << measure.name;
			datameasures[medida_nominal] << measure.nominal;
			datameasures[medida_resultado] << (measure.result ? "OK" : "NOK");
			datameasures[medida_tol_inferior] << QString::number(measure.tolinferior, 'f', 2);
			datameasures[medida_tol_superior] << QString::number(measure.tolsuperior, 'f', 2);
			datameasures[medida_valor] << QString::number(measure.value, 'f', 2);
		}

		if (parts.size()) {
			this->remoteInterface->SendData(xdefects, datadefects, false);
			this->remoteInterface->SendData(xmeasures, datameasures, true);
			this->remoteInterface->UpdateName(tabladefectos, QString(titulo_tabladefectos).arg(lastPart.number));
			this->remoteInterface->UpdateName(tablamedidas, QString(titulo_tablamedidas).arg(lastPart.number));

			this->displayDefectsZone(defectsZones, lastPart.number, operario);
			// Dejamos sombreada la fila en la tabla de piezas
			this->remoteInterface->SelectTableRow(tabladiscos, QString::number(lastPart.partId));

			// Enviamos el último disco patrón
			const Part lastPatternPart = DbManager::readLastPatternPart(currentLotId);  // Pasar -1 si lo que se desea es ver el último disco patrón de todos los tiempos

			if (lastPatternPart.pattern) {  // Si es false es que no hay en la bbdd un disco patrón
				this->remoteInterface->ClearSchemaImages(schemapatron);

				QSet<int> patternDefectIds;
				QMap<QString, QList<QVariant>> idDefectPattern, defectsPatternData;
				for (const auto &defect : lastPatternPart.defects) {
					idDefectPattern[defecto_numero_patron] << defect.number;
					defectsPatternData[defecto_tipo_patron] << defect.type;
					defectsPatternData[defecto_zona_patron] << defect.zone;
					defectsPatternData[defecto_diametro_patron] << QString::number(defect.diameter, 'f', 2);
					defectsPatternData[defecto_profundidad_patron] << QString::number(defect.depth, 'f', 2);
					defectsPatternData[defecto_resultado_patron] << (defect.limitcontrol ? "OK" : "NOK");
					const QString color = defect.limitcontrol ? ORANGE : RED;
					defectsPatternData[rowcolor] << (defect.pattern ? BLUE : color);
					defectsPatternData[defecto_marcado_patron] << (defect.pattern ? "SÍ" : "NO");
					defectsPatternData[defecto_patron_id_patron] << defect.pattern_defect_id;  // Posiblemente innecesario

					if (defect.pattern) {
						patternDefectIds << defect.pattern_defect_id;
						this->remoteInterface->DisplaySchemaImage(schemapatron, QString(defecto_patron).arg(defect.pattern_defect_id));
					}
				}

				this->remoteInterface->SendData(idDefectPattern, defectsPatternData, true);
				this->remoteInterface->UpdateName(tabladefectospatron, QString(titulo_tabladefectospatron));
				this->remoteInterface->UpdateName(schemapatron, QString(titulo_schemapatron).arg(lastPatternPart.datetime.toString(DATETIME_FORMAT)));


				if (patternDefectIds.size() >= 10) {
					this->remoteInterface->DisplaySchemaImage(schemapatron, resultado_patron_ok);
				} else if (lastPatternPart.pattern) {
					this->remoteInterface->DisplaySchemaImage(schemapatron, resultado_patron_nok);
				}
			}
		}
		this->updateOperarioCounters();

		logStatus = log_status_operario;
		logWarning = log_warning_operario;
		logError = log_error_operario;
	} else if (user == admin) {
		this->clearClient(admin);

		// Llenamos la tabla de lotes con el histórico de lotes
		QMap<QString, QList<QVariant>> idLot, dataLot;
		const QList<Lot> lots = DbManager::readLots();
		for (const auto &lot : lots) {
			idLot[lote_id] << lot.lotId;
			dataLot[lote_nombre] << lot.lotName;
			dataLot[lote_fecha_inicio] << lot.lotBeginDatetime.toString(DATETIME_FORMAT);
			dataLot[lote_fecha_fin] << lot.lotEndDatetime.toString(DATETIME_FORMAT);
		}
		this->remoteInterface->SendData(idLot, dataLot, true);

		const QList<Part> patternParts = DbManager::readPatternParts();
		// Llenamos la tabla de discos patrón con el histórico de discos patrón
        QMap<QString, QList<QVariant>> idDiskPattern, dataDiskPattern;

		for (const auto &patternPart : patternParts) {
			idDiskPattern[part_patron_id_hist] << patternPart.partId;
			dataDiskPattern[part_patron_datetime_hist] << patternPart.datetime.toString(DATETIME_FORMAT);
			dataDiskPattern[part_patron_description_hist] << patternPart.description;
		}
		this->remoteInterface->SendData(idDiskPattern, dataDiskPattern, true);

        this->readCriterionsFromDatabase();  // Leemos los criterios que hay en la base de datos
        this->m_server->requestCurrentCriterions();  // Pero mandamos una petición por si se actualiza la cosa
        // Cuando llegue la respuesta de los clientes se vuelve a leer

		logStatus = log_status_admin;
		logWarning = log_warning_admin;
		logError = log_error_admin;
    }
	const QList<Log> logs = DbManager::readLogs(QDateTime::currentDateTime().addDays(-1));
	for (const auto &log : logs) {
		if (log.type == status) {
			this->remoteInterface->SendLog(logStatus, log.logMessage, log.datetime, user, true);
		} else if (log.type == warning) {
			this->remoteInterface->SendLog(logWarning, log.logMessage, log.datetime, user, true);
		} else if (log.type == error) {
			this->remoteInterface->SendLog(logError, log.logMessage, log.datetime, user, true);
		}
	}
}

void RemoteInterfaceNissan::on_tcpSendMessage_clicked()
{
	QString xmlMessage = ui->xmlMessagePlainText->toPlainText();
	xmlMessage.remove("\n");

	emit this->m_client->sg_sendRequest(xmlMessage.toUtf8());
}

void RemoteInterfaceNissan::on_newDisk(std::shared_ptr<Part> disk)
{
	const int currentLotId = DbManager::readProductionVariable(current_lot_id).toInt();
	const QString currentLotName = DbManager::readLotName(currentLotId);

	const int partId = DbManager::writePart(*disk);
	const Part part = DbManager::readPart(partId);

//	if (!part.pattern)
	if (true)
	{
		QMap<QString, QList<QVariant>> idDisk, disksData;
		QMap<QString, QList<QVariant>> idDefect, idMeasure, defectsData, measuresData;
		idDisk[part_id] << part.partId;
		disksData[part_numero] << part.number;
		disksData[part_datetime] << part.datetime.toString(DATETIME_FORMAT);
		disksData[part_referencia] << part.reference;
		disksData[part_resultado] << (part.ok ? "OK" : "NOK");
		disksData[part_repetido] << (part.repeated ? "SÍ" : "NO");
		disksData[part_abortado] << (part.aborted ? "SÍ" : "NO");
		disksData[rowcolor] << (part.pattern ? BLUE : (part.aborted ? GREY : (part.ok ? GREEN : RED)));

		// Solo enviamos los datos para rellenar la tabla de discos
		this->remoteInterface->SendData(idDisk, disksData, true);

		this->sendPartContentsToOperario(part);
		this->remoteInterface->SelectTableRow(tabladiscos, QString::number(part.partId));

		if (part.pattern && !part.ok)
		{
			this->remoteInterface->SendLog(log_error_operario, "Se ha escaneado pieza patrón con resultado NOK. Por favor revise la inspección.");
			DSI_LOG_WARNING(TR("Pattern Part NOK received. Please check inspection."));
		}
	} else {
		QMap<QString, QList<QVariant>> idDefectPattern, defectsPatternData;
		QSet<int> patternDefectIds;  // Vamos poniendo aquí los ids de los defectos patrón que encontremos
		this->remoteInterface->ClearSchemaImages(schemapatron);

		for (const auto &defect : part.defects) {
			idDefectPattern[defecto_numero_patron] << defect.number;
			defectsPatternData[defecto_marcado_patron] << (defect.pattern ? "true" : "false");
			defectsPatternData[defecto_patron_id_patron] << defect.pattern_defect_id;
			defectsPatternData[defecto_tipo_patron] << defect.type;
			defectsPatternData[defecto_zona_patron] << defect.zone;
			defectsPatternData[defecto_diametro_patron] << QString::number(defect.diameter, 'f', 2);
			defectsPatternData[defecto_profundidad_patron] << QString::number(defect.depth, 'f', 2);
			defectsPatternData[defecto_resultado_patron] << (defect.limitcontrol ? "OK" : "NOK");
			const QString color = defect.limitcontrol ? ORANGE : RED;
			defectsPatternData[rowcolor] << (defect.pattern ? BLUE : color);

			if (defect.pattern) {
				const int patternDefectId = defect.pattern_defect_id;
				if (patternDefectId != -1) {
					patternDefectIds << patternDefectId;
					this->remoteInterface->DisplaySchemaImage(schemapatron, QString(defecto_patron).arg(patternDefectId));
				}
			}
		}

		if (patternDefectIds.size() >= 10) {
			this->remoteInterface->DisplaySchemaImage(schemapatron, resultado_patron_ok);
		} else {
			this->remoteInterface->DisplaySchemaImage(schemapatron, resultado_patron_nok);
		}
		this->remoteInterface->UpdateName(schemapatron, QString(titulo_schemapatron).arg(part.datetime.toString(DATETIME_FORMAT)));
		this->remoteInterface->SendData(idDefectPattern, defectsPatternData, true);
		this->remoteInterface->UpdateName(tabladefectospatron, QString(titulo_tabladefectospatron));
	}

	this->updateOperarioCounters();
}

void RemoteInterfaceNissan::on_newLog(std::shared_ptr<Log> log)
{
	DbManager::writeLog(*log);

	if (log->type == status) {
		this->remoteInterface->SendLog(log_status_admin, log->logMessage, log->datetime, admin, false);
		this->remoteInterface->SendLog(log_status_operario, log->logMessage, log->datetime, operario, false);
	} else if (log->type == warning) {
		this->remoteInterface->SendLog(log_warning_admin, log->logMessage, log->datetime, admin, false);
		this->remoteInterface->SendLog(log_warning_operario, log->logMessage, log->datetime, operario, false);
	} else if (log->type == error) {
		this->remoteInterface->SendLog(log_error_admin, log->logMessage, log->datetime, admin, false);
		this->remoteInterface->SendLog(log_error_operario, log->logMessage, log->datetime, operario, false);
	}
}

void RemoteInterfaceNissan::on_newLot(std::shared_ptr<NewLot> newLot)
{
    this->newLot(newLot->name);
}

void RemoteInterfaceNissan::on_newCurrentCriterions(QList<std::shared_ptr<Criterion>> currentCriterions)
{
	for (const auto &currentCriterion : currentCriterions) {
		DbManager::updateCriterion(*currentCriterion);
	}
	this->readCriterionsFromDatabase();
}

void RemoteInterfaceNissan::on_resetOperarioCounters()
{
	QDateTime now = QDateTime::currentDateTime();
	DbManager::writeProductionVariable(last_reset_operario_counter, now.toString(DATETIME_FORMAT));
	this->updateOperarioCounters();
}

void RemoteInterfaceNissan::onStation1StateChanged(QProcess::ProcessState state)
{
	switch(state)
	{
		case QProcess::NotRunning:
			DSI_LOG_WARNING(sender()->objectName() << " not running");
			QTimer::singleShot(0, this, SLOT(onStartStation1()));
			break;
		case QProcess::Starting:
			DSI_LOG_1(sender()->objectName() << " starting process...");
			break;
		case QProcess::Running:
			DSI_LOG_1(sender()->objectName() << " running...");
			break;
	}
}

void RemoteInterfaceNissan::onStationErrorOcurred(QProcess::ProcessError error)
{
	switch(error)
	{
		case QProcess::FailedToStart:
			DSI_LOG_ERROR(sender()->objectName() << ": Failed to start.");
			break;
		case QProcess::Crashed:
			DSI_LOG_ERROR(sender()->objectName() << ": Crashed.");
			break;
		case QProcess::Timedout:
			DSI_LOG_ERROR(sender()->objectName() << ": Timed out.");
			break;
		case QProcess::ReadError:
			DSI_LOG_ERROR(sender()->objectName() << ": Read error.");
			break;
		case QProcess::WriteError:
			DSI_LOG_ERROR(sender()->objectName() << ": Write error.");
			break;
		case QProcess::UnknownError:
			DSI_LOG_ERROR(sender()->objectName() << ": Unknow  error.");
			break;
	}
}

void RemoteInterfaceNissan::onStation2StateChanged(QProcess::ProcessState state)
{
	switch(state)
	{
		case QProcess::NotRunning:
			DSI_LOG_WARNING(sender()->objectName() << " not running");
			 QTimer::singleShot(0, this, SLOT(onStartStation2()));
			break;
		case QProcess::Starting:
			DSI_LOG_1(sender()->objectName() << " starting process...");
			break;
		case QProcess::Running:
			DSI_LOG_1(sender()->objectName() << " running...");
			break;
	}
}

void RemoteInterfaceNissan::onStartStation1()
{
	mStationProcess1->start(mAppPath, QStringList() << mConfig1);
}

void RemoteInterfaceNissan::onStartStation2()
{
	mStationProcess2->start(mAppPath, QStringList() << mConfig2);
}

