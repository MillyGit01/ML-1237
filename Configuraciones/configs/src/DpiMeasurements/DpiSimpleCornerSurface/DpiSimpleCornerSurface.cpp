#include "DpiSimpleCornerSurface.h"
// Qt
#include <QElapsedTimer>
#include <QVector3D>
#include <QFile>
// CommonLibs
#include <02-AuxFunctions/MedianFilter1D.h>
#include <02-AuxFunctions/HampelFilter.h>
#include <02-AuxFunctions/SavGolayFilter.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <061-GeomMaths/QCircle3D.h>
// Project
#include <DpiCommon/DpiCommon.h>
#include <DpiCommon/DpiPoreDetector.h>
#include <DpiCommon/Defines.h>

union _data
{
	struct { double rcyl; double acyl; double zcyl; double vcyl; };
	struct { double xcart; double ycart; double zcart; double vcart; };
};

void* NewMeasurement()
{
	DpiSimpleCornerSurface * m = new DpiSimpleCornerSurface();
	return dynamic_cast<void*>(m);
}

DpiSimpleCornerSurface::DpiSimpleCornerSurface(QString name)
	: Measurement(name,DISK_PORE_INSPECTION_SIMPLE_CORNER_SURFACE)
{

}

void DpiSimpleCornerSurface::calculate()
{
	QElapsedTimer el;
	el.start();

	DSI_LOG_1_IF(fDebug,TR("%1 - Starting measurement %2 calculates").arg(this->metaObject()->className()).arg(this->mName));

	loadOptions();

	// Aseguramos tener el escaneo correcto
	if(mRequiredScans.count() != mScans.count())
	{
		DSI_LOG_WARNING(TR("%1 - Not enought scans in %2.").arg(this->metaObject()->className()).arg(name()));
		return calculatesNoOk();
	}

	SensorScanPtr scan = this->mScans.first();

	if(scan->outputType() != DSIscanConcurrent::CILYNDRICAL)
	{
		DSI_LOG_WARNING(TR("%1 - Scan coordinates are not cilyndricals in scan").arg(this->metaObject()->className()).arg(scan->name()));
		return calculatesNoOk();
	}

	// Nos quedamos con la sección de la imagen que nos interesa en base a radio y z
	cv::Mat grossData;
	if(DpiCommon::GetSectionFromAtScanCylGross(scan->img(),grossData,mRmin - 2, mRmax + 2, true,50)==QPoint(-1,-1))
		return calculatesNoOk();

	// Se corrige imagen
	vector<cv::Mat> channels;
	cv::split(grossData,channels);
	if(this->fDebug)
	{
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("rbef.raw"),'w',channels[0]);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("abef.raw"),'w',channels[1]);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("zbef.raw"),'w',channels[2]);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("vbef.raw"),'w',channels[3]);
	}
	QVector<int> pixelContour;

	// Se corrige la imagen
	cv::Mat rectifiedImg = rectifyImg(grossData,true,&pixelContour);//true
	cv::split(rectifiedImg,channels);

	// Aplicamos un filtro  hampel agresivo y de ventana pequeña para eliminar posibles reflejos
	HampelFilter hampelfilter(20,10);			// TODO: Configurar por xml
	cv::Mat outHampel(rectifiedImg.rows,rectifiedImg.cols,CV_64F);
	for (int i = 0; i < channels[2].rows; i++)
		hampelfilter.Apply((const double*)channels[2].ptr(i),channels[2].cols,(double*)outHampel.ptr(i));

	// Se crea una imagen de tres vueltas para eliminar los efectos borde
	cv::Mat zs(outHampel.rows * 3,outHampel.cols,CV_64FC1);
	outHampel.copyTo(zs(cv::Rect(0,0,outHampel.cols,outHampel.rows)));
	outHampel.copyTo(zs(cv::Rect(0,outHampel.rows,outHampel.cols,outHampel.rows)));
	outHampel.copyTo(zs(cv::Rect(0,outHampel.rows * 2,outHampel.cols,outHampel.rows)));

	// Se traspone para aplicar el filtro golay angularmente
	cv::transpose(zs,zs);
	cv::Mat outGolay(zs.rows,zs.cols,CV_64FC1);

	SavGolayFilter<double> golay(101,1);		// TODO: Configurar por xml
	for (int i = 0; i < zs.rows; i++)
		golay.Apply((const double*)zs.ptr(i),zs.cols,(double*)outGolay.ptr(i));

	// Threshold y binarización
	cv::Mat diff = zs - outGolay;
	cv::Mat diffbin;
	diffbin = (abs(diff) > 0.1) & 0x01;		// TODO: Configurar por xml


	// Volvemos la imagen a su formato original
	cv::transpose(diffbin,diffbin);

	// Se recoge la imagen central recortando un poco más en base al máxipixel del control
	int  maxPixel  = int(*std::min_element(pixelContour.begin(),pixelContour.end())) + 12;
	int  cropOffset = 100;

	cv::Mat finish = diffbin(cv::Rect(cropOffset,channels[2].rows,channels[2].cols - maxPixel - cropOffset,channels[2].rows)).clone();

	if(this->fDebug)
	{
		this->saveData(pixelContour,"contourpixels");
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("outgolay.raw"),'w',outGolay);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("diff.raw"),'w',diff);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("diffbin.raw"),'w',diffbin);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("diffbinCropped.raw"),'w',finish);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("r.raw"),'w',channels[0]);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("a.raw"),'w',channels[1]);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("z.raw"),'w',channels[2]);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("v.raw"),'w',channels[3]);
	}

	cv::Mat rectifiedCrop(rectifiedImg,cv::Rect(cropOffset,0,channels[2].cols - maxPixel - cropOffset, channels[2].rows));

	cv::Mat cart = DpiCommon::cyl2cart(rectifiedCrop);
	vector<cv::Mat> channelsCart;
	cv::split(cart,channelsCart);

	DpiPoreDetector poreDetector(mName,channelsCart[0], channelsCart[1], channelsCart[2], channelsCart[3]);

	DpiPore::Criterion poreCriterion;		// TODO: Cargar por archivo de configuración

	poreCriterion.maxDiameter = 2;
	poreCriterion.maxDepth= 0.5;
	poreCriterion.nebulaThreshold= 0.2;
	poreCriterion.orangeThreshold= 0.5;
	poreCriterion.redThreshold= 1;

	DpiPoreDetector::Params params;

	params.detectionLimit_mm = 0.07;
	// Detection parameters
	params.invertedDepth = true;
	params.depth_ratio = 1;
	params.poreCriterion = poreCriterion;
	params.detection_minBlobSize = 5;
	params.detection_maxBlobSize = 40000;
	params.detection_planeRegionPixelOffset = 10;
	params.detection_planeAlgorithm = "DirectSVD";
	params.detection_planeIterations = 3;
	params.detection_planeDistanceTimes = 1.5;
	// Debug parameters
	params.debug = this->fDebug;
	params.debug_filePath = this->debugPath();

	poreDetector.setParams(params);

	poreDetector.setFilteredData(finish);
	poreDetector.detect(false);

	DSI_LOG_1(TR("%1 -  Measurement %2 calculates finished (%3 ms)").arg(this->metaObject()->className()).arg(this->mName).arg(el.elapsed()));
	DSI_LOG_1(TR("%1 -  Measurement %2 result : %3").arg(this->metaObject()->className()).arg(this->mName).arg((poreDetector.getRedResults().count()) ? "NO OK" : "OK"));

	mResult = MEAS_CORRECT;
	mResults.append(poreDetector.getRedResults());
	if(mResults.count())
		mResult = MEAS_HIGH;
	mResults.append(poreDetector.getOrangeResults());

	return calculatesOk();
}



