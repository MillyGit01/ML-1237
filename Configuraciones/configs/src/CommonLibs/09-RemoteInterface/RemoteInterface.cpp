/********************************************************************
============================================================================
 Name        : RemoteInterface.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 2018-09-05
 Copyright   : 2018 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2018, DSI+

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
#include "RemoteInterface.h"
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <08-WebServer/BasicWebServer.h>
#include "UserData.h"
#include "Part.h"
#include "SignalData.h"
#include "RiWidget.h"
#include "ClientConnection.h"
#include "InteractiveTable.h"
#include <QRandomGenerator64>
#include <qpassworddigestor.h>

#include "RemoteInterface_common.h"

#include <QFileInfo>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>

#define XML_BASE "<?xml version=\"1.0\" encoding=\"UTF-8\"?>"

/**
 * @brief RemoteInterface::RemoteInterface
 * @param secureConnection Si es Secure la conexión se establece con el protocolo HTTPS.
 * Si es NonSecure, con HTTP. Una conexión no segura es vulnerable a sniffing pero no necesita la instalación de los certificados SSL.
 */
RemoteInterface::RemoteInterface(SecurityMode mode)
{
    if (mode == NonSecureMode) {
        this->secureConnection = false;
    } else {
        this->secureConnection = true;
    }
	DSI_LOG_2("RemoteInterface DSIplus library Compiled on: "  __DATE__ " " __TIME__);
	this->ReadBasicIni();
    this->ReadSignalIni();
    this->ReadParts();
    this->ReadInteractiveTables();
    this->ReadWidgets();

	QFileInfo check_dbFile(this->dbPath);
    if (check_dbFile.exists() && check_dbFile.isFile()) {
        const QString DRIVER("QSQLITE");
        if (QSqlDatabase::isDriverAvailable(DRIVER)) {
            this->sqliteDb = QSqlDatabase::addDatabase(DRIVER);
            this->sqliteDb.setDatabaseName(this->dbPath);
        } else {
			DSI_LOG_ERROR(TR("Driver QSQLITE no está disponible."));
        }
    } else {
		DSI_LOG_ERROR(TR("No existe la bbdd especificada en %1").arg(dbPath));
    }
    UserData::singleton()->setSqliteDb(&this->sqliteDb);

	this->webServer = std::make_unique<BasicWebServer>(quint16(this->webPort), this->webDocsPath, this->secureConnection, this->certificatePath, this->privateKeyPath);
    this->webServer->InitServer();
}

RemoteInterface::~RemoteInterface()
{
    this->webServer->StopServer();
}

void RemoteInterface::ReadBasicIni()
{
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetAttribute(BASIC_RI_XML_PATH, ATTR_RI_VERSION, &this->version);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_SOCKET_PORT "#" TAG_SERVER "#" BASIC_RI_XML_PATH, &this->socketPort, 0);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_WEB_PORT "#" TAG_SERVER "#" BASIC_RI_XML_PATH, &this->webPort, 0);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_SERVER_ADDRESS "#" TAG_SERVER "#" BASIC_RI_XML_PATH, &this->serverAddress, nullptr);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_MAX_SESSIONS "#" TAG_SERVER "#" BASIC_RI_XML_PATH, &this->maxSessions, 0);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_CERTIFICATE_PATH "#" TAG_SERVER "#" BASIC_RI_XML_PATH, &this->certificatePath, nullptr);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_PRIVATE_KEY_PATH "#" TAG_SERVER "#" BASIC_RI_XML_PATH, &this->privateKeyPath, nullptr);

	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_SQLITE_DATABASE_PATH "#" TAG_SERVER "#" BASIC_RI_XML_PATH, &this->dbPath, nullptr);

	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_WEB_DOCS_PATH "#" TAG_DOCS "#" BASIC_RI_XML_PATH, &this->webDocsPath, nullptr);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_CONFIG_PATH "#" TAG_DOCS "#" BASIC_RI_XML_PATH, &this->configPath, nullptr);
}

/**
 * @brief RemoteInterface::ReadSignalIni Leemos las señales disponibles que deberían estar expuestas desde la aplicación. Se pasan a los clientes y se comprueba cuando
 * se lee la configuración específica que las señales de estos están entre las disponibles de la aplicación. De esta forma se asegura que la configuración es correcta.
 */
void RemoteInterface::ReadSignalIni()
{
	const auto attrsToSignalsData = [&] (QList<QMap<QString, QString>> &attrss, const SignalData::SignalType signalType) {
		for(const QMap<QString, QString> &attrs : attrss)
		{
			SignalData signal(attrs.value(ATTR_ID),
							  attrs.value(ATTR_NAME),
							  attrs.value(ATTR_UNITS),
							  attrs.value(ATTR_SCALE_RANGE),
							  attrs.value(ATTR_RANGE),
							  attrs.value(ATTR_NOMINAL),
							  attrs.value(ATTR_SYMBOL),
							  signalType);
			this->signalsData << std::make_shared<SignalData>(signal);
		}
		attrss.clear();
	};
    QList< QMap<QString, QString> > attrss;
    QStringList values;
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_XSIGNAL "#" TAG_DATA "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrsToSignalsData(attrss, SignalData::SIGNAL_X);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_YSIGNAL "#" TAG_DATA "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrsToSignalsData(attrss, SignalData::SIGNAL_Y);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_XYSIGNAL "#" TAG_DATA "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrsToSignalsData(attrss, SignalData::SIGNAL_XY);
}


