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
 * @file AtSensorCore.cpp
 * @author Daniel Pérez García
 * @date 2020/05/20
 */
#include "AtSensorCore.h"
#include "AtSensorChunkData.h"
#include "AtSensorParameters.h"

// Librerías DSI
#include <02-AuxFunctions/SavGolayFilter.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <15-Camera/ReadWriteMatRaw.h>

// Librerías Common vision blox
#include <cvb/_cexports/c_core_3d.h>
#include <cvb/point_cloud_factory.hpp>
#include <cvb/driver/discovery_information.hpp>
#include <cvb/driver/driver.hpp>
#include <cvb/ui/ui.hpp>
#include <cvb/genapi/node_map.hpp>
#include <cvb/driver/stream.hpp>
#include <cvb/core_3d.hpp>

// Librerías OpenCv
#include <opencv2/opencv.hpp>

// Librerías Qt
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QString>
#include <QList>
#include <QVector3D>
#include <QMetaEnum>
#include <QMutex>
#include <QSemaphore>








AtSensorCore::AtSensorCore(AtsInfo info)
	: mAtInfo(info)
{
	mBufferMutex = new QMutex;
	mStopSemaphore = new QSemaphore(1);
}

AtSensorCore::~AtSensorCore()
{
	this->stopAcquisition();
	void sg_deviceClosed();
	delete mBufferMutex;
	delete mStopSemaphore;
	//	if(!this->wait(1000))
	//	{
	//		DSI_LOG_WARNING(TR("%1 - impossible delete sensor with serial %2 in 10000 ms. Trying again...").arg(this->metaObject()->className()).arg(mAtInfo.serial));;
	//	}
	// Ahora se usa el semáforo en vez del wait, más elegante
}

bool AtSensorCore::openDevice()
{
	if (!mDevice)
	{
		// Busqueda de sensor por serial
		mDevice = CreateDevice(mAtInfo.serial,mAtInfo.binPath,mAtInfo.port);

		if(!mDevice)
			return false;

		DSI_LOG_1(this->metaObject()->className() <<TR(" - Sensor with serial %1  added.").arg(mAtInfo.serial));

		if(!mAtInfo.settingsFolder.isEmpty())
			loadSensorAtSettings();

		// Se descargan los parámetros de calibración del sensor
		Cvb::NodeMapPtr cameraNodeMap = mDevice->NodeMaps()["Device"];

		//auto files = cameraNodeMap->AvailableFiles();
		if(QDir::tempPath().isEmpty())
		{
			DSI_LOG_WARNING(TR("%1 - Temp directory from OS hasn't been found.").arg(this->metaObject()->className()));
			return false;
		}
		QString user = QDir::home().dirName();
		QString calibrationPath = QString("%1/CalibrationFileSensorAT%2_%3.dat").arg(QDir::tempPath()).arg(mAtInfo.serial).arg(user);

		cameraNodeMap->DownloadFile(calibrationPath.toStdString(), "UserData");

		// Se genera el objeto de calibración
//#define CVB_VERSION_13_04
#ifdef CVB_VERSION_13_04
		mCalib = Cvb::Calibrator3D::Load<Cvb::Calibrator3D>(calibrationPath.toStdString());
#else
		mCalib = Cvb::Calibrator3D::Load(calibrationPath.toStdString());
#endif
		if(mCalib)
		{
			DSI_LOG_1(this->metaObject()->className() << TR(" - Calibration of sensor %1 loaded").arg(mAtInfo.serial));
			emit sg_deviceOpened();
			return true;
		}
		else
		{
			DSI_LOG_WARNING(this->metaObject()->className() << " - Calibration load failed");
			mDevice = nullptr;
			return false;
		}
	}
	DSI_LOG_WARNING(this->metaObject()->className() << " - Sensor at device is already created");
	return false;
}


