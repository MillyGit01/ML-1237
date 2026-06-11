#include "MachineScriptReader.h"
#include <03-DSIplusUtil/LogCompose.h>
#include "Measurement.h"
#include <QDir>
#include <QDirIterator>

using namespace Sm;

#define TAG_MEASUREMENTS	"Measurements"
#define TAG_MEASUREMENT		"Measurement"
#define TAG_ASSETS			"AssetsPath"
#define TAG_PARAMETER		"Parameter"
#define TAG_ENTITY			"Entity"
#define TAG_SCAN			"Scan"
#define TAG_POOL			"MeasurementPool"

#define ATTR_NAME			"name"
#define ATTR_TYPE			"type"
#define ATTR_VERSION		"version"
#define ATTR_SAVE_SCANS		"save_scans"
#define ATTR_DEBUG			"debug"
#define ATTR_DATA_PATH		"data_path"

#define FILE_MEASUREMENT_POOL_EXTENSION ".pool"
#define FILE_SCAN_EXTENSION ".scan"


//TODO Esta clase es una mierda de cabo a rabo. Replantear y simplificar



QMap<int,QString> MachineScriptReader::getAvailableScripts(QString path)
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
		//TODO: Mejorar la carga de archivos
		if(files.at(files.count() - 1).endsWith(".seq"))
		{
			QString scanFile = files.at(files.count() - 1).section(".seq",0,0);
			if(scanFile.compare(scriptName) != 0)
			{
				DSI_LOG_1(TR("Script folder %1  name and sequence file name  mismatched: %1(%2)").arg(scanFile).arg(scriptName));
				continue;
			}
		}
		if(files.at(files.count() - 2).endsWith(".meas"))
		{
			QString measFile = files.at(files.count() - 2).section(".meas",0,0);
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

bool MachineScriptReader::loadScript(int id, QString scriptsFolder, Machine *parent, MachineSequencePtr &seq, MeasurementPoolPtr &meas)
{
	seq = nullptr;
	meas = nullptr;

	QMap<int,QString> scriptsList = getAvailableScripts(scriptsFolder);

	if(!scriptsList.keys().contains(id))
	{
		DSI_LOG_WARNING(TR("Script with id %1 doesnt find. Impossible load new script.").arg(id));
		return false;
	}
	QString scriptName = scriptsList.value(id);

	QString scriptFileBeginning = scriptsFolder + QDir::separator() + QString::number(id) + "_" + scriptName + QDir::separator() + scriptName;
	if(!seq.isNull())
	{
		MachineSequencePtr kseq = MachineSequencePtr(new MachineSequence(parent));
		DSI_LOG_1(TR("Checking sequence script from : %1").arg(scriptFileBeginning  + ".seq"));
		if(!kseq->readFile(scriptFileBeginning + ".seq"))
		{
			DSI_LOG_WARNING(scriptFileBeginning + ".seq " + TR("load failed"));
			return false;
		}
		kseq->setName(scriptName);
		seq = kseq;
	}
	MeasurementPoolPtr kmeas = MeasurementPoolPtr(new MeasurementPool(scriptName));
	DSI_LOG_1(TR("Checking script measurements from : %1").arg(scriptFileBeginning  + ".meas"));
	if(!kmeas->loadScript(scriptFileBeginning + ".meas"))
	{
		DSI_LOG_WARNING(scriptFileBeginning + ".meas " + TR("load failed"));
		return false;
	}
	meas = kmeas;
	return true;
}


bool MachineScriptReader::loadScript(QString scriptName, QString scriptsFolder, Machine *parent,  MachineSequencePtr& seq, MeasurementPoolPtr& meas)
{
	seq = nullptr;
	meas = nullptr;
	QMap<int,QString> scriptsList = getAvailableScripts(scriptsFolder);

	int results = scriptsList.values().count(scriptName);
	if(!results)
	{
		DSI_LOG_WARNING(TR("Script with name %1 doesnt find. Impossible load new script.").arg(scriptName));
		return false;
	}
	else if(results > 1)
	{
		DSI_LOG_WARNING(TR("Script with name %1 duplicate. Impossible load new script.").arg(scriptName));
		return false;
	}
	return loadScript(scriptsList.key(scriptName),scriptsFolder,parent,seq,meas);

}

bool MachineScriptReader::checkscript(QString scriptName, QString scriptsFolder, Machine *parent)
{
	MachineSequencePtr seq;
	MeasurementPoolPtr meas;
	return loadScript(scriptName,scriptsFolder,parent,seq,meas);
}

bool MachineScriptReader::checkscript(int id, QString scriptsFolder, Machine *parent)
{
	MachineSequencePtr seq;
	MeasurementPoolPtr meas;
	return loadScript(id,scriptsFolder,parent,seq,meas);
}

bool MachineScriptReader::generateMeas(MeasurementPool* pool, QString path)
{
	QDomDocument doc;
	QDomProcessingInstruction xmlHeaderPI = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"" );
	doc.appendChild(xmlHeaderPI);
	QDomElement root = doc.createElement(TAG_MEASUREMENTS);
	root.setAttribute(ATTR_NAME,pool->name());
	root.setAttribute(ATTR_VERSION,pool->version());
	root.setAttribute(ATTR_DEBUG,pool->isDebugEnable() ? "true" : "false");
	root.setAttribute(ATTR_SAVE_SCANS,pool->isSaveDataEnable() ? "true" : "false");
	root.setAttribute(ATTR_DATA_PATH,pool->folderDataPath());
	doc.appendChild(root);

	QList<Measurement*> measurements = pool->getPendingMeasurements();
	for(int i = 0; i < measurements.count(); i++)
	{
		auto e = measurements[i]->createXmlMeasTag(&doc);
		root.appendChild(e);
	}

	QString endPath = path.isEmpty() ? pool->measPath() : path;
	QFile file(endPath);
	if(file.open(QIODevice::WriteOnly))
	{
		QTextStream stream(&file);
		stream << doc.toString();

		file.close();
		return true;
	}
	return false;
}





