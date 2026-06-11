#include "MeasurementPool.h"
#include "Measurement.h"
#include "MeasurementPool.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <QDir>
#include <QMap>
#include <QDirIterator>
#include <QDomElement>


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
#define ATTR_SAVE_CONDITION	"save_condition"
#define ATTR_DEBUG			"debug"
#define ATTR_DATA_PATH		"data_path"
#define ATTR_PARALLEL		"parrallel_processing"

#define FILE_MEASUREMENT_POOL_EXTENSION ".pool"
#define FILE_SCAN_EXTENSION ".scan"


namespace Sm {

	MeasurementPool::MeasurementPool(QString name) : QThread(), mName(name)
	{
		DSI_LOG_1(TR("MeasurementPool - Create new MeasurementPool with name %1").arg(name));
		qRegisterMetaType<Sm::MeasurementPool::Result>("Sm::MeasurementPool::Result");
		mCreatedDate = QDateTime::currentDateTime();
	}

	MeasurementPool::~MeasurementPool()
	{
		fRunning = false;
		if(!this->wait(20000))
			DSI_LOG_WARNING(TR("%1 - Impossible kill thread of object: %2").arg(this->metaObject()->className()).arg(mName));
		else
			DSI_LOG_1(TR("%1 - Object: %2 deleted").arg(this->metaObject()->className()).arg(mName));
		release();
		int calculatedMeasurements = mMeasurements_calculated.count();
		for(int i = 0; i < calculatedMeasurements; i++)
		{
			delete mMeasurements_calculated[i];
			mMeasurements_calculated[i] = nullptr;
		}
		mMeasurements_calculated.clear();
	}

	bool MeasurementPool::loadScript(QString filepath)
	{
		if(this->isRunning())
		{
			DSI_LOG_WARNING(TR("%1 - %2 is already processing.").arg(this->metaObject()->className()).arg(mName));
			return false;
		}
		QString pluginPath;
		CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("PluginMeasurementsPath#General#Configuration",&pluginPath);
		if(pluginPath.isEmpty())
		{
			DSI_LOG_WARNING(TR("MeasurementPool - PluginPath is empty"));
			fscriptLoaded = false;
			return false;
		}

		CProcesaConfiguracionXml xmlFile;
		if(xmlFile.LoadFile(filepath))
		{
			DSI_LOG_WARNING(TR("Impossible load Measurements file  from ") << filepath);
			return false;
		}
		QString name;
		xmlFile.GetAttribute(TAG_MEASUREMENTS,ATTR_NAME,&name);

		QString boolean;
		xmlFile.GetAttribute(TAG_MEASUREMENTS,ATTR_VERSION,&mVersion);
		if(mVersion.isEmpty())
			mVersion = "0.0";

		xmlFile.GetAttribute(TAG_MEASUREMENTS,ATTR_DATA_PATH,&mDataPath);

		xmlFile.GetAttribute(TAG_MEASUREMENTS,ATTR_DEBUG,&boolean);
		fDebug = boolean.compare("true", Qt::CaseInsensitive) == 0;

		xmlFile.GetAttribute(TAG_MEASUREMENTS,ATTR_SAVE_SCANS,&boolean);

		if(boolean.compare("true", Qt::CaseInsensitive) == 0)
		{
			QString condition;
			xmlFile.GetAttribute(TAG_MEASUREMENTS,ATTR_SAVE_CONDITION,&condition);
			if(condition.compare("onlybads", Qt::CaseInsensitive) == 0)
				mSaveData = ONLYBADS;
			else if(condition.compare("onlygoods", Qt::CaseInsensitive) == 0)
				mSaveData = ONLYGOODS;
			else
				mSaveData = ALL;
		}
		else
			mSaveData = NONE;

		xmlFile.GetAttribute(TAG_MEASUREMENTS,ATTR_PARALLEL,&boolean);
		fParallelProcessing = !(boolean.compare("false", Qt::CaseInsensitive) == 0);

		mDataFolderPath = mDataPath;
		xmlFile.GetParameter(TAG_ASSETS + QString("#") + TAG_MEASUREMENTS,&mAssetsPath);

		QStringList parameters;
		QList<QMap<QString,QString>> attrs;
		xmlFile.GetParameter(TAG_PARAMETER + QString("#") + TAG_MEASUREMENTS,&parameters,&attrs);

		for(QMap<QString,QString> param : attrs)
		{
			QString paramName = param.value("name");
			if(paramName.isEmpty())
				continue;
			QString paramValue = param.value("value");
			mScriptParameters.insert(paramName,paramValue);
		}

		if(!mDataPath.isEmpty())
		{
			QString date = mCreatedDate.toString("yyyy-MM-dd");
			QString hour = mCreatedDate.toString("HH");
			QDir dir = mDataPath + QDir::separator() + date + QDir::separator() + hour + QDir::separator() + mName;
			if(fDebug && !dir.exists())
			{
				DSI_LOG_1(TR("%1 - Create folder with name %2").arg(this->metaObject()->className()).arg(mDataPath));
				dir.mkpath(dir.absolutePath());
			}
			mDataPath = dir.absolutePath();
		}

		bool ok = this->measurementsFromFile(filepath,pluginPath,mMeasurements_pending);

		if(!ok)
		{
			fscriptLoaded = false;
			DSI_LOG_WARNING(TR("%1 - Script measurements load failed.").arg(this->metaObject()->className()));
			return false;
		}

		DSI_LOG_1(TR("%1 - Measurements loaded sucessful in %2").arg(this->metaObject()->className()).arg(mName));
		fscriptLoaded = true;
		mMeasPath = filepath;
		return true;
	}