void AtSensorCore::readStartupParameters()
{
	mChannelsCount = 0;
	mOutChannels = 0;

	if(this->getParameter(AT_DC0_ENABLE).toBool())
	{
		mOutChannels.setFlag(DC0,this->getParameter(AT_DC0_ENABLE).toBool());
		mChannelsCount++;
	}

	if(this->getParameter(AT_DC1_ENABLE).toBool())
	{
		mOutChannels.setFlag(DC1);
		mChannelsCount++;
	}

	if(this->getParameter(AT_DC2_ENABLE).toBool())
	{
		mOutChannels.setFlag(DC2);
		mChannelsCount++;
	}

	mOutAoisCount = this->getParameter(AT_AOIS_COUNT).toInt();
	mProfilesPerFrame = this->getParameter(AT_PROFILES_PER_FRAME).toInt();
	mProfileWidth = this->getParameter(AT_PARAM_WIDTH).toInt();
	mPayloadSize = this->getParameter(AT_PAYLOAD_SIZE).toInt();
	mChunkMode = this->getParameter(AT_CHUNK_MODE_ACTIVE).toBool();
	this->setParameter(AT_RESET_FRAME_COUNT_COMMAND);
	this->setParameter(AT_RESET_ENCODER_COUNT_COMMAND);


	mCountFrame = 0;
	mProfilesRate = 0;
}


bool AtSensorCore::startAcquisition()
{
	if(!mDevice)
	{
		if(!openDevice())
		{
			DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible start acquisition."));
			return false;
		}
	}
	if(mAcquiring)
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Acquisition is already started."));
		return true;
	}

	this->readStartupParameters();

	this->start(QThread::TimeCriticalPriority);

	mAcquiring = true;

	emit sg_acquisitionStarted();
	DSI_LOG_1(this->metaObject()->className() << TR(" - starting acquisition of sensor with SN:") << mAtInfo.serial);

	return true;

}

void AtSensorCore::setInitPosition(QVector3D pos, QVector3D ori)
{
	mInitPos = pos;
	mInitOri = ori;
}


bool AtSensorCore::stopAcquisition()
{
	if(this->mDevice == nullptr)
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR("Stop acquisition, sensor is not initiated"));
		return false;
	}

	if(mAcquiring)
	{
		DSI_LOG_1(this->metaObject()->className() << TR(" - stopping acquisition"));
		mAcquiring = false;
		mStopSemaphore->acquire(1);		// NOTE: Preguntar a Mario si le afecta mucho
		emit sg_acquisitionStopped();
	}
	return true;
}

int AtSensorCore::getBufferFrameCount()
{
	QMutexLocker locker(mBufferMutex);
	return mBuffer.count();
}


