#include "LinearAtScan.h"

#include "../AtSensorBase/AtSensorCore.h"
#include "../AtSensorBase/AtSensorParameters.h"

#include <03-DSIplusUtil/LogCompose.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <04-Xml/procesaconfiguracionxml.h>

#include <QThread>
#include <QTextStream>
#include <QFile>
#include <QDir>
#include <QDomDocument>
#include <QElapsedTimer>

#include <opencv2/opencv.hpp>

#define TAG_SCAN "ScanFile"
#define TAG_NAME "Name"
#define TAG_TYPE "Type"
#define TAG_TURN_RESOLUTION "TurnResolution"
#define TAG_PROFILE_RESOLUTION "ProfileResolution"
#define TAG_PATH "File"
#define TAG_DATE "Date"



static bool LinearAtScanFirstLoad = true;
void* NewScan(const char* name)
{
	if(LinearAtScanFirstLoad)
	{
		DSI_LOG_1(TR("LinearAtScan Compiled: %1.").arg(QDateTime::currentDateTime().toString(" dd-MM-yyyy on HH-mm-ss")));
		LinearAtScanFirstLoad = false;
	}
	LinearAtScan* scan = new LinearAtScan(name);
	return (void*) scan;
}


LinearAtScan::LinearAtScan(QString mName, int profileResolution, QVector3D initialPos, QVector3D initialDirection)
	: AtScanBase(mName,__AT_LINEAR_SCAN_TYPE__,profileResolution), mInitialPos(initialPos), mInitialDirection(initialDirection)
{
}

LinearAtScan::~LinearAtScan()
{
	if(!isReady())				// Si el escaneo no ha terminado se aborta
		this->abort();

	if(!mMutex.tryLock(10000))	// Se espera a capturar el mutex al menos 10 segundos por si se están guardando los datos aun
	{
		DSI_LOG_WARNING(TR("LinearAtScan - Scan deletion with name %2 is taking longer than 10 seconds.").arg(name()));
		this->terminate();
	}

	mMutex.unlock();
}


