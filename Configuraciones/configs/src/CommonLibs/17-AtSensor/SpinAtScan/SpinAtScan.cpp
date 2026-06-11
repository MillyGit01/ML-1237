#include "SpinAtScan.h"

#include <02-AuxFunctions/SavGolayFilter.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <17-AtSensor/AtSensorBase/AtSensorBase.h>
#include <17-AtSensor/AtSensorBase/AtSensorParameters.h>

// Librerías Common vision blox
#include <cvb/_cexports/c_core.h>


// Opencv library
#include <opencv2/opencv.hpp>

// Librerías Qt
#include <QElapsedTimer>
#include <QFile>
#include <QString>
#include <QList>
#include <QVector>
#include <QDomDocument>
#include <QFileInfo>
#include <QDir>
#include <QTextStream>


#include <15-Camera/ReadWriteMatRaw.h>

// Librerías Qt
#include <QElapsedTimer>

#define TAG_SCAN "ScanFile"
#define TAG_NAME "Name"
#define TAG_TYPE "Type"
#define TAG_TURN_RESOLUTION "TurnResolution"
#define TAG_PROFILE_OFFSET "AngleProfileOffset"
#define TAG_PROFILE_RESOLUTION "ProfileResolution"
#define TAG_DC0 "DC0"
#define TAG_DC1 "DC1"
#define TAG_DC2 "DC2"
#define TAG_DATE "Date"



static bool SpinAtScanFirstLoad = true;
void* NewScan(const char* name)
{
	if(SpinAtScanFirstLoad)
	{
		DSI_LOG_1(TR("SpinAtScan Compiled: %1.").arg(QDateTime::currentDateTime().toString(" dd-MM-yyyy on HH-mm-ss")));
		SpinAtScanFirstLoad = false;
	}
	SpinAtScan* scan = new SpinAtScan(name);
	return (void*) scan;
}


SpinAtScan::SpinAtScan(QString name, int turnResolution, int profileResolution)
	: AtScanBase(name,__AT_CIRCULAR_SCAN_TYPE__,profileResolution), mTurnResolution(turnResolution)
{
	mScanMaxPoints = profileResolution * turnResolution;
	DSI_LOG_1(TR("Created new %1 -  name %2 , profileResolution %3, turn resolution:  %4, maxScanPoints: %5").arg(__AT_CIRCULAR_SCAN_TYPE__)
			  .arg(name).arg(profileResolution).arg(turnResolution).arg(mScanMaxPoints));
}

void SpinAtScan::setAngleProfileOffset(int offset)
{
	if(offset == mAngleProfileOffset)
		return;

	QString sensorName = "Unknowed";
	if(this->sensor())
	{
		sensorName = this->sensor()->getSensorName();
	}
	DSI_LOG_1(TR("%1 - Profile offset set to %2 in scan %3 from sensor %4  ").arg(this->metaObject()->className()).arg(mAngleProfileOffset).arg(this->name()).arg(sensorName));
	mAngleProfileOffset = offset;
}

SpinAtScan::~SpinAtScan()
{
	mAbort = true;
	DSI_LOG_1(TR("%1 - deleting scan with name %2").arg(this->metaObject()->className()).arg(this->name()));
	if(!this->wait(30000))
	{
		DSI_LOG_WARNING(TR("%1 - impossible delete scan with name %2 in 10000 ms. Trying again...").arg(this->metaObject()->className()).arg(this->name()));;
		this->wait();
	}
}