QList<QMap<QString,Cvb::ImagePtr>>  AtSensorCore::SplitImage(Cvb::ImagePtr in,int imageWidth, int imageHeight,  int frameSize, DCchannels chanels, int aoisCount)
{
	int channelsCount = 0;

	chanels.testFlag(DC0) ? channelsCount++ : channelsCount;
	chanels.testFlag(DC1) ? channelsCount++ : channelsCount;
	chanels.testFlag(DC2) ? channelsCount++ : channelsCount;

	if(!channelsCount)
	{
		DSI_LOG_WARNING(TR("AtSensorCore::SplitImage- Not enought channels in the image."));
		return QList<QMap<QString,Cvb::ImagePtr>>();
	}

	if(aoisCount < 1)
	{
		DSI_LOG_WARNING(TR("AtSensorCore::SplitImage - Not enought aois in the image."));
		return QList<QMap<QString,Cvb::ImagePtr>>();
	}

	QList<QList<Cvb::ImagePtr>> outImgs;

	int expectedHeight = frameSize * aoisCount * channelsCount;

	if(expectedHeight > imageHeight)
	{
		DSI_LOG_WARNING(TR("AtSensorCore::SplitImage - Image received height(%1) is lower than expected image(%2).")
						.arg(imageHeight).arg(expectedHeight));
		return QList<QMap<QString,Cvb::ImagePtr>>();
	}

	// Se busca el inicio de cada una de las imágenes
	QList<QList<Cvb::LinearAccessData>> outLinearAccess;
	for(int aoi = 0; aoi < aoisCount; aoi++)
	{
		outLinearAccess.insert(aoi,QList<Cvb::LinearAccessData>());
		outImgs.insert(aoi,QList<Cvb::ImagePtr>());
		for(int i = 0; i < channelsCount; i++)
		{
			Cvb::ImagePtr single = Cvb::ImagePtr(new Cvb::Image(imageWidth,frameSize,1,in->Plane(0).DataType()));
			outLinearAccess[aoi].insert(i,single->Plane(0).LinearAccess());
			outImgs[aoi].append(single);
		}
	}

	// Get linear access to the base image
	Cvb::LinearAccessData multidata = in->Plane(0).LinearAccess();
	int rowSize = multidata.XInc() * imageWidth;
	for (int row = 0; row < frameSize; row++)
	{
		int itbase = rowSize* row * channelsCount * aoisCount;

		for(int aoi = 0; aoi < aoisCount; aoi++)
		{
			int aoiJump = rowSize * channelsCount * aoi;
			for (int channel = 0; channel < channelsCount; channel++)
			{
				int channelJump = rowSize * channel;
				std::uint8_t* srcRow = (std::uint8_t*) multidata.BasePtr() + itbase + aoiJump + channelJump;
				std::uint8_t* destRow = (std::uint8_t*) outLinearAccess[aoi][channel].BasePtr() + row * rowSize;
				memcpy((void*)destRow,(void*)srcRow, rowSize);
			}
		}
	}

	QList<QMap<QString,Cvb::ImagePtr>> out;
	for(int aoi = 0; aoi < aoisCount; aoi++)
	{
		QMap<QString,Cvb::ImagePtr> aoiData;
		if(chanels.testFlag(DC0))
			aoiData.insert("DC0",outImgs[aoi].takeFirst());
		if(chanels.testFlag(DC1))
			aoiData.insert("DC1",outImgs[aoi].takeFirst());
		if(chanels.testFlag(DC2))
			aoiData.insert("DC2",outImgs[aoi].takeFirst());
		out.append(aoiData);

	}

	return out;
}