/**
 * @brief RemoteInterface::ReadParts
 * Leemos las piezas que van a estar dentro de los Schemas. Nos será útil para la representación de defectos.
 */
void RemoteInterface::ReadParts()
{
    QList< QMap<QString, QString> > attrss;
    QStringList values;
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_PART "#" TAG_PARTS "#" BASIC_RI_XML_PATH, &values, &attrss);

	for(const auto &attrs : qAsConst(attrss))
    {
        QString id = attrs.value(ATTR_ID);
        QString imageId = attrs.value(ATTR_SCHEMA_ID);
//        QString name = attrs.value(ATTR_NAME); //creo que no lo vamos a usar para nada...
        uint imageWidthPX = attrs.value(ATTR_IMAGE_WIDTH_PX).toUInt();
        uint imageHeightPX = attrs.value(ATTR_IMAGE_HEIGHT_PX).toUInt();
		int xCenterPX = attrs.value(ATTR_X_CENTER_PX).toInt();
		int yCenterPX = attrs.value(ATTR_Y_CENTER_PX).toInt();
        double pixelsPerUnit = attrs.value(ATTR_PIXELS_PER_UNIT).toDouble();
//        uint partWidthPX = attrs.value(ATTR_PART_WIDTH_PX).toUInt();
//        uint partHeightPX = attrs.value(ATTR_PART_HEIGHT_PX).toUInt();

        std::shared_ptr<schema::Part> part = std::make_shared<schema::Part>(id, imageId, imageWidthPX, imageHeightPX, xCenterPX, yCenterPX, pixelsPerUnit);
        this->parts << std::move(part);

        connect(part.get(), &schema::Part::sendDefectsMsg, this, &RemoteInterface::SendDefects);
    }
    attrss.clear();
}

/**
 * @brief RemoteInterface::ReadInteractiveTables
 * Leemos las tablas interactivas. Si el usuario clica una fila de estas tablas,
 * se manda un comando al servidor con el valor de la variable independiente.
 */
void RemoteInterface::ReadInteractiveTables()
{
    QList< QMap<QString, QString> > attrss;
    QStringList values;
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_INTERACTIVE_TABLE "#" TAG_INTERACTIVE_TABLES "#" BASIC_RI_XML_PATH, &values, &attrss);

	for(const auto &attrs : qAsConst(attrss))
    {
        QString id = attrs.value(ATTR_ID);
        QString command = attrs.value(ATTR_COMMAND);
        this->interactiveTables << std::make_shared<InteractiveTable>(id, command);
    }
    attrss.clear();
}


/**
 * @brief RemoteInterface::ReadWidgets
 * Leemos los widgets disponibles que deberían estar expuestos desde la aplicación.
 * Se pasan a los clientes y se comprueba cuando se lee la configuración específica
 * que los widgets de éstos están entre las disponibles de la aplicación.
 * De esta forma se asegura que la configuración es correcta.
 */
void RemoteInterface::ReadWidgets()
{
	const auto attrssToWidgets = [&](QList<QMap<QString, QString>> &attrss, RiWidget::WidgetType widgetType) {
		for(const QMap<QString, QString> &attrs : qAsConst(attrss))
		{
			RiWidget widget(widgetType,
							attrs.value(ATTR_ID),
							attrs.value(ATTR_ENABLED),
							attrs.value(ATTR_COMMAND),
							attrs.value(ATTR_ONCHANGESEND),
							attrs.value(ATTR_ONRELEASESEND),
							attrs.value(ATTR_ONCLICKSEND),
							attrs.value(ATTR_CRITIC),
							attrs.value(ATTR_IMG_PRESSED),
							attrs.value(ATTR_IMG_RELEASED),
							attrs.value(ATTR_IMG_DISABLED),
							attrs.value(ATTR_VALUESNAMES),
							attrs.value(ATTR_VALUES),
							attrs.value(ATTR_TYPE),
							attrs.value(ATTR_RANGE),
							attrs.value(ATTR_STEP),
							attrs.value(ATTR_INITIALVALUE),
							attrs.value(ATTR_CHECKED),
							attrs.value(ATTR_SQUARE),
							attrs.value(ATTR_COMMANDX),
							attrs.value(ATTR_COMMANDY) );
			this->widgets << std::make_shared<RiWidget>(widget);
		}
		attrss.clear();
	};
    QList< QMap<QString, QString> > attrss;
    QStringList values;
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_INPUT "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::INPUT);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_SPINBOX "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::SPINBOX);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_SLIDER "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::SLIDER);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_CHECKBOX "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::CHECKBOX);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_COMBOBOX "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::COMBOBOX);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_RADIOBUTTONS "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::RADIOBUTTONS);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_BUTTON "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::BUTTON);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_BUTTONIMG "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::BUTTONIMG);
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(TAG_JOYSTICK "#" TAG_WIDGETS "#" BASIC_RI_XML_PATH, &values, &attrss);
	attrssToWidgets(attrss, RiWidget::JOYSTICK);
}