	bool MeasurementPool::loadEntitiesFromFile(QString filepath)
	{
		QFile file(filepath);
		if (!file.open(QIODevice::ReadOnly))
		{
			DSI_LOG_WARNING(TR("%1 - Impossible load entities from file %2.").arg(this->metaObject()->className()).arg(filepath));
			return false;
		}

		QDomDocument doc;
		doc.setContent(file.readAll());
		QDomElement docElem = doc.documentElement();

		if(docElem.tagName().compare(TAG_POOL) != 0)
		{
			DSI_LOG_WARNING(TR("%1 - Impossible load entities from file %2. First tag isnt %3")
							.arg(this->metaObject()->className()).arg(filepath).arg(TAG_POOL));
			file.close();
			return false;
		}

		QDomNode node1 = docElem.firstChild();
		while(!node1.isNull())
		{
			QDomElement element1 = node1.toElement();
			if(!element1.isNull())
			{
				QString tagName = element1.tagName();
				if(tagName.compare(TAG_ENTITY) == 0)
				{
					if(!element1.hasAttribute(ATTR_NAME) || !element1.hasAttribute(ATTR_TYPE))
					{
						DSI_LOG_WARNING(TR("%1: Entity has't got name or type attributte. Parse aborted.").arg(this->metaObject()->className()));
						return false;
					}
					MachineEntityPtr entity = MachineEntityPtr(new MachineEntity(element1.attribute(ATTR_TYPE),nullptr));
					mEntities.insert(element1.attribute(ATTR_NAME),entity);

					QDomNode node2 = element1.firstChild();
					while(!node2.isNull())
					{
						QDomElement element2 = node2.toElement();
						if(!element2.isNull())
						{
							QString tag2Name = element2.tagName();
							if(tag2Name.compare(TAG_SCAN) == 0)
							{
								QDir dir(QFileInfo(filepath).absolutePath());
								QString abspath = dir.absoluteFilePath(element2.text());
								SensorScanPtr scan(DSIscanConcurrent::NewScanFromFile(abspath));
								if(scan.isNull())
								{
									DSI_LOG_WARNING(TR("%1 - Impossible load scan to entity %2.").arg(this->metaObject()->className()).arg(entity->name()));
									return false;
								}
								entity->addScan(scan);
							}
						}
						node2 = node2.nextSibling();
					}
				}
				node1 = node1.nextSibling();
			}
		}

		if(!mEntities.count())
		{
			fAllEntitiesLoaded = false;
			DSI_LOG_WARNING(TR("%1 - Entities dont find in %2").arg(this->metaObject()->className()).arg(filepath));
			return false;
		}

		fAllEntitiesLoaded = true;
		mSaveData = NONE;
		DSI_LOG_1(TR("%1 - All required entities loaded succesfully!.").arg(this->metaObject()->className()));
		return true;

	}