void AtSensorCore::run()
{
	if(!mDevice)
	{
		DSI_LOG_ERROR(this->metaObject()->className() <<" - Impossible init acquisiton thread");
		mAcquiring = false;
		return;
	}

	Cvb::StreamPtr stream = mDevice->Stream();

	QElapsedTimer elglobal;
	elglobal.start();

	QElapsedTimer elframe;
	elframe.start();

	mBufferMutex->lock();
	mBuffer.clear();
	mBufferMutex->unlock();

	mLastFrame = AtFrame();
	try
	{
		stream->Start();
		DSI_LOG_1(TR("%1 -  Sensor with serial %2 started. Frame size:%3 Aois count: %4. Channels actived: %5%6%7").arg(this->metaObject()->className())
				  .arg(mAtInfo.serial).arg(mProfilesPerFrame).arg(mOutAoisCount)
				  .arg(mOutChannels.testFlag(DC2) ? "DC2" : "").arg(mOutChannels.testFlag(DC1) ? ", DC1" : "").arg(mOutChannels.testFlag(DC0) ? ", D0" : ""));
		int timeoutsCount = 0;
		while (mAcquiring)
		{
			auto waitResult = stream->WaitFor(std::chrono::milliseconds(10));
			if (waitResult.Status != Cvb::WaitStatus::Ok)
			{
				timeoutsCount ++;
				if(waitResult.Status == Cvb::WaitStatus::Abort)
				{
					DSI_LOG_WARNING(TR("%1 - Streamming abort. Frame %2.").arg(this->metaObject()->className()).arg(mCountFrame));
					QElapsedTimer el;
					el.start();
					stream->Stop();
					stream->Start();
					DSI_LOG_WARNING(TR("%1 - Streamming restarted! %2 ms").arg(this->metaObject()->className()).arg(el.elapsed()));
				}
				if(timeoutsCount > mAtInfo.timeoutAcquisition_ms / 10)
				{
					DSI_LOG_WARNING(TR("%1 - Streamming failed. ¡%2 ms Timeout!.").arg(this->metaObject()->className()).arg(mAtInfo.timeoutAcquisition_ms));
					mAcquiring = false;
				}
				continue;
			}

			timeoutsCount = 0;

			int channelsCount = 0;
			channelsCount =  mOutChannels.testFlag(DC0) ? channelsCount + 1 : channelsCount;
			channelsCount =  mOutChannels.testFlag(DC1) ? channelsCount + 1: channelsCount;
			channelsCount =  mOutChannels.testFlag(DC2) ? channelsCount + 1: channelsCount;

			qint64 frameElapsed = elframe.elapsed();
			mProfilesRate = 1.0 / qreal(frameElapsed) * 1000 * mProfilesPerFrame ;
			elframe.start();


			std::shared_ptr<Cvb::StreamImage> imgAcq = waitResult.Image;    // NOTE: OJO! - Esta imagen es reutilizada por stream en la siguiente adquisición. Copiar en caso de querer usar en otro lado.


			// Se divide la imagen en funcion de los canales utilizados
			int height = imgAcq->Height();
			QList<QMap<QString,Cvb::ImagePtr>> images = SplitImage(imgAcq,mProfileWidth, height, mProfilesPerFrame, mOutChannels,mOutAoisCount);

			if(images.isEmpty())
			{
				DSI_LOG_WARNING(TR("%1 - Corrupt image received.").arg(this->metaObject()->className()));
				continue;
			}

			mCountFrame++;



			QList<AtSensorChunkData::AcqInfo> chunks;
			if(mChunkMode)
				chunks = AtSensorChunkData::Deserialize(imgAcq,mPayloadSize);


			auto createCvImg = [](Cvb::ImagePtr in) -> cv::Mat
			{
				int width = in->Width();
				int height = in->Height();
				Cvb::LinearAccessData data = in->Plane(0).LinearAccess();
				cv::Mat m(height,width,CV_16UC1);
				memcpy(m.ptr(0),(void*)data.BasePtr(), data.XInc() * width * height);
				return m;
			};

			AtFrame resultFrame;
			for(int i = 0; i < images.count(); i++)
			{
				AtFrameData newAtFrame;

				newAtFrame.time = QDateTime::currentDateTime();
				if(mOutChannels.testFlag(DC0))
				{
					newAtFrame.img_dc0 = images[i]["DC0"];
					newAtFrame.cvImg_dc0 = createCvImg(newAtFrame.img_dc0);
				}

				if(mOutChannels.testFlag(DC1))
				{
					newAtFrame.img_dc1 = images[i]["DC1"];
					newAtFrame.cvImg_dc1 = createCvImg(newAtFrame.img_dc1);
				}

				if(mOutChannels.testFlag(DC2))
				{
					newAtFrame.img_dc2 = images[i]["DC2"];
					newAtFrame.cvImg_dc2 = createCvImg(newAtFrame.img_dc2);
					newAtFrame.pointsCount = newAtFrame.cvImg_dc2.rows * newAtFrame.cvImg_dc2.cols;
				}

				newAtFrame.calibrator = mCalib;

				if(mPointsOutputEnable & mAcquiring)
				{
					Cvb::AffineMatrix3D m;
					m = mCalib->ExtrinsicMatrix();
					m.SetTranslation(Cvb::Vector3D<double>(mInitPos.x(),mInitPos.y(),mInitPos.z()));
					m.SetMatrix(Cvb::Matrix3D(mInitOri.x(),mInitOri.y(),mInitOri.z()));
					mCalib->SetExtrinsicMatrix(m);

					AtCV3DPointsCompositePtr points(new CV3DPointsComposite());

#ifdef __AT_FLOAT_DATA_TYPE__
					int error = CVC_ERROR_FROM_HRES(Cvb::CExports::CVC3DCreateCalibratedPointCloudFromRangeMap(newAtFrame.img_dc2->Handle(),mCalib->Handle(),Cvb::CExports::CVC3DPCF_DTFloat,points->composite));
#else
					int error = CVC_ERROR_FROM_HRES(Cvb::CExports::CVC3DCreateCalibratedPointCloudFromRangeMap(newAtFrame.img_dc2->Handle(),mCalib->Handle(),Cvb::CExports::CVC3DPCF_DTDouble,points->composite));
#endif

					if(error)
					{
						DSI_LOG_WARNING(TR("%1 - Impossible generate cloud of points from range map frame (Cvb error: %2)").arg(Q_FUNC_INFO).arg(error));
						continue;
					}

#ifdef __AT_FLOAT_DATA_TYPE__
					error = CVC_ERROR_FROM_HRES(Cvb::CExports::CVC3DPointCloudGetPointFsPointer(points->composite,points->points,points->size));
#else
					error = CVC_ERROR_FROM_HRES(Cvb::CExports::CVC3DPointCloudGetPointDsPointer(points->composite,points->points,points->size));
#endif

					if(error)
					{
						DSI_LOG_WARNING(TR("%1 - Impossible generate points from cvb compoisite (Cvb error: %2)").arg(Q_FUNC_INFO).arg(error));
						continue;
					}

					newAtFrame.pointsComposite = points;
				}
				newAtFrame.chunkData = chunks;
				resultFrame.append(newAtFrame);
			}
			mLastFrame = resultFrame;
			if(mTestMode)
				continue;
			addFrame(resultFrame);
		}

		DSI_LOG_1(TR("%1 -  Sensor with serial %2 stopped (%3 ms)").arg(this->metaObject()->className()).arg(mAtInfo.serial).arg(elglobal.elapsed()));
		stream->Stop();
		mProfilesRate = 0;
		mBufferMutex->lock();
		mBuffer.clear();
		mBufferMutex->unlock();

		mStopSemaphore->release(1);
	}
	catch (const Cvb::CvbException& e)
	{
		DSI_LOG_WARNING(TR("%1 - Exception catched: %2").arg(this->metaObject()->className()).arg(e.what()));
		mStopSemaphore->release(1);
		mAcquiring = false;
	}
}