cv::Mat DpiSimpleCornerSurface::rectifyImg(const cv::Mat& inImg, bool flipImg, QVector<int>* outContour)	//TODO: Mover a DpiCommon
{
	cv::Mat img;
	if(flipImg)
		cv::flip(inImg,img,1);
	else
		img = inImg;

	int profilesCount = img.rows;
	int profileWidth = img.cols;

	// Se busca el contorno
	QVector<int> contour = detectPixelsContour(img);

	if(outContour)
		*outContour = contour;

	QVector<int>  pixelContourOffsets;
	pixelContourOffsets.reserve(profilesCount);

	// Se calcula cuanto se ha de corregir cada perfil
	qreal medianValue = MedianFilter1D::Median(contour.constData(),profilesCount);
	for(int i = 0; i < profilesCount; i++)
		pixelContourOffsets.insert(i,int(contour[i] - int(medianValue)));

	int  maxPixel  = int(*std::max_element(contour.begin(),contour.end()));
	int  minPixel  = int(*std::min_element(contour.begin(),contour.end()));
	int  variationPixel = maxPixel - minPixel;
	int  minOffset =  *std::min_element(pixelContourOffsets.begin(),pixelContourOffsets.end());

	// Se referencian los offsets al mínimo para que sean todos positivos
	for(int i = 0; i < profilesCount; i++)
		pixelContourOffsets[i] = pixelContourOffsets[i] - minOffset;

	// Se crea una imagen nueva con mas ancho
	int profileWidthExtend = profileWidth +  variationPixel;

	cv::Mat imgExtend = cv::Mat::zeros(profilesCount,profileWidthExtend,img.type());

	vector<cv::Mat> channels;
	cv::split(img,channels);
	ReadWriteMatRaw::WriteMatRaw(this->debugPath() + "/imagen_antes.raw",'w',channels[3]);
	// Se copia cada fila en la nueva imagen teniendo en cuenta los offsets


	for(int p = 0; p < profilesCount; p++)
	{
		const _data* inptr = img.ptr<_data>(p);
		_data* outptr = imgExtend.ptr<_data>(p);
		int offset = variationPixel - pixelContourOffsets[p];
		memcpy(&outptr[offset],inptr,sizeof (_data) * profileWidth);
	}

	cv::split(imgExtend,channels);
	ReadWriteMatRaw::WriteMatRaw(this->debugPath() + "/imagen_despues.raw",'w',channels[3]);
	// Se recorta la imagen al tamaño original
	if(flipImg)
		cv::flip(imgExtend,imgExtend,1);

	cv::Mat out = cv::Mat(imgExtend,cv::Rect(0,0,profileWidth,profilesCount));

	return out;
}

