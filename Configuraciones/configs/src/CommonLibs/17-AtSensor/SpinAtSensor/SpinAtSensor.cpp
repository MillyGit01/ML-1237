#include "SpinAtSensor.h"

// Librerías DSI
#include <02-AuxFunctions/SavGolayFilter.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <17-AtSensor/AtSensorBase/AtSensorParameters.h>
#include <17-AtSensor/SpinAtScan/SpinAtScan.h>

// Librerías OpenCv
#include <opencv2/opencv.hpp>

// Librerías Qt
#include <QString>


static bool SensorATFirstLoad = true;

void* NewSensor(const char* init_xml_filename)
{
	if(SensorATFirstLoad)
	{
		DSI_LOG_1(TR("SensorAT Compiled: %1").arg(QDateTime::currentDateTime().toString(" dd-MM-yyyy on HH-mm-ss")));
		SensorATFirstLoad = false;
	}
	SpinAtSensor* sensor = new SpinAtSensor(init_xml_filename);
	return (void*) sensor;
}


SpinAtSensor::SpinAtSensor(const QString& init_xml_filename)
	: AtSensorBase(init_xml_filename)
{
	loadConfigFromXml(mXmlPath);
}

SpinAtSensor::~SpinAtSensor()
{

}


bool SpinAtSensor::loadConfigFromXml(const QString& xmlPath)
{
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml AT configuration from %1").arg(xmlPath));
		return false;
	}

	bool ok = true;
	ok &= config.GetParameter("TurnResolution#Sensor",&mTurnResolution,0);
	config.GetParameter("AngleProfileOffset#Sensor",&mAngleProfileOffset,0);

	if(!ok)
		return false;

	return AtSensorBase::loadConfigFromXml(xmlPath);
}

void SpinAtSensor::newAcquisition(AtFrame frame)
{
	if(mCurrentPointsCount >= mMaxPointsCount)
	{
		DSI_LOG_WARNING(TR("Frames discarted in scan %3. Maximum of points reached %1 (%2)").arg(mCurrentPointsCount).arg(mMaxPointsCount).arg(mScanName));
		return;
	}

	if(frame.count() != mAcquisitionScans.count())
	{
		DSI_LOG_ERROR(TR("%1 - Number of AtFrameData and scans created dismatched"));
		return;
	}

	for(int i = 0; i < mAcquisitionScans.count(); i++)
		mAcquisitionScans[i]->addFrame(frame[i]);

	mCurrentPointsCount += frame.first().pointsCount;

	if(mCurrentPointsCount >= mMaxPointsCount)
		this->stopAcquisition();
}

void SpinAtSensor::started(int aoisCount)
{

	for(int i = 0; i < aoisCount; i++)
	{
		QString aoiName;
		if(aoisCount > 1)
			aoiName.append("_").append(QString::number(i));
		SpinAtScanPtr newScan = SpinAtScanPtr(new  SpinAtScan(mScanName + aoiName,mTurnResolution,mProfileWidth));
		newScan->setSensor(this);
		newScan->setSavePath(this->mOutputFilename);
		newScan->setAngleProfileOffset(mAngleProfileOffset);
		DSIsensorConcurrentInterface::addScan(newScan);
		mAcquisitionScans.append(newScan);
	}

	mCurrentPointsCount = 0;
	mMaxPointsCount = mTurnResolution * mProfileWidth;
	mEncoderStartValue =  mAt->getParameter(AT_PARAM_ENCODER_VALUE).toInt();
}

void SpinAtSensor::stopped()
{
	mAcquisitionScans.clear();
	mEncoderStopValue =  mAt->getParameter(AT_PARAM_ENCODER_VALUE).toInt();
	mEncoderStopValue =  mAt->getParameter(AT_PARAM_ENCODER_VALUE).toInt();
	int dif = mEncoderStopValue - mEncoderStartValue;
	DSI_LOG_1(TR("Encoder value before : %1 - Encoder value after: %2 - Encoder increment : %3").arg(mEncoderStartValue).arg(mEncoderStopValue).arg(dif));
}