void AtSensorCore::addFrame(AtFrame result)
{
	QMutexLocker locker(mBufferMutex);
	if(mBuffer.count() > mOverloadedSize)
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Buffer overloaded ( > %1)").arg(mOverloadedSize));
	mBuffer.append(result);
}


Cvb::DevicePtr AtSensorCore::CreateDevice(int serial, QString binPath, int port)
{
	if(serial < 0)
	{
		DSI_LOG_WARNING("AtSensorCore - Serial AT device invalid");
		return nullptr;
	}
	try
	{
		Cvb::String accessToken;
		std::vector<Cvb::DiscoveryInformation> cameras = Cvb::DeviceFactory::Discover(Cvb::DiscoverFlags::FindAll);

		for(const auto &infodevice : cameras)
		{
			Cvb::String devModel {"Unset"};
			infodevice.TryGetProperty(Cvb::Driver::DiscoveryProperties::DeviceSerialNumber, devModel);
			if(Cvb::UI::CvbToQt(devModel).compare(QString::number(serial)) == 0)
			{
				DSI_LOG_1("AtSensorCore - Found sensor with serial: " << QString::fromStdString(std::string(devModel)) << ".Trying to open it..");

				Cvb::DevicePtr found  = Cvb::DeviceFactory::Open(Cvb::UI::QtToCvb(binPath),port,0);

				if (found)
					return found;

				DSI_LOG_WARNING("AtSensorCore - Sensor with serial " << QString::fromStdString(std::string(devModel)) << " failed to open.");
				return nullptr;
			}
		}
		DSI_LOG_WARNING("AtSensorCore - No sensor found.");
	}
	catch(const Cvb::CvbException& e)
	{
		DSI_LOG_WARNING(TR("AtSensorCore - Impossible found sensor with serial %1. Error: %2.").arg(serial).arg(e.what()));
	}

	return nullptr;
}


AtFrame AtSensorCore::takeFrame()
{
	AtFrame result;
	QMutexLocker locker(mBufferMutex);

	if(!mBuffer.isEmpty())
		result = mBuffer.takeFirst();

	return result ;
}