	bool MeasurementPool::saveEntitesToFile(const QString& path)
	{
		QDomDocument doc;
		QDomProcessingInstruction xmlHeaderPI = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"" );
		doc.appendChild(xmlHeaderPI);
		QDomElement root = doc.createElement(TAG_POOL);
		doc.appendChild(root);

		int entitiesCount = mEntities.count();
		QString entitiesPath(mDataPath);
		entitiesPath.append(QDir::separator()).append("scans").append(QDir::separator());
		QDir dir(entitiesPath);
		if(!dir.exists())
			dir.mkpath(".");

		for(int i = 0; i < entitiesCount; i++)
		{
			QString name = mEntities.keys()[i];
			MachineEntityType type = mEntities[name]->type();
			QDomElement entityXmlElem = doc.createElement(TAG_ENTITY);
			entityXmlElem.setAttribute(ATTR_NAME,name);
			entityXmlElem.setAttribute(ATTR_TYPE,type);
			for(SensorScanPtr scan : mEntities[name]->scans())
			{
				QDomElement scanXmlElem = doc.createElement(TAG_SCAN);
				QDomText textName = doc.createTextNode(QString("scans/") + scan->name() + FILE_SCAN_EXTENSION);
				scanXmlElem.appendChild(textName);
				entityXmlElem.appendChild(scanXmlElem);
				if(!scan->saveScan(entitiesPath))
					return false;
			}
			root.appendChild(entityXmlElem);
		}

