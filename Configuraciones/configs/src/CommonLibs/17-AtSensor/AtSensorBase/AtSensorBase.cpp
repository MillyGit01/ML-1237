/****************************************************************************
* Copyright (c) 2021  DSI PLUS                                              *
*                                                                           *
* All rights reserved.                                                      *
*                                                                           *
* Redistribution and use in source and/or binary forms, with or without     *
* modification, are NOT permitted without specific prior written permission.*
*                                                                           *
* Redistributions in binary form must reproduce the above copyright	        *
* notice, this list of conditions and the following disclaimer in the       *
* documentation and/or other materials provided with the distribution.      *
*                                                                           *
* Neither the name of DSI+ nor the names of its contributor                 *
* may be used to endorse or promote products derived from this              *
* software without specific prior written permission.                       *
*                                                                           *
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS       *
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT         *
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR     *
* A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT      *
* OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,     *
* SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT           *
* LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,     *
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON         *
* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR        *
* TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF        *
* THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH      *
* DAMAGE.                                                                   *
 ****************************************************************************/

/**
 * @file AtSensorBase.cpp
 * @author Daniel Pérez García
 * @date 2020/05/20
 */
#include "AtSensorBase.h"
#include "AtSensorParameters.h"
#include "AtSensorUI.h"

// Librerías DSI
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <15-Camera/ReadWriteMatRaw.h>

// Librerías OpenCv
#include <opencv2/opencv.hpp>

// Librerías Qt
#include <QElapsedTimer>
#include <QFile>
#include <QString>
#include <QList>
#include <QVector3D>
#include <QTimer>
#include <QSemaphore>


#define CVC_ERROR_FROM_HRES(h)   ((h) & 0x7FFFFFFF)


AtSensorBase::AtSensorBase(const QString& initXmlFile)
{
	DSI_LOG_1(this->metaObject()->className() << " - Initializing sensor At...");
	if(!initXmlFile.isEmpty())
		loadConfigFromXml(initXmlFile);
	mStopSemaphore = new QSemaphore(1);
	mWatchdogTimer = new QTimer();
	connect(mWatchdogTimer,&QTimer::timeout,this,&AtSensorBase::onWatchDog);
}

AtSensorBase::~AtSensorBase()
{
	this->close();
	delete mWatchdogTimer;
	delete mStopSemaphore;
}

int AtSensorBase::initialize()
{
	if(!mAt)
		mAt = new AtSensorCore(mAtInfo);

	if(!mAt->isReady())
	{
		if(!mAt->openDevice())
		{
			DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible start acquisition, sensor is not initiated"));
			return SENSOR_ERR_OPEN;
		}
	}
	if(mWatchdogBehaviour > 0)
		mWatchdogTimer->start(mWatchdogTimeout);
	return SENSOR_NO_ERROR;
}

int AtSensorBase::close()
{
	this->stopAcquisition();
	if(mWatchdogBehaviour > 0)
		mWatchdogTimer->stop();
	delete mAt;
	mAt = nullptr;
	return  SENSOR_NO_ERROR;
}