bool AtSensorCore::setParameter(QString name, QString value, bool writeLog)
{
	try
	{
		if(!mDevice)
			return false;

		Cvb::NodeMapPtr cameraNodeMap = mDevice->NodeMaps()["Device"];
		if(cameraNodeMap)
		{
			Cvb::NodePtr node = cameraNodeMap->Node(name.toStdString().c_str());
			if(node)
			{
				if(!node->IsWriteable())
				{
					DSI_LOG_WARNING(TR("Impossible writte name : %1. It is read only.").arg(name));
					return false;
				}

				bool ok = false;

				if (typeid(*node) == typeid(Cvb::IntegerNode))		//NOTE: Probar node.get() para evitar el warning
				{
					int val = value.toInt(&ok);
					if(ok)
					{
						//Proteger
						auto integerNode = std::dynamic_pointer_cast<Cvb::IntegerNode>(node);
						integerNode->SetValue(val);
					}
				}
				else if (typeid(*node) == typeid(Cvb::FloatNode))
				{
					double val = value.toDouble(&ok);
					if(ok)
					{
						auto doubleNode = std::dynamic_pointer_cast<Cvb::FloatNode>(node);
						doubleNode->SetValue(val);
					}
				}
				else if (typeid(*node) == typeid(Cvb::StringNode))
				{
					auto strNode = std::dynamic_pointer_cast<Cvb::StringNode>(node);
					strNode->SetValue(value.toStdString().c_str());
				}
				else if (typeid(*node) == typeid(Cvb::BooleanNode))
				{
					int val = value.toInt(&ok);
					if(ok)
					{
						auto strNode = std::dynamic_pointer_cast<Cvb::BooleanNode>(node);
						strNode->SetValue(val ? true : false);
					}
				}
				else if (typeid(*node) == typeid(Cvb::CommandNode))
				{
					ok = true;
					auto commandNode = std::dynamic_pointer_cast<Cvb::CommandNode>(node);
					commandNode->Execute();
				}
				else
				{
					DSI_LOG_WARNING(TR("%1 - Node %2 type value is not implemeted").arg(Q_FUNC_INFO).arg(name));
					return  false;
				}

				if(writeLog)
					DSI_LOG_1_IF_ELSE(ok,(TR("Parameter %1 value setted to: %2").arg(name).arg(value)),
									  (TR("%1 - Fail setting name %1 to %2)").arg(Q_FUNC_INFO).arg(name).arg(value)));



				return ok;
			}
			DSI_LOG_WARNING(TR("%1 - Node %2 has not created.)").arg(Q_FUNC_INFO).arg(name));
		}
	}
	catch(const Cvb::CvbException& e)
	{
		DSI_LOG_WARNING(TR("%1 - Impossible set %3  with value %4 (%2)").arg(Q_FUNC_INFO).arg(e.what()).arg(name).arg(value));
	}

	return false;
}

