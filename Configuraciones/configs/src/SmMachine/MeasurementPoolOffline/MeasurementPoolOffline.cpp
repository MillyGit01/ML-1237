#include "MeasurementPoolOffline.h"
#include "ui_MeasurementPoolOffline.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <QFileDialog>
#include <QDebug>
#include <QDirIterator>
#include <QTimer>
#include <QtConcurrent/QtConcurrent>
#include <QFileInfo>


#define	 SETTINGS_NAME "SETTINGS_NAME"
#define	 SETTINGS_SCRIPTS "SETTINGS_SCRIPTS"
#define	 SETTINGS_SCANS "SETTINGS_SCANS"
#define	 SETTINGS_DATA "SETTINGS_DATA"

namespace Sm {

MeasurementPoolOffline::MeasurementPoolOffline(QWidget *parent) : QWidget(parent), ui(new Ui::MeasurementPoolOffline)
{
	QCoreApplication::setOrganizationName("CINSystems");
	QCoreApplication::setOrganizationDomain("cinsystems.es");
	QCoreApplication::setApplicationName("MeasurementPoolOffline");

	ui->setupUi(this);
	this->setWindowTitle(this->metaObject()->className());

	QSettings setting;

	ui->scriptsPath->setText(setting.value(SETTINGS_SCRIPTS).toString());
	ui->scnaslLine->setText(setting.value(SETTINGS_SCANS).toString());
	ui->dataline->setText(setting.value(SETTINGS_DATA).toString());

	ui->abortButton->setEnabled(false);

	connect(&mLoadWatcher, &QFutureWatcher<bool>::finished,[&]()
	{
		if(mLoadWatcher.future().result())
		{
			ui->scnaslLine->setEnabled(false);
			ui->results->setText("");
			ui->results->setStyleSheet("");
			mTimer->start(100);
			if(measurementPool.isNull() || measurementPool->isRunning())
			{
				qDebug() << "MeasuremenPool corriendo";
				return;
			}

			QFileInfo info(ui->listPools->currentItem()->text());
			QString filename =info.fileName().replace(".pool","");
			measurementPool->setDebugPath(ui->dataline->text() + QDir::separator() + filename);
			measurementPool->startProccessing();
		}
	});

	mTimer = new QTimer;
	connect(mTimer,SIGNAL(timeout()),this,SLOT(onTimeout()));

}

MeasurementPoolOffline::~MeasurementPoolOffline()
{
	delete ui;
}


QMap<int,QString> MeasurementPoolOffline::getAvailableMeasurementsScript(QString path)
{
	QMap<int,QString> validScripts;
	QDirIterator it(path,QDir::Dirs);
	while (it.hasNext())
	{
		QDir f(it.next());
		QString scriptName = f.dirName();

		if(scriptName.compare(".") == 0 || scriptName.compare("..") == 0)
			continue;

		bool ok = false;
		int id = f.dirName().section("_",0,0).toInt(&ok);
		if(!ok)
		{
			DSI_LOG_WARNING(TR("Script id in folder missed!"));
			return  QMap<int,QString>();
		}
		scriptName = scriptName.section("_",1,-1);

		if(validScripts.contains(id))
		{
			DSI_LOG_WARNING(TR("Script id repeated!"));
			return  QMap<int,QString>();
		}

		QStringList files = f.entryList(QDir::Files);

		if(files.count() < 2)
		{
			DSI_LOG_1(TR("Script folder %1 files mismatched (*.meas,*.seq)").arg(scriptName));
			continue;
		}
		if(files.at(files.count() -1).endsWith(".seq"))
		{
			QString scanFile = files.at(files.count() -1).section(".seq",0,0);
			if(scanFile.compare(scriptName) != 0)
			{
				DSI_LOG_1(TR("Script folder %1  name and sequence file name  mismatched: %1(%2)").arg(scanFile).arg(scriptName));
				continue;
			}
		}
		if(files.at(files.count() - 2).endsWith(".meas"))
		{
			QString measFile = files.at(files.count() -2).section(".meas",0,0);
			if(measFile.compare(scriptName) != 0)
			{
				DSI_LOG_1(TR("Script folder %1  name and mesaurements file name  mismatched: %1(%2)").arg(measFile).arg(scriptName));
				continue;
			}
		}
		validScripts.insert(id,scriptName);
	}
	return validScripts;
}

void MeasurementPoolOffline::loadNewMeasurementPool()
{
	auto scripts = this->getAvailableMeasurementsScript(ui->scriptsPath->text());
	measurementPool = MeasurementPoolPtr(new MeasurementPool(name));
	QString scriptPath =  ui->scriptsPath->text() + QDir::separator() + QString::number(scripts.key(ui->scriptBox->currentText()))+"_" + ui->scriptBox->currentText()+ QDir::separator() + ui->scriptBox->currentText() +".meas";
	if(measurementPool->loadScript(scriptPath))
	{
		ui->scriptsPath->setEnabled(false);
		ui->scriptBox->setEnabled(false);
		ui->dataline->setEnabled(false);
		ui->abortButton->setEnabled(true);
		return;
	}
	measurementPool = nullptr;
}

void MeasurementPoolOffline::on_loadScriptButton_clicked()
{
	if(!measurementPool.isNull() && measurementPool->isRunning())
	{
		qDebug() << "MeasuremenPool corriendo";
		return;
	}
	loadNewMeasurementPool();
}

void MeasurementPoolOffline::on_loadScansButton_clicked()
{
	ui->listPools->clear();
	mResultsList.clear();
	mResults.clear();
	QDirIterator it(ui->scnaslLine->text(), QStringList() << "*.pool",QDir::Files, QDirIterator::Subdirectories);
	int poolsCount = 0;
	while (it.hasNext()) {
		QFile f(it.next());
		ui->listPools->insertItem(poolsCount,f.fileName());
		poolsCount++;
	}
	if(ui->listPools->count())
		ui->listPools->setCurrentRow(0);
}

void MeasurementPoolOffline::on_calculateButton_clicked()
{
	loadNewMeasurementPool();
	if(ui->listPools->currentRow() < 0)
		return;

	QFuture<bool> future = QtConcurrent::run([&]() -> bool {
		return measurementPool->loadEntitiesFromFile(ui->listPools->currentItem()->text());
	});
	mLoadWatcher.setFuture(future);

}

void MeasurementPoolOffline::onRelease()
{
	if(measurementPool->isRunning())
		return;
	ui->scriptsPath->setEnabled(true);
	ui->scriptBox->setEnabled(true);
	ui->scnaslLine->setEnabled(true);
	ui->dataline->setEnabled(true);
	measurementPool = nullptr;
}

void MeasurementPoolOffline::onTimeout()
{
	if(measurementPool.isNull() || !measurementPool->isReady())
		return;

	mTimer->stop();

	if(measurementPool->getResult() == MeasurementPool::CORRECT)
		ui->results->setStyleSheet("background-color: lightgreen;");
	else
		ui->results->setStyleSheet("background-color: red;");

	ui->results->setText(measurementPool->getResults().join("\n"));
	mResultsList.insert(ui->listPools->currentRow(),measurementPool->getResults());
	mResults.insert(ui->listPools->currentRow(),measurementPool->getResult() == MeasurementPool::CORRECT);
	onRelease();
	if(mCalculateAll)
	{
		if(ui->listPools->currentRow() == ui->listPools->count() -1)
		{
			ui->listPools->setEnabled(true);
			mCalculateAll = false;
			return;
		}
		ui->listPools->setCurrentRow(ui->listPools->currentRow() + 1);
	}
}

void MeasurementPoolOffline::on_browseScriptButton_clicked()
{
	QString filepath = QFileDialog::getExistingDirectory(this,tr("Select scripts folder"),
														 "/home/developer/NissaNew/scripts", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
	ui->scriptsPath->setText(filepath);
}

void Sm::MeasurementPoolOffline::on_browseScans_clicked()
{
	QString filepath = QFileDialog::getExistingDirectory(this,tr("Select scripts folder"),
														 "/home/developer/NissaNew/scripts", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
	ui->scnaslLine->setText(filepath);
}


void Sm::MeasurementPoolOffline::on_scriptsPath_textChanged(const QString &arg1)
{
	ui->scriptBox->clear();

	auto scripts = this->getAvailableMeasurementsScript(arg1);

	for(auto script : scripts.values())
		ui->scriptBox->insertItem(ui->scriptBox->count(),script);

	if(scripts.count())
	{
		ui->scriptsPath->setStyleSheet("background-color:lightgreen");
		ui->scriptBox->setEnabled(true);
		QSettings setting;
		setting.setValue(SETTINGS_SCRIPTS,ui->scriptsPath->text());
	}
	else
	{
		ui->scriptsPath->setStyleSheet("");
		ui->scriptBox->setDisabled(true);
	}
}
}

void Sm::MeasurementPoolOffline::on_scnaslLine_textChanged(const QString &arg1)
{
	QSettings settings;
	QFile file(arg1);
		ui->scnaslLine->setStyleSheet("background-color:lightgreen");
		QSettings setting;
		settings.setValue(SETTINGS_SCANS,arg1);
}

void Sm::MeasurementPoolOffline::on_dataline_textChanged(const QString &arg1)
{
	QSettings settings;
	settings.setValue(SETTINGS_DATA,arg1);
}

void Sm::MeasurementPoolOffline::on_browseData_clicked()
{
	QString filepath = QFileDialog::getExistingDirectory(this,tr("Select the output path"),"/home/developer/",
														 QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
	ui->scnaslLine->setText(filepath);
}

void Sm::MeasurementPoolOffline::on_abortButton_clicked()
{
	if(measurementPool)
		measurementPool->stopProcessing();
}

void Sm::MeasurementPoolOffline::on_calculateAll_clicked()
{
	mCalculateAll = true;
	ui->listPools->setDisabled(true);
	ui->listPools->setCurrentRow(0);
	on_calculateButton_clicked();
}

void Sm::MeasurementPoolOffline::on_listPools_currentRowChanged(int currentRow)
{
	if(mCalculateAll)
	{
		on_calculateButton_clicked();
		return;
	}

	if(mResultsList.contains(currentRow))
	{
		if(mResults.value(currentRow))
			ui->results->setStyleSheet("background-color: lightgreen;");
		else
			ui->results->setStyleSheet("background-color: red;");

		ui->results->setText(mResultsList.value(currentRow).join("\n"));
		return;
	}
	ui->results->setStyleSheet("");
	ui->results->setText("");
}