/**
 * @brief RemoteInterface::StartServers
 * Inicializa comunicación por websocket.
 * El websocket será seguro o no dependiendo del modo de seguridad elegido en la construcción de RemoteInterface.
 * @return
 */
int RemoteInterface::StartServers()
{
    if (this->secureConnection == true) {
        //Hacemos que los websockets funcionen por HTTPS (WSS)
        this->server = new QWebSocketServer(this->appname+"-"+this->appver, QWebSocketServer::SecureMode, this);
        QSslConfiguration sslConfiguration;
        QFile certFile(this->certificatePath);
        QFile keyFile(this->privateKeyPath);
        certFile.open(QIODevice::ReadOnly);
        keyFile.open(QIODevice::ReadOnly);
        QSslCertificate certificate(&certFile, QSsl::Pem);
        QSslKey sslKey(&keyFile, QSsl::Rsa, QSsl::Pem);
        certFile.close();
        keyFile.close();
        sslConfiguration.setPeerVerifyMode(QSslSocket::VerifyNone);
        sslConfiguration.setLocalCertificate(certificate);
        sslConfiguration.setPrivateKey(sslKey);
        sslConfiguration.setProtocol(QSsl::TlsV1SslV3);
        this->server->setSslConfiguration(sslConfiguration);
    } else {
        this->server = new QWebSocketServer(this->appname+"-"+this->appver, QWebSocketServer::NonSecureMode, this);
    }

    if(!server->listen(QHostAddress(this->serverAddress), static_cast<quint16>(this->socketPort)))
    {
		DSI_LOG_ERROR(TR("RemoteInterface: can't start web socket server on '%1:%2'").arg(this->serverAddress).arg(this->socketPort));
        return RI_SOCKETSERVER_START_FAIL;
    }
    connect(this->server, &QWebSocketServer::newConnection, this, &RemoteInterface::on_newWebServerSocketConnection);

	DSI_LOG_3(TR("RemoteInterface web socket server listening on '%1:%2'").arg(this->serverAddress).arg(this->socketPort));
    return RI_NO_ERROR;
}


void RemoteInterface::SetAppData(QString appNameIn, QString appVerIn)
{
    this->appname = appNameIn;
    this->appver = appVerIn;
}

/**
 * @brief RemoteInterface::SendData Envía a los clientes conectados un mensaje con los datos pasados como parámetro.
 * Los convierte a un mapa de listas para enviarlos con el método SendData
 * @param xIds variables independientes
 * @param data variables dependientes
 * @param boolSendNow enviar en la invocación
 * @return
 */
int RemoteInterface::SendData(QMap<QString, QVariant> const &xIds, QMap<QString, QVariant> const &data, bool boolSendNow)
{
    QMap<QString, QList<QVariant> > xIdsList;
    QStringList keysX = xIds.keys();
    for(const auto &keyX : keysX)
        xIdsList.insert(keyX, QList<QVariant>() << xIds.value(keyX));

    QMap<QString, QList<QVariant> > dataList;
    QStringList keysY = data.keys();
    for(const auto &keyY : keysY)
        dataList.insert(keyY, QList<QVariant>() << data.value(keyY));

    return this->SendData(xIdsList, dataList, boolSendNow);
}

/**
 * @brief RemoteInterface::SendData Permite enviar un conjunto de datos para más de un instante temporal
 * @param xIds variables independientes
 * @param data variables dependientes
 * @param boolSendNow enviar en la invocación
 * @return
 */
int RemoteInterface::SendData(QMap<QString, QList<QVariant> > const &xIds, QMap<QString, QList<QVariant> > const &data, bool boolSendNow, QString user)
{
    if(this->clients.count() == 0) //No hay nadie conectado, no se continúa.
        return RI_NO_ERROR;

    QMap<QString, QList<QVariant> > toSend;
    QStringList keys1 = xIds.keys();
    int valueCount = -1;
    for(const auto &key1 : keys1)
    {
        if(valueCount == -1)
            valueCount = xIds.value(key1).count();
        else if(valueCount != xIds.value(key1).count())
        {
			DSI_LOG_WARNING(TR("Invalid data length to send to client in RemoteInterface. Count of X values is different of count of X values in variable '%1'").arg(key1));
            return RI_INCONSISTENT_DATA;
        }
        toSend.insert(key1, xIds.value(key1));
    }
    QStringList keys2 = data.keys();
    for(const auto &key2 : keys2)
    {
        if(valueCount != data.value(key2).count())
        {
			DSI_LOG_WARNING(TR("Invalid data length to send to client in RemoteInterface. Count of X values is different of count of Y values in variable '%1'").arg(key2));
            return RI_INCONSISTENT_DATA;
        }
        toSend.insert(key2, data.value(key2));
    }
    return this->SendToClients(toSend, boolSendNow, user);
}