void SpinAtScan::run()
{
	DSI_LOG_1(TR("Init scan %1 processing").arg(mName));

	QElapsedTimer el;
	el.start();

	mScanPointsCount = 0;

	bool running = true;

#ifdef __AT_FLOAT_DATA_TYPE__
	mData = cv::Mat(mTurnResolution,mProfileResolution,CV_32FC4);
#else
	mData = cv::Mat(mTurnResolution,mProfileResolution,CV_64FC4);
#endif

	this->loadSensorSettings();

	while(running && !mAbort)
	{
		AtFrameData frame = takeFrame();

		if(!frame.isValid())
		{
			QThread::msleep(10);
			continue;
		}

		ulong cols = ulong(frame.cvImg_dc2.cols);
		ulong rows = ulong(frame.cvImg_dc2.rows);

		AtCVC3DPoint* calibratedPoints = frame.pointsComposite->points;


		QElapsedTimer calcTime;
		calcTime.start();

		// DSI_LOG_1(TR("%1 - Frame %1 taked!").arg(mCurrentFrameCount + 1));

		for(ulong r = 0; r < rows;  r++)
		{
			int absRow = mCurrentFrameCount * rows + r;
			mScanPointsCount = absRow * cols;
			double* profile = mData.ptr<double>(absRow);

			// Se aplica el offset de perfiles para que unicamente afecte al ángulo.
			absRow += mAngleProfileOffset;

			if(absRow < 0)
				absRow = mTurnResolution + absRow;
			else if (absRow >= mTurnResolution)
				absRow -= mTurnResolution;

			qreal angle = qreal(absRow) / qreal(mTurnResolution) * 2.0 * M_PI;
			for(ulong c = 0; c < cols; c++, mScanPointsCount ++)
			{
				ushort* zVal = frame.cvImg_dc2.ptr<unsigned short>(r) + c;
				AtCVC3DPoint* currentPointIt = calibratedPoints  + (r * cols) +  c;
				double* it = profile + c * 4;
				if(mOutput == CILYNDRICAL)
				{
					it[0] = currentPointIt->X;
					it[1] = angle;
					it[2] = currentPointIt->Z;
					it[3] = AtDataType(*zVal);
				}
				else
				{
					it[0] = currentPointIt->X * cos(angle);
					it[1] = currentPointIt->X* sin(angle);
					it[2] = currentPointIt->Z;
					it[3] = AtDataType(*zVal);
				}
				mScanPointsCount++;
			}
		}
		//DSI_LOG_1(TR("%1 - Frame %1 calculated! (%2)").arg(mCurrentFrameCount+1).arg(calcTime.elapsed()));

		Cvb::ImagePtr dc0 = frame.img_dc0;
		if(dc0.get())
		{
			if(mData0.empty())
				mData0 = cv::Mat(mTurnResolution,mProfileResolution,CV_16UC1);
			int width = dc0->Width();
			int height = dc0->Height();
			Cvb::LinearAccessData data = dc0->Plane(0).LinearAccess();
			ulong absRow = mCurrentFrameCount * rows;
			memcpy((void*)mData0.ptr(absRow),(void*)data.BasePtr(), data.XInc() * width * height);
		}

		Cvb::ImagePtr dc1 = frame.img_dc1;
		if(dc1.get())
		{
			if(mData1.empty())
				mData1 = cv::Mat(mTurnResolution,mProfileResolution,CV_16UC1);
			int width = dc1->Width();
			int height = dc1->Height();
			Cvb::LinearAccessData data = dc1->Plane(0).LinearAccess();
			ulong absRow = mCurrentFrameCount * rows;
			memcpy((void*)mData1.ptr(absRow),(void*)data.BasePtr(), data.XInc() * width * height);
		}



		mCurrentFrameCount++;
		if(mScanPointsCount  >= mScanMaxPoints)
		{
			mReady = true;
			emit sgCalculated();

			this->mDataMutex.lock();
			if(mCropSize > 0)
			{
				// Se recorta la imagen
				int cropSize = std::min(mCropSize,mData.cols);
				int offsetSize = std::min(mData.cols - cropSize, mCropOffset);
				mData = mData(cv::Rect(offsetSize,0,cropSize,mData.rows)).clone();
				if(!mData0.empty())
					mData0 = mData0(cv::Rect(offsetSize,0,cropSize,mData.rows)).clone();
				if(!mData1.empty())
					mData1 = mData1(cv::Rect(offsetSize,0,cropSize,mData.rows)).clone();

			}
			this->mDataMutex.unlock();

			DSI_LOG_1(TR("Scan %1 ready (%2 ms)").arg(mName).arg(el.elapsed()));
			if(int c = mFrames.count())
			{
				DSI_LOG_WARNING(TR("Scan %1 contains %2 frame extra in buffer").arg(mName).arg(c));
				mFrames.clear();
			}
			running = false;
		}
	}

	if(!mReady)
		DSI_LOG_WARNING(TR("%1 - Scan %1 aborted!").arg(this->metaObject()->className()));

	DSI_LOG_1(TR("%1 - Scan %1 ready!").arg(this->metaObject()->className()));
	if(!mSavePath.isEmpty())
	{
		DSI_LOG_1(TR("%1 - Scan %1 saving...").arg(this->metaObject()->className()));
		this->saveScan(mSavePath);
	}

	return;
}