		QFile file(path + QDir::separator() + this->name() + FILE_MEASUREMENT_POOL_EXTENSION);
		if(!file.open(QIODevice::WriteOnly))
		{
			DSI_LOG_WARNING(TR("%1 - Impossible create file %2").arg(this->metaObject()->className()).arg(file.fileName()));
			return false;
		}
		QTextStream stream(&file);
		stream << doc.toString();
		file.close();
		return true;
	}

	bool MeasurementPool::addEntity(MachineEntityPtr entity)
	{
		if(!fscriptLoaded)
		{
			DSI_LOG_WARNING(TR("%1 - Impossible add scan in %2. Script hasn't been loaded correctly").arg(this->metaObject()->className()).arg(mName));
			return false;
		}
		QMutexLocker locker(&mEntitiesMutex);
		QString entiyName = entity->name();
		if(entity->isReady())
			mEntities.insert(entiyName,entity);
		else
			mEntities.insert(entiyName,entity);
		DSI_LOG_1(TR("MeasurementPool - Entity %1 added to  %2").arg(entiyName).arg(mName));
		return true;
	}


	bool MeasurementPool::startProccessing()
	{
		if(!fscriptLoaded)
		{
			DSI_LOG_WARNING(TR("%1 - Impossible start processing in %2. Script hasn't been loaded correctly").arg(this->metaObject()->className()).arg(mName));
			return false;
		}
		this->start(QThread::NormalPriority);
		DSI_LOG_1(TR("MeasurementPool - processing of %1 started").arg(mName));
		return true;
	}

	void MeasurementPool::stopProcessing()
	{
		QMutexLocker locker(&mEntitiesMutex);
		// Echarle un ojo. No sé si es lo mejor abortar los escaneos aquí.
		int scansCount = mEntities.count();
		for(int i = 0; i < scansCount; i++ )
		{
			mEntities.values()[i]->abort();
		}
		fMeasurementsPoolReady = true;
		mResult = INCORRECT;
		fRunning = false;
	}


	bool MeasurementPool::isMesurementsCalculted()
	{
		return  fMeasurementsPoolReady; //!mMeasurements_pending.count() && !mMeasurements_calculating.count();
	}

	void MeasurementPool::addMetadata(QVariantMap metadata)
	{
		for(int i = 0; i < metadata.count(); i++)
			mMetadata.insert(metadata.keys()[i],metadata.values()[i]);
	}



	QString MeasurementPool::overrideParameters(const QString& str)
	{
		QString out = str;
		while(out.contains("@("))
		{
			int begin = out.indexOf("@(",0,Qt::CaseSensitive);
			int last = out.indexOf(")",begin,Qt::CaseSensitive);
			QString name = out.mid(begin+2,last-begin-2);
			out.remove(begin,last-begin+1);
			if(name.compare("ASSETS",Qt::CaseSensitive) == 0)
			{
				out.insert(begin,assetsPath());
				continue;
			}
			QString value = this->parameterScript(name);
			if(value.isEmpty())
				continue;

			out.insert(begin,value);
		}
		return out;
	}

	MachineEntityPtr MeasurementPool::entity(QString name)
	{
		SensorScanPtr scan;
		QMutexLocker locker(&mEntitiesMutex);
		if(!mEntities .contains(name))
			return nullptr;
		return mEntities[name];
	}

	bool MeasurementPool::evaluateResults()
	{
		DSI_LOG_1(TR("%1 - Checking results of measurements...").arg(this->metaObject()->className()));
		int calculatedMeasurements = mMeasurements_calculated.count();
		for(int i = 0; i < calculatedMeasurements; i++)
		{
			mResults.append(mMeasurements_calculated[i]->resultsData());

			Measurement::MeasurementResult res = mMeasurements_calculated[i]->result();
			DSI_LOG_1(TR("%1 -  result of %2 = %3 (%4).").arg(this->metaObject()->className()).arg(mMeasurements_calculated[i]->name())
					  .arg(res == Measurement::MEAS_CORRECT ? "OK" : "NO OK").arg(mMeasurements_calculated[i]->resultValue()));

			if(mResult == INCORRECT)
				continue;

			if(res > Measurement::MEAS_CORRECT &&  mMeasurements_calculated[i]->isEvaluable())
				mResult = INCORRECT;
		}
		return true;
	}


	QStringList MeasurementPool::getAvailableMeasurements(QString path)
	{
		QStringList validSMeasurementsScripts;
		QDirIterator it(path,QDir::Dirs);
		while (it.hasNext())
		{
			QDir f(it.next());
			QString scriptName = f.dirName();

			if(scriptName.compare(".") == 0 || scriptName.compare("..") == 0)
				continue;

			QStringList files = f.entryList(QDir::Files);
			for(int i = 0; i < files.count(); i++)
			{
				if(files.at(i).endsWith(".meas"))
				{
					QString measFile = files.at(0).section(".meas",0,0);
					validSMeasurementsScripts.append(scriptName);
				}
			}
		}
		return validSMeasurementsScripts;
	}

	void MeasurementPool::run()
	{
		int pendingMeasurements = mMeasurements_pending.count();
		int calculatingMeasurements = 0;

		bool lastCheck = false;
		mStartDate = QDateTime::currentDateTime();


		while(pendingMeasurements || calculatingMeasurements)
		{
			QThread::msleep(10);

			if(!fRunning)
			{
				fError = true;
				emit sgCalculatesReady(INCORRECT,QStringList());
				emit sgCalculatesAborted();
				DSI_LOG_WARNING(TR("MeasurementPool: %1 stopped!."));
				break;
			}

			if(pendingMeasurements && fAllEntitiesLoaded)
				lastCheck = true;

			if(!fParallelProcessing && !lastCheck)
				continue;

			ckeckPendingMeasurements();

			checkCalculatingMeasurements();

			pendingMeasurements = mMeasurements_pending.count();
			calculatingMeasurements = mMeasurements_calculating.count();

			if(!lastCheck)
				continue;

			// Se realiza una última  comprobación para las medidas dependiendes de otras medidas
			ckeckPendingMeasurements();
			checkCalculatingMeasurements();



			if(pendingMeasurements)
			{
				DSI_LOG_WARNING(TR("MeasurementPool: Impossible finished calculates. Not enought scans."));
				emit sgCalculatesFailed();
				fError = true;
				break;
			}
		}

		while(!fAllEntitiesLoaded && !fError)
		{
			if(!fRunning)
			{
				fError = true;
				break;
			}
			QThread::msleep(10);
		}

		if(!fError)
		{
			DSI_LOG_1(TR("%1 - Measurements calculates finished!").arg(this->metaObject()->className()));

			evaluateResults();
			mEndDate = QDateTime::currentDateTime();
			emit sgCalculatesReady(mResult,mResults);
			this->setPriority(QThread::LowestPriority);
			fMeasurementsPoolReady = true;
			release();

			QDir dir(this->dataPath());

			if(!dir.exists())
				dir.mkpath(".");

			QFile file( this->dataPath() + QDir::separator() + mName + "_results.txt");

			if(file.open(QIODevice::WriteOnly))
			{
				QTextStream stream(&file);
				stream << mResults.join("\n");
				file.close();
			}

			if(mSaveData != NONE && (mSaveData == ALL || (mResult == CORRECT && mSaveData == ONLYGOODS) || (mResult == INCORRECT && mSaveData == ONLYBADS)))
				this->saveEntitesToFile(mDataPath);


		}
		fMeasurementsPoolReady = true;
		DSI_LOG_1(TR("%1 - Thread finished").arg(this->metaObject()->className()));
	}


	void MeasurementPool::ckeckPendingMeasurements()
	{
		int pendingMeasurements = mMeasurements_pending.count();

		QList<Measurement*> toClear;

		for(int i = 0; i < pendingMeasurements; i++)
		{
			QList <MachineEntityPtr> foundEntities;
			QList <Measurement*> foundMeasurements;

			QStringList requiredEntities = mMeasurements_pending[i]->requiredEntities();
			QStringList requiredMeasurements = mMeasurements_pending[i]->requiredMeasurements();

			for(auto entityName : requiredEntities)
			{
				MachineEntityPtr entity = this->entity(entityName);
				if(entity)
					foundEntities.append(entity);
			}

			for(auto reqMeas : requiredMeasurements)
			{
				int calulatedMeasurementCount = mMeasurements_calculated.count();
				for(int m = 0; m < calulatedMeasurementCount; m++)
				{
					qDebug() << reqMeas << mMeasurements_calculated.at(m)->name();
					if(mMeasurements_calculated.at(m)->name().compare(reqMeas) == 0)
						foundMeasurements.append(mMeasurements_calculated.at(m));
				}
			}

			if(foundEntities.count() == requiredEntities.count() && foundMeasurements.count() == requiredMeasurements.count())
			{
				Measurement* m = mMeasurements_pending.at(i);

				if(m->isAsync())
					DSI_LOG_1(TR("MeasurementPool - init async calculation of measurement %1 in %2.").arg(m->name()).arg(mName));
				else
					DSI_LOG_1(TR("MeasurementPool - init  calculation of measurement %1 in %2.").arg(m->name()).arg(mName));

				if(fDebug && m->isDebugEnable())
				{
					QString debugPath(mDataPath);
					debugPath.append(QDir::separator()).append("debug").append(QDir::separator());
					QDir dir(debugPath);

					if(!dir.exists())
						dir.mkpath(".");

					m->setDebugPath(debugPath);
				}
				else
					m->enableDebug(false);

				if(mMetadata.contains(QString("OFFSET_PARAM_%2").arg(m->name())))
				{
					float currentOffset = m->offsetValue();			// TODO: cambiar esto
					qreal newOffset = mMetadata.value(QString("OFFSET_PARAM_%2").arg(m->name())).toDouble();
					m->setOffsetValue(currentOffset + newOffset);
				}

				m->startCalculate(foundEntities,foundMeasurements);

				if(!m->isReady())
				{
					mMeasurements_calculating << m;
					toClear << m;
				}
				else
				{
					if(m->isCalculated())
						DSI_LOG_1(TR("%1 -  calculates measurement %2 in %3 finished!.").arg(this->metaObject()->className()).arg(m->name()).arg(mName));
					else
						DSI_LOG_WARNING(TR("%1 -  calculates measurement %2 in %3 aborted!.").arg(this->metaObject()->className()).arg(m->name()).arg(mName));
					mMeasurements_calculated << m;
					toClear << m;
				}
			}
		}

		while(toClear.count())
		{
			Measurement* m = toClear.takeLast();
			mMeasurements_pending.removeAll(m);
		}
	}

	void MeasurementPool::checkCalculatingMeasurements()
	{
		int calculatingMeasurements = mMeasurements_calculating.count();
		QList<Measurement*> toClear;

		for(int i = 0; i < calculatingMeasurements; i++)
		{
			QList <SensorScanPtr> scans;
			if(mMeasurements_calculating[i]->isReady())
			{
				Measurement* m =  mMeasurements_calculating.at(i);
				if(m->isCalculated())
					DSI_LOG_1(TR("%1 -  calculates measurement %2 in %3 finished!.").arg(this->metaObject()->className()).arg(m->name()).arg(mName));
				else
					DSI_LOG_WARNING(TR("%1 -  calculates measurement %2 in %3 aborted!.").arg(this->metaObject()->className()).arg(m->name()).arg(mName));
				mMeasurements_calculated <<m;
				toClear << m;
			}
		}

		while(toClear.count())
		{
			Measurement* m = toClear.takeLast();
			mMeasurements_calculating.removeAll(m);
		}
	}

	void MeasurementPool::release()
	{
		int pendingMeasurements = mMeasurements_pending.count();
		for(int i = 0; i < pendingMeasurements; i++)
		{
			delete mMeasurements_pending[i];
			mMeasurements_pending[i] = nullptr;
		}

		int calculatingMeasurements = mMeasurements_calculating.count();
		for(int i = 0; i < calculatingMeasurements; i++)
		{
			delete mMeasurements_calculating[i];
			mMeasurements_calculating[i] = nullptr;
		}

		mMeasurements_pending.clear();
		mMeasurements_calculating.clear();
	}

	bool MeasurementPool::measurementsFromFile(QString xmlpath, QString pluginsPath, QList<Measurement *> &measurements)
	{
		bool error = false;

		QFile file(xmlpath);
		if (file.open(QIODevice::ReadOnly))
		{
			QDomDocument doc;
			doc.setContent(file.readAll());
			QDomElement docElem = doc.documentElement();
			if(docElem.tagName().compare(TAG_MEASUREMENTS) != 0)
			{
				DSI_LOG_WARNING(TR("%1: Impossible read Measurements from xml. first tag is not measurements").arg(Q_FUNC_INFO));
				return false;
			}

			QDomNode n = docElem.firstChild();

			while(!n.isNull())
			{
				QDomElement e = n.toElement();
				if(!e.isNull())
				{

					QString tagName = e.tagName();
					if(tagName.compare(TAG_MEASUREMENT) == 0)
					{
						Measurement* m = Measurement::LoadPlugin(e,pluginsPath,this);
						if(!m)
						{
							error = true;
							break;
						}
						if(m->isEnable())
							measurements.append(m);
					}
				}
				n = n.nextSibling();
			}
			file.close();

			if(error)
			{
				int count = measurements.count();
				for(int i = 0; i < count; i++)
				{
					delete measurements[i];
				}
				measurements.clear();
				return false;
			}
			return true;
		}
		return false;
	}

}