/**
 * @brief RemoteInterface::SendData
 * Envía un conjunto de puntos XY.
 * @param xyId Identificador del conjunto de puntos XY.
 * @param data Conjunto de puntos XY. Pueden estar en coordenadas cartesianas o polares.
 * @param boolSendNow
 * @return
 */
int RemoteInterface::SendData(QString const xyId, QList<QPointF> const &data, bool boolSendNow)
{
	for(const auto &client : qAsConst(this->clients)) {
        client->SendData(xyId, data, boolSendNow);
    }
    return RI_NO_ERROR;
}

/**
 * @brief SendLog Envía un log a los clientes conectados. Convierte el log en un QMap listo para enviarlo a través de una llamada a SendData
 * @param logLine
 * @return
 */
int RemoteInterface::SendLog(QString idRegister, QString logLine, QString user) {
    QMap<QString, QList<QVariant>> logId, logString;
    logId[idRegister] << logLine;
    const bool boolSendNow = true;
    return this->SendData(logId, logString, boolSendNow, user); //logString no vale nada
}

/**
 * @brief RemoteInterface::SendLog
 * Envía un log que ha sido previamente guardado a los clientes conectados.
 * @param idRegister
 * @param logLine
 * @param datetime  Fecha en la que se produjo el log
 * @param user
 * @disableShowDialog Si es true no se mostrará popup del log bajo ninguna circunstancia
 * @return
 */
int RemoteInterface::SendLog(QString idRegister, QString logLine, QDateTime datetime, QString user, bool disableShowDialog)
{
    QString logLineHack = logLine + "\n" + datetime.toString(DATETIME_FORMAT);
    if (disableShowDialog) {
        logLineHack += "\ntrue";
	} else {
		logLineHack += "\nfalse";
	}
    return this->SendLog(idRegister, logLineHack, user);
}

/**
 * @brief RemoteInterface::SendAlert
 * @param alert  Mensaje de alerta
 * @param client  Nombre de usuario del cliente
 * @return
 */
int RemoteInterface::SendAlert(QString alert, QString username)
{
	for (const auto &client : qAsConst(this->clients)) {
        client->SendAlert(alert, username);
    }
	return 0;
}

int RemoteInterface::SendSaveFile(QString fileName, QString fileContents, QString user)
{
	for (const auto &client : qAsConst(this->clients)) {
		client->SendSaveFile(fileName, fileContents, user);
	}
	return 0;
}

/**
 * @brief RemoteInterface::ChangeSchemaImageSrc
 * Cambia el atributo src de la imagen base del schema indicado
 * @param schemaId
 * @param src
 * @return
 */
int RemoteInterface::ChangeSchemaImageSrc(QString schemaId, QString src)
{
	for (const auto &client : qAsConst(this->clients)) {
		client->ChangeSchemaImageSrc(schemaId, src);
	}
	return 0;
}

/**
 * @brief RemoteInterface::DrawSchemaImage
 * Dibuja sobre el schema la imagen especificada (ha de estar en base64 y mismas dimensiones que la imagen base).
 * @param schemaId
 * @param src
 * @return
 */
int RemoteInterface::DrawSchemaImage(QString schemaId, QString src)
{
	for (const auto &client : qAsConst(this->clients)) {
		client->DrawSchemaImage(schemaId, src);
	}
	return 0;
}

int RemoteInterface::ChangeSchemaDataPosSize(QString dataId, QPointF pos, QPointF size)
{
	for (const auto &client : qAsConst(this->clients)) {
		client->ChangeSchemaDataPosSize(dataId, pos, size);
	}
	return 0;
}

int RemoteInterface::ChangeSchemaTextDataPosSize(QString textDataId, QPointF pos, QPointF size)
{
	for (const auto &client : qAsConst(this->clients)) {
		client->ChangeSchemaTextDataPosSize(textDataId, pos, size);
	}
	return 0;
}

int RemoteInterface::GetClickFromSchema(QString schemaId, QString command)
{
	for (const auto &client : qAsConst(this->clients)) {
		client->GetClickFromSchema(schemaId, command);
	}
	return 0;
}

int RemoteInterface::SelectDefectInSchema(const QString schemaId, const int defectId)
{
	for (const auto &client : qAsConst(this->clients)) {
		client->SelectDefectInSchema(schemaId, defectId);
	}
	return 0;
}

/**
 * @brief RemoteInterface::WriteUser
 * Guarda en la base de datos el usuario, o lo actualiza si ya está.
 * @param name Nombre completo del usuario.
 * @param user Nombre del usuario (con el que se loguea)
 * @param password Contraseña
 * @return
 */