void LinearAtScan::run()
{
	QMutexLocker locker(&mMutex);

	mData = cv::Mat(BUFFER_PROFILES_SIZE, mProfileResolution,CV_32FC4);
	this->loadSensorSettings();
	int globalProfile = 0;
	int nFramesProcessed = 0;
	while(mRunning && !mAbort )
	{
		AtFrameData frame = takeFrame();
		if(!frame.isValid())
		{
			QThread::usleep(500);
			continue;
		}

		QMutexLocker dataLocker(&this->mDataMutex);

		int cols = frame.cvImg_dc2.cols;
		int currPointFrame = 0;

		if(frame.img_dc0.get() != 0)
		{
			if(mData0.empty())
				mData0 = cv::Mat(BUFFER_PROFILES_SIZE, mProfileResolution,CV_16U);
			Cvb::LinearAccessData data = frame.img_dc0->Plane(0).LinearAccess();
			mData0.resize(mData0.rows + frame.cvImg_dc2.rows);
			memcpy(mData0.ptr(globalProfile),(void*)data.BasePtr(), data.XInc() * frame.cvImg_dc2.rows * frame.cvImg_dc2.cols);
		}

		if(frame.img_dc1.get() != 0)
		{
			if(mData1.empty())
				mData1 = cv::Mat(BUFFER_PROFILES_SIZE, mProfileResolution,CV_16U);
			Cvb::LinearAccessData data = frame.img_dc1->Plane(0).LinearAccess();
			mData0.resize(mData0.rows + frame.cvImg_dc2.rows);
			memcpy(mData1.ptr(globalProfile),(void*)data.BasePtr(), data.XInc() * frame.cvImg_dc2.rows * frame.cvImg_dc2.cols);
		}


		/** NOTE: El perfil por defecto se da en los ejes xz y el sensor incrementa siempre una unidad en el eje Y con cada perfil.
		 Si se rota el sensor en la posición dada a la calibración se seguirá añadiendo una unidad en la dirección del eje Y del sensor
		 incrementandose su proyección en cada una  de los ejes. Ya que no es un comportamiento muy natural se recomienda no girar el perfil
		 en la calibración salvo en el eje Y. En caso de sernecesario reimplementar el plugin **/

		for(int r = 0 ; r < frame.cvImg_dc2.rows;  r++, globalProfile++)
		{
			if(globalProfile == mData.rows)
				mData.resize(mData.rows + BUFFER_PROFILES_SIZE);

			ushort* profile = frame.cvImg_dc2.ptr<ushort>(r);
			float*  outData = mData.ptr<float>(globalProfile);

			qreal incrementY =  mIncrementY * globalProfile;
			if(mIncrementYDirection == NEGATIVE)
				incrementY = -incrementY;

			for (int c = 0; c < cols; c++, currPointFrame++, mScanPointsCount++)
			{
				float* it = outData + c * 4;
				AtCVC3DPoint* currentPointIt = frame.pointsComposite->points  +  currPointFrame;
				it[0] = float(currentPointIt->X);
				it[1] = mInitialPos.y() + incrementY;
				it[2] = float(currentPointIt->Z);
				it[3] = float(profile[c]);
			}
		}
		nFramesProcessed++;
	}

	if(mAbort)
	{
		DSI_LOG_WARNING(TR("%1 - Scan %2 aborted!").arg(this->metaObject()->className()).arg(name()));
		return;
	}

	this->mDataMutex.lock();
	mData.resize(globalProfile);
	mData0.resize(globalProfile);
	mData1.resize(globalProfile);
	if(mCropSize > 0)
	{
		// Se recorta la imagen
		QElapsedTimer el;
		el.start();
		int cropSize = std::min(mCropSize,mData.cols);
		int offsetSize = std::min(mData.cols - cropSize, mCropOffset);
		mData = mData(cv::Rect(offsetSize,0,cropSize,mData.rows)).clone();
		if(!mData0.empty())
			mData0 = mData0(cv::Rect(offsetSize,0,cropSize,mData.rows)).clone();
		if(!mData1.empty())
			mData1 = mData1(cv::Rect(offsetSize,0,cropSize,mData.rows)).clone();

	}
	this->mDataMutex.unlock();
	mReady = true;

	DSI_LOG_1(TR("%1 - Scan %1 ready!").arg(this->metaObject()->className()));
	if(!mSavePath.isEmpty())
	{
		DSI_LOG_1(TR("%1 - Scan %1 saving...").arg(this->metaObject()->className()));
		this->saveScan(mSavePath);
	}

}

void LinearAtScan::loadSensorSettings()
{

	// Función para carga de parámetros.
	auto loadParameters =  [&](QString name, QString parameter)
	{
		bool ok;
		int value = parameter.toInt(&ok);
		if(!ok)
		{
			DSI_LOG_1(TR("%1 - %2 impossible load setting %3 with value: %3").arg(this->metaObject()->className(),this->name(),name,parameter));
			return;
		}
		if(name.compare(SCAN_SETTING_CROP_WIDTH,Qt::CaseInsensitive) == 0)
			mCropSize = value;
		else if(name.compare(SCAN_SETTING_CROP_OFFSET,Qt::CaseInsensitive) == 0)
			mCropOffset = value;
		DSI_LOG_1(TR("%1 - %2 added setting %3 with value %4").arg(this->metaObject()->className(),this->name(),name,parameter));	//TODO Comentar una vez comprobado
	};



	QList<QString> keys = mScanSettings.keys();
	for(int i = 0; i < mScanSettings.count(); i++)
	{
		QString settingName = keys.value(i);

		// Si continue namespace se busca el nombre del escaneo
		if(settingName.contains("::"))
		{
			QString scanName = settingName.section("::",0,0).trimmed();
			QString settingNameFiltered = settingName.section("::",1,1).trimmed();
			if(scanName.isEmpty())
			{
				DSI_LOG_WARNING(TR("%1 - Scan name in  setting is empty.").arg(this->metaObject()->className()));
				continue;
			}
			// Solo se compara la terminación por lo que se podrá poner el nombre completo del escaneo o solamente el número final en caso de multiples aois
			if(this->name().endsWith(scanName))
				loadParameters(settingNameFiltered,mScanSettings.value(settingName));
		}
		else
		{
			//Si no contiene namespace se añade directamente
			loadParameters(settingName,mScanSettings.value(settingName));
		}
	}
}