QMap<QString, QString> SpinAtScan::scanFileDataToSave()
{
	 QMap<QString,QString> data;
	 data.insert(TAG_TURN_RESOLUTION,QString::number(mTurnResolution));
	 data.insert(TAG_PROFILE_OFFSET,QString::number(mAngleProfileOffset));
	 return data;
}

bool SpinAtScan::scanFileDataToLoad(CProcesaConfiguracionXml* xml)
{
	bool ok = true;
	ok &= xml->GetParameter(TAG_TURN_RESOLUTION + QString("#") + TAG_SCAN, &mTurnResolution,0);
	ok &= xml->GetParameter(TAG_PROFILE_OFFSET + QString("#") + TAG_SCAN, &mAngleProfileOffset,0);
	return ok;
}

void SpinAtScan::loadSensorSettings()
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


bool SpinAtScan::loadScan(QString path)
{
#ifdef	OLD_RAW_FORMAT
	CProcesaConfiguracionXml xml;
	if(!path.endsWith(".scan"))
	{
		DSI_LOG_WARNING(TR("%1 - Scan file extension has to be \".scan \"").arg(this->metaObject()->className()));
		return false;
	}
	if(!xml.LoadFile(path))
	{
		bool ok = true;
		QString date, dc2, dc1, dc0;
		ok &= xml.GetParameter(TAG_TURN_RESOLUTION + QString("#") + TAG_SCAN, &this->mTurnResolution,0);
		ok &= xml.GetParameter(TAG_PROFILE_RESOLUTION + QString("#") + TAG_SCAN, &this->mProfileResolution,0);
		mScanMaxPoints = this->mTurnResolution * mProfileResolution;
		xml.GetParameter(TAG_DC2 + QString("#") + TAG_SCAN, &dc2);
		xml.GetParameter(TAG_DC1 + QString("#") + TAG_SCAN, &dc1);
		xml.GetParameter(TAG_DC0 + QString("#") + TAG_SCAN, &dc0);
		xml.GetParameter(TAG_DATE + QString("#") + TAG_SCAN, &date);
		this->mCreatedDate = QDateTime::fromString("yyyy-MM-dd_hh-mm-ss");
		if(!ok)
		{
			DSI_LOG_WARNING(TR("%1 - Some tag is wrong or missing").arg(this->metaObject()->className()));
			return false;
		}
		QFileInfo info(path);
		QStringList absPath = path.split("/");
		absPath.removeLast();
		QString datapath = absPath.join("/") + "/" + dc2;
		ok =  loadScanData(datapath);
		mReady = ok;
	}
	return false;
#else
	return AtScanBase::loadScan(path);
#endif
}


bool SpinAtScan::saveScan(QString path)
{
#ifdef	OLD_RAW_FORMAT
	if(!mReady)
	{
		DSI_LOG_1(TR("%1 - Scan %2 isn't ready yet. Waiting 5 seconds to save it.").arg(this->metaObject()->className(),mName));
		QElapsedTimer el;
		el.start();
		while(!mReady)
		{
			if(el.elapsed() > 5000)
			{
				DSI_LOG_WARNING(TR("%1 - Impossible save  data scan of the scan %2. Scan isn't ready.").arg(this->metaObject()->className(),mName));
				return false;
			}
			QThread::msleep(100);
		}
	}
	QString fileName = this->mName;
	QString scanFile = fileName + ".scan";
	fileName = fileName.replace("á","a").replace("é","e").replace("í","i") .replace("ó","o").replace("ú","u");
	fileName = fileName.replace("ñ","ny");
	QString rawFile = fileName + mCreatedDate.toString("_yyyy-MM-dd_hh-mm-ss");

	QFile file(path + "/" + scanFile);

	if(file.open(QFile::WriteOnly | QFile::Text))
	{
		QDomDocument doc;
		QDomProcessingInstruction xmlHeaderPI = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"" );
		doc.appendChild(xmlHeaderPI);
		QDomElement root = doc.createElement(TAG_SCAN);
		doc.appendChild(root);


		auto createChild = [](QDomElement& parent, QString  tagName, QString tagtext)
		{
			QDomDocument doc = parent.parentNode().toDocument();
			QDomElement element = doc.createElement(tagName);
			parent.appendChild(element);
			QDomText textName = doc.createTextNode(tagtext);
			element.appendChild(textName);
		};

		createChild(root,TAG_NAME,this->mName);
		createChild(root,TAG_TYPE,this->mType);
		createChild(root,TAG_TURN_RESOLUTION,QString::number(this->mTurnResolution));
		createChild(root,TAG_PROFILE_RESOLUTION,QString::number(this->mProfileResolution));
		createChild(root,TAG_DC2,rawFile);
		createChild(root,TAG_DATE,this->mCreatedDate.toString("yyyy-MM-dd_hh-mm-ss"));

		QTextStream stream(&file);
		stream << doc.toString();

		file.close();

		return  saveScanData(path + "/" + rawFile);
	}

	DSI_LOG_WARNING(TR("%1 - Impossible save  data  of the scan %2. Impossible open file %3.")
					.arg(this->metaObject()->className(),mName,path + "/" + scanFile));

	return false;