int RemoteInterface::WriteUser(const QString name, const QString user, const QString password)
{
    if (name.length() == 0) {return -1;}

    const auto getRandomSalt = [] {
        const int randomSaltLength = 16;
        QByteArray randomSalt;
        for (int i = 0; i < randomSaltLength; i++) {
            std::uniform_int_distribution<char> intervaloChar(-128, 127);
            const char randomCharValue = intervaloChar(*QRandomGenerator::system());  // Se considera CSPRNG según la documentación
            randomSalt.append(randomCharValue);  // Metemos un byte aleatorio
        }
        return randomSalt;
    };

    const QByteArray newPasswordBA = password.toLocal8Bit();
    const QByteArray saltBA = getRandomSalt();
    const QByteArray nuevoHashBA = QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha1, newPasswordBA, saltBA, 32000, 16);

    const QString salt = saltBA.toHex();
    const QString hash = nuevoHashBA.toHex();

    if (this->sqliteDb.open()) {
        // Vemos si ya está el usuario en la tabla...
        QSqlQuery query1(this->sqliteDb);
        query1.prepare("SELECT * FROM users WHERE username = ?");
        query1.addBindValue(user);
        query1.exec();
        int count = 0;
        while(query1.next()) {
            count++;
        }
        if (count == 0) {
            // Si no está el usuario, se inserta uno nuevo
            QSqlQuery query2(this->sqliteDb);
            query2.prepare("INSERT INTO users (name, username, salt, hash, active)"
                           "VALUES (?, ?, ?, ?, 'true')");
            query2.addBindValue(name);
            query2.addBindValue(user);
            query2.addBindValue(salt);
            query2.addBindValue(hash);
            query2.exec();
        } else {
            // Si ya está el usuario, se actualiza su nombre, nombre de usuario, sal y hash
            QSqlQuery query3(this->sqliteDb);
            query3.prepare("UPDATE users SET name=?, salt=?, hash=? WHERE username=?");
            query3.addBindValue(name);
            query3.addBindValue(salt);
            query3.addBindValue(hash);
            query3.addBindValue(user);
            query3.exec();
        }
    } else {
		DSI_LOG_WARNING(TR("No se puede abrir la bbdd"));
        return -1;
    }
    this->sqliteDb.close();

    return 0;
}

/**
 * @brief RemoteInterface::DeleteUser
 * Borra de la base de datos el usuario especificado
 * @param username
 * @return
 */
int RemoteInterface::DeleteUser(const QString username)
{
    if (this->sqliteDb.open()) {
        // Vemos si ya está el usuario en la tabla...
        QSqlQuery query(this->sqliteDb);
        query.prepare("DELETE FROM users WHERE username = ?");
        query.addBindValue(username);
        query.exec();
	} else {
		DSI_LOG_WARNING(TR("No se puede abrir la bbdd"));
        return -1;
    }
    this->sqliteDb.close();
    return 0;
}

/**
 * @brief RemoteInterface::SendToClients Crea un bloque de datos y lo envía a los clientes conectados.
 * @param data
 * @return
 */
int RemoteInterface::SendToClients(QMap<QString, QList<QVariant> > const &data, bool boolSendNow, const QString user)
{
	for(const auto &client : qAsConst(this->clients)) {
        if (user == nullptr) {
            client->SendData(data, boolSendNow);
        } else if (client->user == user) {
            client->SendData(data, boolSendNow);
            break;
        }
    }
    return RI_NO_ERROR;
}

/**
 * @brief RemoteInterface::getCurrentSessions
 * @return Número de sesiones de usuario activas
 */
qint16 RemoteInterface::getCurrentSessions()
{
    qint16 currentSessions = 0;
	for(const auto &client : qAsConst(this->clients)) {
        currentSessions += client->connected;
    }
    return currentSessions;
}

/**
 * @brief RemoteInterface::dataFromClient Emite señal si llegan comandos de un cliente
 * @param controls
 */
void RemoteInterface::dataFromClient(QMap<QString, QString> controls)
{
    emit newDataFromClient(controls);
}

/**
 * @brief RemoteInterface::clientInterfaceReady Emite señal cuando una pantalla de cliente está lista para visualizar datos
 */
void RemoteInterface::clientInterfaceReady(QString user)
{
    emit newClientInterfaceReady(user);
}

/**
 * @brief RemoteInterface::SendDefects Envía los defectos a las interfaces cuando una Part desea enviar un defecto
 * @param message
 * @return
 */
int RemoteInterface::SendDefects(QString message)
{
	for (const auto &client : qAsConst(clients)) {
        client->SendDefects(message);
    }
    return RI_NO_ERROR;
}


/**
 * @brief RemoteInterface::on_newWebServerSocketConnection Cuando se recibe una nueva conexión se crea un objeto cliente con el socket de la conexión y se
 * traslada el contról de la conexión a ese objeto. El objeto se añade a la lista de clientes conectados para que se les puedan enviar los datos a medida
 * que se reciben de la aplicación.
 */