bool AtSensorBase::loadConfigFromXml(const QString& xmlPath)
{
	// Lectura de los parámetros de configuración por defecto:
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml AT configuration from %1").arg(xmlPath));
		return false;
	}

	bool ok = true;
	int kNumber;
	ok &= config.GetParameter("Id#Sensor",&kNumber,-1);
	this->mSensorId = kNumber;
	ok &= config.GetParameter("Name#Sensor",&this->mSensorName);
	ok &= config.GetParameter("Serial#Sensor",&mAtInfo.serial,-1);
	ok &= config.GetParameter("SettingsAtFolder#Sensor",&mAtInfo.settingsFolder);
	ok &= config.GetParameter("BinPath#Sensor",&mAtInfo.binPath);
	ok &= config.GetParameter("BinPort#Sensor",&mAtInfo.port,-1);
	config.GetParameter("WatchdogTimeout#Sensor",&mWatchdogTimeout,mWatchdogTimeout);

	QString kStr;
	config.GetParameter("WatchdogBehaviour#Sensor",&kStr);

	if(kStr.compare("DisableSensor") == 0)
		mWatchdogBehaviour = DISABLE_SENSOR;
	else if(kStr.compare("CheckParameters") == 0)
		mWatchdogBehaviour = CHECK_PARAMETERS;
	else
		mWatchdogBehaviour = DEACTIVATED;

	QStringList parameters;
	QList<QMap<QString,QString>> attrs;
	ok &= config.GetParameter("Standoff#Sensor",&parameters,&attrs);
	QMap<QString,QString> attributes = attrs.first();
	mStandoff.setX(attributes.value("x").toFloat());
	mStandoff.setY(attributes.value("y").toFloat());
	mStandoff.setZ(attributes.value("z").toFloat());

	if(ok)
	{
		DSI_LOG_1(this->metaObject()->className() << TR(" - Plugin sensor AT  xml configuration with serial %1 loaded correctly").arg(mAtInfo.serial));
		mXmlPath = xmlPath;
		return true;
	}

	DSI_LOG_WARNING(TR("%1: Some xml parameters failed to be loaded").arg(Q_FUNC_INFO));
	return false;
}

int AtSensorBase::getFramesSinceStarted() const
{
	return mAt->getFrameSinceStart();
}


int AtSensorBase::startAcquisition(QVector3D initialPositionIn, QVector3D initialOrientationIn, QDateTime startAcquisition)
{
	if(!mAt)
		this->initialize();

	if(!mAt->isReady())
	{
		DSI_LOG_WARNING("SensorAtBase - First initialize sensor AT.");
		return SENSOR_ERR_OPEN;
	}

	if(mAt->isRunning())
	{
		DSI_LOG_WARNING("SensorAtBase - Sensor AT is aleready running. Impossible start a new acquisition.");
		return SENSOR_ERR_OPEN;
	}

	mInitPos = initialPositionIn;
	mInitOri = initialOrientationIn;

	mAt->setInitPosition(mInitPos,mInitOri);

	mAcquiring = true;

	mProfileWidth = mAt->getParameter(AT_PARAM_WIDTH).toUInt();

	this->start(QThread::HighPriority);

	if(mWatchdogBehaviour > 0)
		mWatchdogTimer->stop();

	DSI_LOG_1(this->metaObject()->className() << TR(" - Sensor acquisition started"));

	mStartedDateTime = startAcquisition;

	return SENSOR_NO_ERROR;


}

int AtSensorBase::stopAcquisition()
{
	if(!mAt || !mAt->isReady())
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - SensorAtCore is not initiated."));
		return SENSOR_ERR_OPEN;
	}

	if(!mAcquiring)
	{
		mForceStop = false;
		DSI_LOG_1(this->metaObject()->className() << TR(" - Sensor %1 is already stopped.").arg(mSensorName));
		return SENSOR_NO_ERROR;
	}

	DSI_LOG_1(this->metaObject()->className() << TR(" - Stopping acquisition of sensor ") << mSensorName);

	mAcquiring = false;

	mStopSemaphore->acquire(1);		// NOTE: Preguntar a Mario si le afecta

	if(mWatchdogBehaviour > 0)
		mWatchdogTimer->start(mWatchdogTimeout);
	return SENSOR_NO_ERROR;
}

int AtSensorBase::forceStop()
{
	mForceStop = true;
	return this->stopAcquisition();
}

bool AtSensorBase::waitAcquisitionFinish(int timeout)
{
	QElapsedTimer el;
	el.start();
	timeout = std::max(1,timeout); // Se asegura un timeout mínimo de 1 ms
	while(el.elapsed() < timeout)
	{
		if(!this->isRunning())
			return true;
	}
	return false;
}

QWidget *AtSensorBase::getUI(QWidget *parent)
{
	AtSensorUI* w = new AtSensorUI(mAt, parent);
	w->setAttribute(Qt::WA_DeleteOnClose);
	return w;
}


