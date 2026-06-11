#ifndef DSISCANCONCURRENT_H
#define DSISCANCONCURRENT_H

#include <QThread>
#include <QMutex>
#include <QDateTime>
#include <QMap>
#include <QSharedPointer>
#include <opencv2/opencv.hpp>



class DSIsensorConcurrentInterface;
class DSIscanConcurrent: public QThread
{
		Q_OBJECT

	protected:
		QString mName;
		QString mType;
		QDateTime mCreatedDate;
		QDateTime mProcessedDate;
		QMap<QString,QString> mScanSettings;
		DSIsensorConcurrentInterface* mSensor = nullptr;
		QString mSavePath;
		int mScanPointsCount = 0;
		QMutex mDataMutex;			//< Mutex para el control de acceso a los datos
		cv::Mat mData;

	public:
		enum Output { CILYNDRICAL, CARTESIAN, POLAR, UNDEFINED } mOutput = CILYNDRICAL;

	public:
		DSIscanConcurrent(QString name, QString type = "Generic", DSIsensorConcurrentInterface *sensor = nullptr);
		virtual ~DSIscanConcurrent()									{ }

		void setSensor(DSIsensorConcurrentInterface* sensor)	{ mSensor = sensor; }

		virtual void abort()	= 0;
		virtual void finishScan()	= 0;
		virtual bool loadScan(QString path)				{	(void) path; return false; }
		virtual bool saveScan(QString path)				{	(void) path; return false; }
		virtual bool isReady()	 = 0;

		void setSavePath(QString path)					{	mSavePath = path;			}
		QString savePath() const						{	return mSavePath;			}
		QString name() const							{	return mName;				}
		QString type() const							{	return mType;				}
		QDateTime createdDate() const					{	return mCreatedDate;		}
		QDateTime processedDate() const					{	return mProcessedDate;		}
		ulong pointsCount() const						{	return mScanPointsCount;	}
		Output outputType() const						{	return mOutput;				}
		DSIsensorConcurrentInterface* sensor()			{	return mSensor;				}
		const cv::Mat img()								{	return mData;				}
		void lockData()									{   mDataMutex.lock();			}
		void unlockData()								{   mDataMutex.unlock();			}

		QString setting(QString key) const				{	return mScanSettings.value(key);	}
		void addSetting(QString key, QString value)		{	mScanSettings.insert(key,value);	}
		void setSettings(QMap<QString,QString> metadata){	mScanSettings = metadata;		}
		void clearSettings()							{	mScanSettings.clear();			}

		static DSIscanConcurrent *NewScan(QString name, QString type);
		static DSIscanConcurrent *NewScanFromFile(QString path);
		typedef DSIscanConcurrent* (*CreateScan)(const char*);

	protected:
		void setType(QString type)  { mType = type; }

	signals:
		void sgCalculated();
		friend class DsiSensorConcurrentInterface;
};

typedef QSharedPointer<DSIscanConcurrent>  SensorScanPtr;


#endif // DSISCANCONCURRENT_H