void RemoteInterface::on_newWebServerSocketConnection()
{
    QWebSocket *cSocket = this->server->nextPendingConnection();

//    std::shared_ptr<ClientConnection> client = std::make_shared<ClientConnection>(cSocket, this);
    ClientConnection *client = new ClientConnection(cSocket, this);
    this->clients[cSocket->peerPort()] = client;

    connect(client, &ClientConnection::newControlCommand, this, &RemoteInterface::dataFromClient);
    connect(client, &ClientConnection::clientInterfaceReady, this, &RemoteInterface::clientInterfaceReady);
    client->SetAppData(this->appname, this->appver);
    connect(client, &ClientConnection::connectionClosed, this, &RemoteInterface::on_clientDisconnected);

    //se mandan a cliente las propiedades de las señales y los widgets permitidos
    client->SendSignalData(this->signalsData);
    client->SendWidgets(this->widgets);
    //client->SendPartsData(parts);  // No es necesario que el cliente sepa a priori las piezas a las que se envían defectos, ver métodos de Part...
    client->SendInteractiveTablesData(this->interactiveTables);
}

/**
 * @brief RemoteInterface::on_clientDisconnected
 * Si un cliente se desconecta se notifica aquí a través de
 * la señal "connectionClosed" de "ClientConnection" para eliminar el objeto
 * de la lista de clientes y borrarlo.
 */
void RemoteInterface::on_clientDisconnected(int clientId)
{
    auto clientToDelete = this->clients[clientId];
    this->clients.remove(clientId);
    clientToDelete->deleteLater();
//    delete clientToDelete;
}

/**
 * @brief GetSignalXnames
 * @return Listado con los identificadores de las variables X independientes.
 */
QList<QString> RemoteInterface::GetSignalXnames() {
    QList<QString> signalsXList;
    for (int i = 0; i < this->signalsData.length(); i++) {
        if (this->signalsData[i]->GetType() == SignalData::SIGNAL_X){
            signalsXList.append(this->signalsData[i]->GetId());
        }
    }
    return signalsXList;
}
/**
 * @brief RemoteInterface::GetSignalYnames
 * @return Listado con los identificadores de las variables para gráficas basadas en variables X independientes o tablas.
 */
QList<QString> RemoteInterface::GetSignalYnames() {
    QList<QString> signalsYList;
    for (int i = 0; i < this->signalsData.length(); i++) {
        if (this->signalsData[i]->GetType() == SignalData::SIGNAL_Y){
            signalsYList.append(this->signalsData[i]->GetId());
        }
    }
    return signalsYList;
}
/**
 * @brief GetSignalXYnames
 * @return Listado con los identificadores de las variables para gráficas XY.
 */
QList<QString> RemoteInterface::GetSignalXYnames() {
    QList<QString> signalsXYList;
    for (int i = 0; i < this->signalsData.length(); i++) {
        if (this->signalsData[i]->GetType() == SignalData::SIGNAL_XY){
            signalsXYList.append(this->signalsData[i]->GetId());
        }
    }
    return signalsXYList;
}

/**
 * @brief GetPartsIds
 * @return Listado con los identificadores de los parts (piezas en las que se representan los defectos en un schema).
 */
QList<QString> RemoteInterface::GetPartsIds() {
    QList<QString> partsIds;
    for (int i = 0; i < this->parts.length(); i++) {
        partsIds.append(this->parts[i]->GetId());
    }
    return partsIds;
}

/**
 * @brief GetWidgetIds
 * @return Listado con los identificadores de los widgets.
 */
QList<QString> RemoteInterface::GetWidgetIds() {
    QList<QString> widgetIds;
    for (int i = 0; i < this->widgets.length(); i++) {
        widgetIds.append(this->widgets[i]->GetId());
    }
    return widgetIds;
}

/**
 * @brief RemoteInterface::GetParts
 * @return Mapa de parejas (identificadorPart, Part *)
 */
QMap<QString, std::shared_ptr<schema::Part>> RemoteInterface::GetParts()
{
    QMap<QString, std::shared_ptr<schema::Part>> partsMap;
	for (const auto &part : qAsConst(this->parts)) {
        partsMap.insert(part->GetId(), part);
    }
    return partsMap;
}

/**
 * @brief RemoteInterface::GetPart
 * @param partId Identificador de la pieza.
 * @return Puntero al objeto part con tal identificador.
 */
std::shared_ptr<schema::Part> RemoteInterface::GetPart(QString const partId)
{
	for (const auto &part : qAsConst(this->parts)) {
        if (part->GetId() == partId) {
            return part;
        }
    }
    return std::make_shared<schema::Part>("", "", 0,0,0,0,0,nullptr);
}