QVariant AtSensorCore::getParameter(QString name)
{
	try
	{
		if(!mDevice)
		{
			DSI_LOG_WARNING(TR("%1 - Impossible get parameter. First initialice the sensor.").arg(this->metaObject()->className()));
			return QVariant();
		}
		Cvb::NodeMapPtr cameraNodeMap = mDevice->NodeMaps()["Device"];
		if(cameraNodeMap)
		{
			Cvb::NodePtr node = cameraNodeMap->Node(name.toStdString().c_str());
			if(node)
			{
				if(!node->IsReadable())
				{
					DSI_LOG_WARNING(TR("Impossible read parameter: %1.").arg(name));
					return false;
				}

				if (typeid(*node) == typeid(Cvb::IntegerNode))
				{
					auto integerNode = std::dynamic_pointer_cast<Cvb::IntegerNode>(node);
					return QVariant(int(integerNode->Value()));
				}
				else if (typeid(*node) == typeid(Cvb::FloatNode))
				{
					auto doubleNode = std::dynamic_pointer_cast<Cvb::FloatNode>(node);
					return QVariant(doubleNode->Value());
				}
				else if (typeid(*node) == typeid(Cvb::StringNode))
				{
					auto strNode = std::dynamic_pointer_cast<Cvb::StringNode>(node);
					return QVariant(Cvb::UI::CvbToQt(strNode->Value()));
				}
				else if (typeid(*node) == typeid(Cvb::StringRegNode))
				{
					auto strNode = std::dynamic_pointer_cast<Cvb::StringRegNode>(node);
					return QVariant(Cvb::UI::CvbToQt(strNode->Value()));
				}
				else if (typeid(*node) == typeid(Cvb::BooleanNode))
				{
					auto booleanNode = std::dynamic_pointer_cast<Cvb::BooleanNode>(node);
					return QVariant(booleanNode->Value());
				}
				else
				{
					DSI_LOG_WARNING(TR("%1 - Node %2 type value is not implemeted").arg(Q_FUNC_INFO).arg(name));
					return  QVariant();
				}
			}
			DSI_LOG_WARNING(TR("%1 - Node %2 has not created. Impossible read it.)").arg(Q_FUNC_INFO).arg(name));
		}
	}
	catch(const Cvb::CvbException& e)
	{
		DSI_LOG_WARNING(TR("%1 - Impossible read parameter %3 (%2)").arg(Q_FUNC_INFO).arg(e.what()).arg(name));
	}
	catch(const std::invalid_argument& e)
	{
		DSI_LOG_WARNING(TR("%1 - Impossible read parameter %3 (%2)").arg(Q_FUNC_INFO).arg(e.what()).arg(name));
	}

	return QVariant();
}


bool AtSensorCore::loadSensorAtSettings()
{
	if(!mDevice)
		return false;
	if(mAtInfo.settingsFolder.isEmpty())
	{
		DSI_LOG_WARNING("No settings folder found. Impossible load names from file");
		return true;
	}
	try
	{
		std::map<Cvb::String, Cvb::NodeMapPtr> nodemaps = mDevice->NodeMaps();
		for(std::map<Cvb::String, Cvb::NodeMapPtr>::iterator it = nodemaps.begin(); it != nodemaps.end(); it++)
		{
			QString configName = Cvb::UI::CvbToQt(it->first);
			if(configName.compare("Device",Qt::CaseSensitive) != 0)
				continue;
			QString fileName = QString("%1/%2.gcs").arg(mAtInfo.settingsFolder).arg(configName);
			it->second->LoadSettings(Cvb::UI::QtToCvb(fileName));
		}
		DSI_LOG_1(TR("%1 - Loaded At settings to sensor with serial %2)").arg(this->metaObject()->className()).arg(mAtInfo.serial));
		return true;
	}
	catch(const Cvb::CvbException& e)
	{
		DSI_LOG_WARNING(TR("%1 - Impossible read At settings (%2)").arg(Q_FUNC_INFO).arg(e.what()));
	}

	return false;
}

bool AtSensorCore::saveSensorAtSettings()
{
	if(!mDevice)
		return false;

	if(mAtInfo.settingsFolder.isEmpty())
	{
		DSI_LOG_WARNING("No settings folder found. Impossible save names to file");
		return false;
	}
	try
	{
		std::map<Cvb::String, Cvb::NodeMapPtr> nodemaps = mDevice->NodeMaps();
		for(std::map<Cvb::String, Cvb::NodeMapPtr>::iterator it = nodemaps.begin(); it != nodemaps.end(); it++)
		{
			QString configName = Cvb::UI::CvbToQt(it->first);
			if(configName.compare("Device",Qt::CaseSensitive) != 0)
				continue;
			QString fileName = QString("%1/%2.gcs").arg(mAtInfo.settingsFolder).arg(configName);
			it->second->SaveSettings(Cvb::UI::QtToCvb(fileName));
		}
		return true;
	}
	catch( const Cvb::CvbException& e)
	{
		DSI_LOG_WARNING(TR("%1 - Impossible save At settings (%2)").arg(Q_FUNC_INFO).arg(e.what()));
	}

	return false;
}

