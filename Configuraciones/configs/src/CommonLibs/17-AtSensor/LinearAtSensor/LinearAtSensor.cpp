#include "LinearAtSensor.h"

// Librerías DSI
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <17-AtSensor/AtSensorBase/AtSensorCore.h>
#include <17-AtSensor/LinearAtScan/LinearAtScan.h>

// Librerías Common vision blox
//#include <iCVCore3D.h>

// Librerías Qt
#include <QElapsedTimer>


static bool SensorATFirstLoad = true;

void* NewSensor(const char* init_xml_filename)
{
	if(SensorATFirstLoad)
	{
		DSI_LOG_1(TR("SensorAT Compiled: %1").arg(QDateTime::currentDateTime().toString(" dd-MM-yyyy on HH-mm-ss")));
		SensorATFirstLoad = false;
	}
	LinearAtSensor* sensor = new LinearAtSensor(init_xml_filename);
	return (void*) sensor;
}

LinearAtSensor::LinearAtSensor(const QString& init_xml_filename)
	: AtSensorBase(init_xml_filename)
{
	qRegisterMetaType<AtFrame>("AtFrame");
	loadConfigFromXml(mXmlPath);
}

LinearAtSensor::~LinearAtSensor()
{
}

bool LinearAtSensor::loadConfigFromXml(const QString& xmlPath)
{
	return AtSensorBase::loadConfigFromXml(xmlPath);
}

void LinearAtSensor::newAcquisition(AtFrame frame)
{
	for(int i = 0; i < mAcquisitionScans.count(); i++)
		mAcquisitionScans[i]->addFrame(frame.at(i));
	emit sgNewAtFrame(frame);
	mCurrentFramesForScanCount++;
}

void LinearAtSensor::started(int aoisCount)
{
	for(int i = 0; i < aoisCount; i++)
	{
		QString aoiName;
		if(aoisCount > 1)
			aoiName.append("_").append(QString::number(i));
		LinearAtScanPtr newScan = LinearAtScanPtr(new  LinearAtScan(mScanName + aoiName,mProfileWidth,mInitPos,mInitOri));
		newScan->setSensor(this);
		newScan->setSavePath(this->mOutputFilename);
		translateScanParameters();
		newScan->setIncrementY(mScanIncrementY);
		newScan->setIncrementDirection(mDirectionY);
		mAcquisitionScans.append(newScan);					// Buffer de escaneos de adquisición para controlar los frames de la adquisición actual
		DSIsensorConcurrentInterface::addScan(newScan);		// Buffer de escaneos principal de del sensor (puede haber escaneos de adquisiciones anterirores si nadie los consumió)
	}

	if(mAutoReleaseScans)
		this->releaseScans();
}

void LinearAtSensor::stopped()
{
	for(int i = 0; i < mAcquisitionScans.count(); i++)
	{
		LinearAtScanPtr scan = mAcquisitionScans[i];
		scan->finishScan();
		DSI_LOG_1(QString("Scan %1  acquisition finished!. CaputedFrames = %2").arg(scan->name()).arg(mCurrentFramesForScanCount));
	}
	mAcquisitionScans.clear();								// Se liberan los scans de la clase LinearAtSensor quedando en el buffer de DSIsensorConcurrent
}

void LinearAtSensor::translateScanParameters()
{
	if(mScanSettings.contains("incrementy"))
		setScanIncrement(mScanSettings.value("incrementy").toDouble());
	if(mScanSettings.contains("directiony"))
		setScanIncrementDirection(mScanSettings.value("directiony").compare("positive",Qt::CaseInsensitive) == 0 ? AtScanBase::POSITIVE : AtScanBase::NEGATIVE);
}