/**
 * @brief RemoteInterface::UpdateWidget
 * Activa o desactiva un widget determinado en todos los clientes.
 * @param widgetId Identificador del widget.
 * @param enable true: se activa el widget, false: se desactiva.
 * @return
 */
int RemoteInterface::UpdateWidget(QString const widgetId, bool enable) {
    for (int i = 0; i < this->widgets.length(); i++) {
        //buscamos el widget
        if (this->widgets[i]->GetId() == widgetId) {
            //cambiamos su estado (habilitado, deshabilitado)
            this->widgets[i]->SetEnabled(enable);
            //y se lo comunicamos a nuestros clientes
			for (const auto &client : qAsConst(this->clients)) {
                client->SendWidgetUpdate(this->widgets[i].get());
            }
            return 0;
        }
    }
    return -1; //no se encuentra tal widget
}
/**
 * @brief RemoteInterface::UpdateWidgetValues
 * Pensado para actualizar los items dentro de un ComboBox
 * @param widgetId
 * @param valuesNames
 * @param values
 * @return
 */
int RemoteInterface::UpdateWidgetValues(const QString widgetId, const QString valuesNames, const QString values)
{
    for (int i = 0; i < this->widgets.length(); i++) {
        // Buscamos el widget
        if (this->widgets[i]->GetId() == widgetId) {
            // Actualizamos sus items
            this->widgets[i]->SetValuesNames(valuesNames);
            this->widgets[i]->SetValues(values);
            // Y se lo comunicamos a nuestros clientes
			for (const auto &client : qAsConst(this->clients)) {
                client->SendWidgetUpdateValues(this->widgets[i].get());
            }
            return 0;
        }
    }
    return -1; // No se encuentra tal widget
}

int RemoteInterface::UpdateWidgetSelectIndex(const QString widgetId, int index)
{
    for (int i = 0; i < this->widgets.length(); ++i) {
        if (this->widgets[i]->GetId() == widgetId) {
//            for (int j = 0; j < this->clients.size(); ++j) {
			for (const auto &client : qAsConst(this->clients)) {
                client->SendWidgetSelectIndex(this->widgets[i].get(), index);
            }
            return 0;
        }
    }
    return -1;
}

/**
 * @brief RemoteInterface::SetCheckBoxStates
 * @param checkBoxStates
 * @return
 */
int RemoteInterface::SetCheckBoxStates(const QMap<QString, bool> checkBoxStates)
{
	for (const auto &client : qAsConst(this->clients)) {
        client->SendSetCheckBoxStates(checkBoxStates);
    }
    return 0;
}

int RemoteInterface::SetInputContents(const QMap<QString, QString> inputContents)
{
	for (const auto &client : qAsConst(this->clients)) {
        client->SendSetInputContents(inputContents);
    }
	return 0;
}

int RemoteInterface::SetBorderBlink(const QString schemaId, const bool activation)
{
	QMap<QString, bool> borderBlinks;
	borderBlinks[schemaId] = activation;
	for (const auto &client : qAsConst(this->clients)) {
		client->SendSetBorderBlink(borderBlinks);
	}
	return 0;
}

/**
 * @brief RemoteInterface::SetBorder
 * Establece un borde con el color especificado al schema especificado
 * Si color = "", se elimina el borde
 * @param schemaId
 * @param color
 * @return
 */
int RemoteInterface::SetBorder(const QString &schemaId, const QString &color)
{
	for (const auto &client : qAsConst(this->clients)) {
		client->SetBorder(schemaId, color);
	}
	return 0;
}

/**
 * @brief RemoteInterface::UpdateYconfig
 * Actualiza el rango de una señal dependiente.
 * @param idY Identificador de la señal dependiente.
 * @param range Nuevo rango de tolerancias, inferior y superior.
 * @return
 */
int RemoteInterface::UpdateYconfig(QString const idY, QPair<qreal, qreal> range) {
    for (int i = 0; i < this->signalsData.length(); i++) {
        //buscamos la señal
        if (this->signalsData[i]->GetType() == SignalData::SIGNAL_Y && this->signalsData[i]->GetId() == idY) {
            //cambiamos su rango
            this->signalsData[i]->SetRange(range);
			//y se lo comunicamos a nuestros clientes
			for (const auto &client : qAsConst(this->clients)) {
                client->SendSignalUpdate(signalsData[i].get());
            }
            return 0;
        }
    }
    return -1; //no se encuentra tal señal
}

/**
 * @brief RemoteInterface::UpdateYconfig
 * Actualiza el rango y valor nominal de una señal dependiente.
 * @param idY Identificador de la señal dependiente.
 * @param range Nuevo rango de tolerancias, inferior y superior.
 * @param newNominalValue Nuevo valor nominal de la señal. Debe estar dentro del rango.
 * @return
 */
