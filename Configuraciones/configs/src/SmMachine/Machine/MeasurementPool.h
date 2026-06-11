#ifndef MEASUREMENTPOOL_H
#define MEASUREMENTPOOL_H

#include <15-DSIsensorConcurrentInterface/DSIsensorConcurrentInterface.h>

#include <Machine/MachineEntity.h>
#include <QThread>
#include <QMutex>
#include <QMap>
#include <QVariantList>

namespace Sm {

class Measurement;
class  MeasurementPool : public QThread
{
		Q_OBJECT

		enum SavesScansCondition { ALL, ONLYGOODS, ONLYBADS, NONE  };

	public:
		enum Result { CORRECT, INCORRECT };

	private:

		QMap<QString,MachineEntityPtr> mEntities;
		QStringList mRequiredScanNames;
		QMap<QString,QString> mScriptParameters;


		QList<Measurement*> mMeasurements_pending;
		QList<Measurement*> mMeasurements_calculating;
		QList<Measurement*> mMeasurements_calculated;

		QStringList mResults;
		Result mResult = CORRECT;
		QVariantMap mMetadata;

		QMutex mEntitiesMutex;
		QString mName;
		QString mVersion;
		QDateTime mCreatedDate;
		QDateTime mStartDate;
		QDateTime mEndDate;
		QString mMeasPath;
		QString mDataPath;
		QString mDataFolderPath;

		QString mAssetsPath;

		bool fMeasurementsPoolReady = false;
		bool fAllEntitiesLoaded = false;
		bool fscriptLoaded = false;
		bool fError = false;
		bool fRunning = true;
		bool fDebug = false;
		SavesScansCondition mSaveData = NONE;
		bool fParallelProcessing = true;


		SensorScanPtr scan(QString name);

	public:
		MeasurementPool(QString name = QString());
		~MeasurementPool();
		bool loadScript(QString filepath);
		bool loadEntitiesFromFile(QString filepath);
		bool saveEntitesToFile(const QString& path);
		bool addEntity(MachineEntityPtr entity);
		bool startProccessing();
		void stopProcessing();
		bool isEntitiesFinished()		{ return fAllEntitiesLoaded; }
		bool error()					{ return fError; }
		QString name()					{ return mName; }
		QString version()				{ return mVersion; }
		bool isDebugEnable()			{ return fDebug; }
		bool isSaveDataEnable()			{ return mSaveData != NONE; }
		//bool isScansRealesed();
		void setName(QString name)		{ mName = name; }
		bool isMesurementsCalculted();
		bool isScriptLoaded()			{ return fscriptLoaded; }
		QString parameterScript(QString key)		{ return mScriptParameters.value(key); }

		QString dataPath()				{ return mDataPath; }
		QString folderDataPath() const  { return mDataFolderPath; }
		void setDebugPath(QString path) { mDataPath = path;}
		void enableDebug()				{ fDebug = true; }
		void disableDebug()				{ fDebug = false; }

		bool isReady()					{ return fMeasurementsPoolReady; }
		QStringList getResults()		{ return mResults; }
		Result getResult()				{ return mResult;  }

		QList<Measurement*> getCalculatedMeasurements() { return mMeasurements_calculated; }
		QList<Measurement*> getPendingMeasurements() { return mMeasurements_pending; }

		void addMetadata(QString name, QVariant contents)					    {  mMetadata.insert(name, contents); }
		void addMetadata(QVariantMap metadata);
		QVariant getMetadata(QString name, QVariant defaultValue = QVariant())  { return mMetadata.value(name,defaultValue); }

		QDateTime getCreatedDateTime()		{ return mCreatedDate; }
		QDateTime getStartDateTime()		{ return mStartDate; }
		QDateTime getEndDateTime()			{ return mEndDate; }

		QString assetsPath() const			{ return mAssetsPath; }
		QString measPath() const			{ return mMeasPath; }
		QString overrideParameters(const QString& str);

		static QStringList getAvailableMeasurements(QString path);
		MachineEntityPtr entity(QString name);


	private:
		void setEntitiesFinished()			{ fAllEntitiesLoaded = true; }
		bool evaluateResults();


	private:
		void run() override;
		void checkEntities();
		void ckeckPendingMeasurements();
		void checkCalculatingMeasurements();
		void release();
		bool measurementsFromFile(QString xmlpath, QString pluginsPath, QList<Measurement *>& measurements);
		bool parseEntityXml(QDomElement& element);

	signals:
		void sgCalculatesReady(Sm::MeasurementPool::Result result, QStringList measurements);
		void sgCalculatesFailed();
		void sgCalculatesAborted();

		friend class Machine;

};
typedef QSharedPointer<MeasurementPool> MeasurementPoolPtr;

}
#endif // MEASUREMENTPOOL_H
