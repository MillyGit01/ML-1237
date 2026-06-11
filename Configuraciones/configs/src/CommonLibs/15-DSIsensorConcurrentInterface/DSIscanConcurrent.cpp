#include "DSIscanConcurrent.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <QLibrary>
#include <QDir>

DSIscanConcurrent::DSIscanConcurrent(QString name, QString type, DSIsensorConcurrentInterface *sensor)
	: QThread(), mName(name), mType(type), mSensor(sensor)
{
	mCreatedDate = QDateTime::currentDateTime();
	qRegisterMetaType<SensorScanPtr> ("SensorScanPtr");
}

DSIscanConcurrent* DSIscanConcurrent::NewScan(QString name, QString type)
{
	QString path;
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Plugin_Path#General#Configuration", &path);
	QLibrary *plugin = new QLibrary(path+QDir::separator()+"lib" + type);
	if(!plugin->load())
	{
		LogManager::factoryLogManager()->EscribirTexto((TR("Plugin load failed")+DOSPTOS+type+PUNTO+plugin->errorString()).toStdString(), LogManager::log_warning, true);
		return NULL;
	}
	CreateScan ns = (CreateScan) plugin->resolve("NewScan");
	if(ns == NULL)
	{
		LogManager::factoryLogManager()->EscribirTexto((TR("Scan wasn't loaded, no 'NewScan' method found")).toStdString(), LogManager::log_error, true);
		return NULL;
	}
	DSIscanConcurrent *scan = ns(name.toStdString().c_str());

	if(scan != nullptr)
		return scan;

	return nullptr;
}

DSIscanConcurrent* DSIscanConcurrent::NewScanFromFile(QString path)
{
	if(!path.endsWith(".scan"))
	{
		DSI_LOG_WARNING(TR("Impossible load scan from %1. Extension file has to be \".scan\"."));
		return nullptr;
	}

	CProcesaConfiguracionXml xml;
	if(xml.LoadFile(path))
	{
		DSI_LOG_WARNING(TR("Impossible load \".scan\" file  from %1. Xml load failed.").arg(path));
		return nullptr;
	}
	QString type, name;
	bool ok = true;
	ok &= xml.GetParameter("Name#ScanFile",&name);
	ok &= xml.GetParameter("Type#ScanFile",&type);

	if(!ok)
	{
		LogManager::factoryLogManager()->EscribirTexto(TR("Impossible load scan from %1. Attributte type or name are missing.").arg(path).toStdString(), LogManager::log_warning, true);
		return nullptr;
	}

	DSIscanConcurrent* scan =  NewScan(name,type);
	if(!scan)
		return nullptr;

	if(!scan->loadScan(path))
	{
		delete scan;
		scan = nullptr;
	}

	return scan;
}