int RemoteInterface::UpdateYconfig(QString const idY, QPair<qreal, qreal> range, qreal newNominalValue) {
    for (int i = 0; i < this->signalsData.length(); i++) {
        //buscamos la señal
        if (this->signalsData[i]->GetType() == SignalData::SIGNAL_Y && this->signalsData[i]->GetId() == idY) {
            //cambiamos su rango
            this->signalsData[i]->SetRange(range);
            this->signalsData[i]->SetNominal(newNominalValue);
            //y se lo comunicamos a nuestros clientes
			for (const auto &client : qAsConst(this->clients)) {
                client->SendSignalUpdate(this->signalsData[i].get());
            }
            return 0;
        }
    }
    return -1; //no se encuentra tal señal
}

/**
 * @brief RemoteInterface::UpdateXYconfig
 * Actualiza el rango de una señal XY.
 * @param idXY Identificador de la señal XY.
 * @param range Nuevo rango de tolerancias de la señal. Si el QList contiene 4 elementos, éstos definen los rangos de X e Y.
 * Si range contiene 6 elementos, se definen los rangos para X, Y y R.
 * @return
 */
int RemoteInterface::UpdateXYconfig(QString const idXY, QList<qreal> range) {
    for (int i = 0; i < this->signalsData.length(); i++) {
        //buscamos la señal
        if (this->signalsData[i]->GetType() == SignalData::SIGNAL_XY && this->signalsData[i]->GetId() == idXY) {
            //cambiamos su rango
            this->signalsData[i]->SetRange(range);
            //y se lo comunicamos a nuestros clientes
			for (const auto &client : qAsConst(this->clients)) {
                client->SendSignalUpdate(signalsData[i].get());
            }
            return 0;
        }
    }
    return -1; //no se encuentra tal señal
}

/**
 * @brief RemoteInterface::UpdateName
 * Manda una actualización de la interfaz a todos los clientes. Cambia el nombre de un contenedor, de cualquier tipo.
 * @param idContainer Id del container, puede ser gráfico, tabla, etc...
 * @param newName Nuevo nombre del container, que se visualiza en su encabezado.
 * @return
 */
int RemoteInterface::UpdateName(const QString idContainer, const QString newName)
{
	for (const auto &client : qAsConst(this->clients)) {
        client->SendUpdateName(idContainer, newName);
    }
    return 0;
}

/**
 * @brief RemoteInterface::ClearContainer
 * Manda a los clientes que borren lo que se muestra en el contenedor especificado.
 * No afecta la persistencia de aquellos datos debidamente guardados.
 * @param idContainer
 * @return
 */
int RemoteInterface::ClearContainer(const QString idContainer)
{
	for(const auto &client : qAsConst(this->clients)) {
        client->SendClearContainer(idContainer);
    }
    return 0;
}

/**
 * @brief RemoteInterface::ClearSchemaImages
 * Despeja de imágenes superpuestas el schema especificado
 * @param idSchema
 * @return
 */
int RemoteInterface::ClearSchemaImages(const QString idSchema)
{
	for(const auto &client : qAsConst(this->clients)) {
        client->SendClearSchemaImages(idSchema);
    }
    return 0;
}

/**
 * @brief RemoteInterface::DisplaySchemaImage
 * Visualiza la imagen especificada en el schema especificado.
 * Esto no despeja el resto de imágenes.
 * @param idSchema
 * @param image
 * @return
 */
int RemoteInterface::DisplaySchemaImage(const QString idSchema, const QString image)
{
	for(const auto &client : qAsConst(this->clients)) {
        client->SendDisplaySchemaImage(idSchema, image);
    }
    return 0;
}

/**
 * @brief RemoteInterface::ClearPartDefects
 * Busca la pieza y borra los defectos que se estén visualizando
 * @param partId
 * @return
 */
int RemoteInterface::ClearPartDefects(const QString partId)
{
	for (const auto &part : qAsConst(this->parts)) {
        if (part->GetId() == partId) {
            part->clearDefects();
            return 0;
        }
    }
    return -1;
}

/**
 * @brief RemoteInterface::SelectTableRow
 * Selecciona la fila en la tabla indicada.
 * @param idTable
 * @param row  Se selecciona la fila cuya variable independiente coincida con este valor
 * @return
 */
int RemoteInterface::SelectTableRow(const QString idTable, const QString row)
{
	for (const auto &client : qAsConst(this->clients)) {
        client->SendSelectTableRow(idTable, row);
    }
    return 0;
}

/**
 * @brief RemoteInterface::GetValueFromRow
 * Si un usuario clica en una fila de una tabla interactiva, el servidor recibe los valores de esa fila.
 * Ejemplo: "Disco=2:Hora=2020-03-11 14:18:00:Referencia=43206 6RNDA-00:Resultado=OK:Repetido=NO:"
 * Este método permite obtener el valor para un campo en específico
 * @param rowValues
 * @return
 */
QString RemoteInterface::GetValueFromRow(const QString columnName, const QString rowValues)
{
    QStringList columns = rowValues.split(":");
    for (auto field : columns) {
        if (field.startsWith(columnName + "=")) {
            return field.split("=")[1];
        }
    }
    return "";
}