void AtSensorBase::run()
{
	if(!mAt->isReady() || !mAt->startAcquisition())
	{
		DSI_LOG_ERROR(this->metaObject()->className() << TR(" - Impossible init acquisition in sensor %1. SensorAtCore doesnt exist.").arg(mSensorName));
		mAcquiring = false;
		return;
	}

	started(mAt->getAoisCount());

	Q_ASSERT(!mLastScan.isNull());

	// TODO: actualizar unicamente los escaneos nuevos
	for(auto s : qAsConst(mScans))
		s->setSettings(mScanSettings);


	while (mAcquiring)
	{
		AtFrame result = mAt->takeFrame();
		if(result.isEmpty())
		{
			QThread::usleep(500);
			continue;
		}

		newAcquisition(result);

	}
	stopped();
	mAt->stopAcquisition();
	if(!mForceStop)
	{
		DSI_LOG_1(this->metaObject()->className() << TR(" - Sensor %1 stopped.").arg(mSensorName));
	}
	else
	{
		DSI_LOG_WARNING(TR("%1 - Sensor %2 forcibly stopped. All scans discarded!").arg(this->metaObject()->className()).arg(mSensorName));
		this->releaseScans();
		mForceStop = false;
	}
	mStopSemaphore->release();

	this->quit();
	this->wait();
}

void AtSensorBase::onWatchDog()
{

	switch (mWatchdogBehaviour)
	{
		case CHECK_PARAMETERS:
		{
			QString name = mAt->getParameter("DeviceVendorName").toString();
			QString deviceModelName = mAt->getParameter("DeviceModelName").toString();
			QString deviceManufacturerInfo = mAt->getParameter("DeviceManufacturerInfo").toString();
			QString deviceVersion = mAt->getParameter("DeviceVersion").toString();
			QString deviceSerialNumber = mAt->getParameter("DeviceSerialNumber").toString();
			QString deviceFirmwareVersion = mAt->getParameter("DeviceFirmwareVersion").toString();
			QString deviceVendorName = mAt->getParameter("DeviceVendorName").toString();
			float deviceTemperature = mAt->getParameter("DeviceTemperature").toFloat();

			DSI_LOG_1(TR("Watchdog jumped!. Gettting status from sensor: \t\n"));
			DSI_LOG_1(TR("DeviceVendorName: %1 - ").arg(name) +
					  TR("DeviceModelName: %1 - ").arg(deviceModelName) +
					  TR("DeviceManufacturerInfo: %1 - ").arg(deviceManufacturerInfo) +
					  TR("DeviceVersion: %1 ").arg(deviceVersion));
			DSI_LOG_1(TR("DeviceSerialNumber: %1 - ").arg(deviceSerialNumber) +
					  TR("DeviceFirmwareVersion: %1 - ").arg(deviceFirmwareVersion) +
					  TR("DeviceVendorName: %1 - ").arg(deviceVendorName) +
					  TR("DeviceTemperature: %1.").arg(deviceTemperature));
		}
			break;
		case DISABLE_SENSOR:
		{
			this->close();
		}
			break;

		default:
			break;
	}
}

int AtSensorBase::setParam(QString name, QString value, bool writeLog)
{
	if(name.startsWith("scan::clearScanSettings"))
	{
		mScanSettings.clear();
		return SENSOR_NO_ERROR;
	}
	else if(name.startsWith("scan::"))
	{
		mScanSettings.insert(name.remove(0,6),value);
		return SENSOR_NO_ERROR;
	}

	if(!mAt)
		this->initialize();

	bool ok = mAt->setParameter(name,value,writeLog);
	return ok ? SENSOR_NO_ERROR : SENSOR_PARAM_NOT_FOUND;
}

QVariant AtSensorBase::getParam(QString name) const
{
	if(!mAt)
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" %1 - Impossible get parameter from  sensor %2. SensorAtCore doesnt exist.")
						.arg(this->metaObject()->className()).arg(mSensorName));
		return QVariant();
	}

	return mAt->getParameter(name);
}