QVector<int> DpiSimpleCornerSurface::detectPixelsContour(const cv::Mat& img)  // TODO: Mover a DpiCommon
{
	int profilesCount = img.rows;
	int profileWidth = img.cols;

	QVector<double>  pixelContourAprox;
	pixelContourAprox.reserve(profilesCount);

	// Se buscan los primero puntos de cada perfil que son validos

	for(int p = 0; p < profilesCount; p++)
	{
		const _data* ptr = img.ptr<_data>(p);
		for(int pix = 0; pix < profileWidth; pix++)
		{
			_data pixelCont= ptr[pix];
			if(pixelCont.vcyl > 100)
			{
				pixelContourAprox.insert(p,double(pix));
				break;
			}
		}
	}
	// Se añade el contorno antes y después para que el filtro golay no haga cosas extrañas
	QVector<double> pixelContourExtend;
	pixelContourExtend.append(pixelContourAprox);
	pixelContourExtend.append(pixelContourAprox);
	pixelContourExtend.append(pixelContourAprox);
	QVector<double> pixelContourExtendGolay = pixelContourExtend;

	SavGolayFilter<double> golay(501,1);
	golay.Apply(pixelContourExtend.constData(), pixelContourExtend.count(),pixelContourExtendGolay.data());

	// Se vuelve al tamaño del contorno inicial
	QVector<double>  pixelContour =  pixelContourExtend.mid(profilesCount,profilesCount);
	QVector<int> pixelContourInt;
	int pixelsCount = pixelContour.count();
	for (int p = 0; p < pixelsCount; p++)
		pixelContourInt.insert(p,int(pixelContour.at(p)));

	return pixelContourInt;
}

void DpiSimpleCornerSurface::loadOptions()
{
	auto loadDoubleOption = [=](QString option, QString defValue) -> double
	{
		bool ok;
		double value;
		value = this->option(option, defValue).toDouble(&ok);
		if(!ok)
		{
			DSI_LOG_WARNING(TR("%1 - Failed load double option %2. Set to default value: %3")
							.arg(this->metaObject()->className()).arg(option).arg(defValue));
			value = defValue.toDouble();
		}
		return value;
	};

	mRmin = loadDoubleOption(OPTION_RMIN,"0");
	mRmax = loadDoubleOption(OPTION_RMAX,"1000");
	mZmin = loadDoubleOption(OPTION_ZMIN,"-1000");
	mZmax = loadDoubleOption(OPTION_ZMAX,"1000");
}

void DpiSimpleCornerSurface::saveData(const QVector<QVector3D> &points, QString filename)
{
	  QFile file(this->debugPath() + "/" + filename +".txt");
	  if(file.open(QIODevice::WriteOnly))
	  {
		  QTextStream out(&file);
		  QString line("%1 %2 %3\n");
		  for(const QVector3D& p : points)
			  out << line.arg(p.x()).arg(p.y()).arg(p.z());
		  file.close();
	  }
}

void DpiSimpleCornerSurface::saveData(const QVector<int> &data, QString filename)
{
	QFile file(this->debugPath() + "/" + filename +".txt");
	if(file.open(QIODevice::WriteOnly))
	{
		QTextStream out(&file);
		QString line("%1\n");
		for(const int& d : data)
			out << line.arg(d);
		file.close();
	}
}