#else
	return AtScanBase::saveScan(path);
#endif
}

#ifdef	OLD_RAW_FORMAT
bool SpinAtScan::saveScanData(QString path)
{
	QElapsedTimer el;
	el.start();

	DSI_LOG_1(TR("Saving points of entity %1 in %2").arg(mName).arg(path));
	if(!path.isEmpty() && mReady)
	{
		int rows = this->mTurnResolution * this->mProfileResolution;
		cv::Mat m(rows,4,CV_32F);

		float* dstLine = m.ptr<float>(0);
		for(int r = 0; r < mData.rows; r++)
		{
			double* srcLine = mData.ptr<double>(r);
			int itRowPoints= r * mData.cols;
			for(int c = 0; c < mData.cols; c++)
			{
				int itCurrentPoint = itRowPoints + c;
				dstLine = m.ptr<float>(itCurrentPoint);
				double* srcPoint = srcLine + c * 4;
				dstLine[0] = float(srcPoint[0]);
				dstLine[1] = float(srcPoint[1]);
				dstLine[2] = float(srcPoint[2]);
				dstLine[3] = float(srcPoint[3]);
			}
		}
		bool ok = ReadWriteMatRaw::WriteMatRaw(path + ".raw",'w',m);

		if(ok)
			DSI_LOG_1(TR("%1 - Points of scan %2 saved in %3 (%4 ms)").arg(this->metaObject()->className(),mName,path,QString::number(el.elapsed())));
		else
			DSI_LOG_WARNING(TR("%1 - Save of points %2 saved failed").arg(this->metaObject()->className(),mName,path,QString::number(el.elapsed())));

		return true;
	}
	DSI_LOG_WARNING(TR("%1 - Impossible save  points of the scan %2").arg(this->metaObject()->className()).arg(mName));
	return false;
}

bool SpinAtScan::loadScanData(QString path)
{
	QElapsedTimer el;
	el.start();
	DSI_LOG_1(TR("Reading data from %1.").arg(path));
	mData = cv::Mat(this->mTurnResolution,this->mProfileResolution,CV_64FC4);
	cv::Mat m;
	if(ReadWriteMatRaw::ReadMatRaw(path,0,&m))
	{
		DSI_LOG_1(TR("Loading data from %1 to scan %2 (Read time: %3 ms)").arg(mName).arg(path).arg(el.elapsed()));
		float* srcPtr = m.ptr<float>(0);
		double* dstPtr = mData.ptr<double>(0);
		int dimensions = 4;
		for(int i = 0; i < m.rows && !mAbort; i++,srcPtr++)
		{
			double x = double(*srcPtr); srcPtr++;
			double y = double(*srcPtr); srcPtr++;
			double z = double(*srcPtr); srcPtr++;
			double w = double(*srcPtr);
			int dstRow = i / m.cols;
			int dstCol = i - (m.cols * dstRow);
			int it = dstRow * m.cols * dimensions + dstCol * dimensions;
			dstPtr[it]= x;
			dstPtr[it + 1]= y;
			dstPtr[it + 2] = z;
			dstPtr[it + 3] = w;
		}
		mReady = true;
		mScanPointsCount = m.rows;
		DSI_LOG_1(TR("Data in scan %1 loaded! (Load time: %2 ms) ").arg(mName).arg(el.elapsed()));
		return true;
	}
	DSI_LOG_WARNING(TR("Impossible load data  to scan  %1 data from %2").arg(mName).arg(path));
	return false;
}
#endif













