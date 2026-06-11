#include "DpiSlotsDetector.h"
#include "DpiCommon.h"
#include "Blobs.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <061-GeomMaths/QCircle3D.h>
#include <DpiFindCorner.h>


DpiSlotsDetector::DpiSlotsDetector(QString measurementName, cv::Mat img)
	: mMeasurementName(measurementName), mData(img)
{

}

bool DpiSlotsDetector::loadParamsFromXml(QString xmlPath)
{
	bool ok;
	mParams = DpiSlotsDetector::LoadParamsFromXml(xmlPath,&ok);
	return ok;
}

DpiSlotsDetector::Params DpiSlotsDetector::LoadParamsFromXml(QString xmlPath, bool* ok)
{
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(TR("DpiSlotsDetector - Impossible load xml from ") <<xmlPath);
		if(ok)
			*ok = false;
		return Params();
	}
	Params params;
	config.GetParameter("MaxRadius#DpiSlotsDetector",&params.maxRadius,params.maxRadius);
	config.GetParameter("MinRadius#DpiSlotsDetector",&params.minRadius,params.minRadius);
	config.GetParameter("MaxZ#DpiSlotsDetector",&params.maxZ,params.maxZ);
	config.GetParameter("MinZ#DpiSlotsDetector",&params.minZ,params.minZ);
	config.GetParameter("RadiusThreshold#DpiSlotsDetector",&params.radiusThreshold,params.radiusThreshold);
	config.GetParameter("Threshold#Filters#DpiSlotsDetector",&params.threshold,params.threshold);
	config.GetParameter("DoThresholding#Filters#DpiSlotsDetector",&params.doThresholing,params.doThresholing);
	config.GetParameter("MaxThresholdValue#Filters#DpiSlotsDetector",&params.maxThresholdValue,params.maxThresholdValue);
	config.GetParameter("MinCannyThreshold#Filters#DpiSlotsDetector",&params.minCannyThreshold,params.minCannyThreshold);
	config.GetParameter("MaxCannyThreshold#Filters#DpiSlotsDetector",&params.maxCannyThreshold,params.maxCannyThreshold);
	config.GetParameter("GaussianKernel#Filters#DpiSlotsDetector",&params.gaussianKernel,params.gaussianKernel);
	config.GetParameter("GaussianSigmaX#Filters#DpiSlotsDetector",&params.gaussianSigmaX,params.gaussianSigmaX);
	config.GetParameter("GaussianSigmaY#Filters#DpiSlotsDetector",&params.gaussianSigmaY,params.gaussianSigmaY);
	config.GetParameter("ClosingKernel#Filters#DpiSlotsDetector",&params.closingKernel,params.closingKernel);
	config.GetParameter("ClosingIterations#Filters#DpiSlotsDetector",&params.closingIterations,params.closingIterations);
	config.GetParameter("HoughLinesRho#Filters#DpiSlotsDetector",&params.houghLinesRho,params.houghLinesRho);
	config.GetParameter("HoughLinesTheta#Filters#DpiSlotsDetector",&params.houghLinesTheta,params.houghLinesTheta);
	config.GetParameter("HoughLinesThreshold#Filters#DpiSlotsDetector",&params.houghLinesThreshold,params.houghLinesThreshold);
	config.GetParameter("HoughLinesMinLine#Filters#DpiSlotsDetector",&params.houghLinesMinLine,params.houghLinesMinLine);
	config.GetParameter("HoughLinesMaxGap#Filters#DpiSlotsDetector",&params.houghLinesMaxGap,params.houghLinesMaxGap);
	config.GetParameter("FinishHoriDilation#Filters#DpiSlotsDetector",&params.finishHoriDilate,params.finishHoriDilate);
	config.GetParameter("MiddlePosition#Detection#DpiSlotsDetector",&params.middlePosition,params.middlePosition);
	config.GetParameter("WindowSeparation#Detection#DpiSlotsDetector",&params.windowSeparation,params.windowSeparation);
	config.GetParameter("WindowSize#Detection#DpiSlotsDetector",&params.windowSize,params.windowSize);
	config.GetParameter("MinBlobSize#Detection#DpiSlotsDetector",&params.minBlobSize,params.minBlobSize);
	config.GetParameter("MinSlotSize#Detection#DpiSlotsDetector",&params.minSlotSize,params.minSlotSize);
	config.GetParameter("Overlap#Detection#DpiSlotsDetector",&params.overlap,params.overlap);
	config.GetParameter("CandidatesMaxGap#Detection#DpiSlotsDetector",&params.candidatesMaxGap,params.candidatesMaxGap);
	config.GetParameter("MaxBlobsDesviation#Detection#DpiSlotsDetector",&params.maxLinesDesviation,params.maxLinesDesviation);
	config.GetParameter("SlotVerticalOffset#Detection#DpiSlotsDetector",&params.slotVerticalOffset,params.slotVerticalOffset);
	config.GetParameter("SlotHorizontalOffset#Detection#DpiSlotsDetector",&params.slotHorizontalOffset,params.slotHorizontalOffset);

	config.GetParameter("MinSlotsNumber#DpiSlotsDetector",&params.minNumSlots,params.minNumSlots);
	config.GetParameter("MaxSlotsNumber#DpiSlotsDetector",&params.maxNumSlots,params.maxNumSlots);
	QString okstr;
	config.GetParameter("DepthDebug#DpiSlotsDetector",&okstr);
	params.depthDebug = okstr.compare("true",Qt::CaseInsensitive) == 0;

	config.GetParameter("MiniSlot#DpiSlotsDetector",&params.miniSlot,params.miniSlot);
	QString enable;
	config.GetAttribute("MiniSlot#DpiSlotsDetector", "second_search", &enable);

	if(enable.compare("true", Qt::CaseInsensitive) == 0)
	{    params.second_search = true;}
	else
	{    params.second_search = false;}

	*ok = true;
	return params;
}

QList<cv::Rect> DpiSlotsDetector::detect(bool &ok)
{
	QList<cv::Rect> out;
	ok = true;
	if(mParams.second_search)
	{
		out = detect();
		if(out.count() < 1)
		{
			DSI_LOG_1(QString("%1 - No slots found in %2. Retrying.").arg(this->metaObject()->className()).arg(mMeasurementName));
			mParams.miniSlot = (mParams.miniSlot == 0) ? 1 : 0;
			out = detect();
			return out;
		}
		else
			return out;
	}
	else
	{
		out = detect();
		return out;
	}
}

QList<cv::Rect> DpiSlotsDetector::detect()
{
	DSI_LOG_1(QString("%1 - Starting slot detection on %2.").arg(this->metaObject()->className()).arg(mMeasurementName));

	QPoint cropOut = QPoint(0,mData.cols);


	QVector<double> ox;
	QVector<double> oy;

	if(!ftestMode)
	{
		if(mParams.miniSlot)
		{
			DSI_LOG_1(QString("%1 - Mini slot activated in %2.").arg(this->metaObject()->className()).arg(mMeasurementName));
			if(!filterImgMicroSlot(&cropOut))
				return QList<cv::Rect>();
		}
		else
		{
			DSI_LOG_1(QString("%1 - Mini slot deactivated in %2.").arg(this->metaObject()->className()).arg(mMeasurementName));
			if(!filterImg(&cropOut))
				return QList<cv::Rect>();
		}
	}

	cv::Mat expandImg(mImgs.finalFilteredImg.rows,mImgs.finalFilteredImg.cols + mParams.overlap * 2,mImgs.finalFilteredImg.type());
	cv::Mat pre, post;
	pre  =  mImgs.finalFilteredImg(cv::Rect(mImgs.finalFilteredImg.cols - mParams.overlap,0,mParams.overlap,mImgs.finalFilteredImg.rows));
	post =  mImgs.finalFilteredImg(cv::Rect(0,0,mParams.overlap,mImgs.finalFilteredImg.rows));
	pre.copyTo(expandImg(cv::Rect(0,0,mParams.overlap,mImgs.finalFilteredImg.rows)));
	mImgs.finalFilteredImg.copyTo(expandImg(cv::Rect(mParams.overlap,0,mImgs.finalFilteredImg.cols,mImgs.finalFilteredImg.rows)));
	post.copyTo(expandImg(cv::Rect(mImgs.finalFilteredImg.cols + mParams.overlap,0,mParams.overlap,mImgs.finalFilteredImg.rows)));
	mImgs.finalFilteredImg = expandImg;

	cv::Point windowA_middlePoint1(0,mParams.middlePosition - mParams.windowSeparation);
	cv::Point windowA_middlePoint2(mImgs.finalFilteredImg.cols,mParams.middlePosition - mParams.windowSeparation);
	cv::Point windowB_middlePoint1(0,mParams.middlePosition + mParams.windowSeparation);
	cv::Point windowB_middlePoint2(mImgs.finalFilteredImg.cols,mParams.middlePosition + mParams.windowSeparation);

	int windowA_maxHeight = std::min(windowA_middlePoint1.y + mParams.windowSize + 1,mImgs.finalFilteredImg.cols);
	int windowB_minHeight = std::max(windowB_middlePoint1.y - mParams.windowSize - 1, 0);

	// Se realiza la busqueda de los blobs candidatos
	Blobs blobdetector((mImgs.finalFilteredImg > 130) & 0x01,10,1000000);

	int blobCount = blobdetector.GetNBlobs();

	QList<BlobStats> aBlobs, bBlobs;

	for (int bIt = 0; bIt < blobCount; bIt++)
	{
		std::vector<cv::Point> points = blobdetector.GetBlobPoints(bIt);

		auto blobDescription = blobdetector.GetBlobStats<double>(bIt,mImgs.finalFilteredImg);
		blobdetector.GetBlobImage();

		int width = blobDescription.maxx - blobDescription.minx;   Q_UNUSED(width);
		int height = blobDescription.maxy - blobDescription.miny;  Q_UNUSED(height);

		if(blobDescription.maxy <= windowA_maxHeight  + 20)
			aBlobs.append(blobDescription);

		else if(blobDescription.miny >= windowB_minHeight - 20)
			bBlobs.append(blobDescription);
	}

	QList<BlobStats> aBlobsOrdered = sortBlobs(aBlobs);
	QList<BlobStats> bBlobsOrdered = sortBlobs(bBlobs);
	QList<cv::Rect> aBlobsJoined = joinBlobs(aBlobsOrdered,mParams.candidatesMaxGap);
	QList<cv::Rect> bBlobsJoined = joinBlobs(bBlobsOrdered,mParams.candidatesMaxGap);
	QList<cv::Rect> slotsFound = pairWindows(aBlobsJoined,bBlobsJoined,mParams.maxLinesDesviation,mParams.minBlobSize,mParams.minSlotSize);
	QList<cv::Rect> slotsSelected = selectRects(slotsFound);


//	if(slotsSelected.count()<mParams.minNumSlots || slotsSelected.count()>mParams.maxNumSlots)
//		mNumSlotsCorrect = false;
//	else
//		mNumSlotsCorrect =true;

	int cuenta = slotsSelected.count();

	bool ini = false;
	bool end = false;
	for(cv::Rect slotaux : slotsSelected)
	{
		if(slotaux.x == 0)
			ini = true;
		else if(slotaux.x >= (10000-slotaux.width))
			end = true;
	}

	if(ini&end)
		cuenta = cuenta-1;

	if(cuenta<mParams.minNumSlots || cuenta>mParams.maxNumSlots)
		mNumSlotsCorrect = false;
	else
		mNumSlotsCorrect =true;


	QList<cv::Rect> expandFoundSlots = expandRects(slotsSelected,mParams.slotHorizontalOffset, mParams.slotVerticalOffset,mImgs.finalFilteredImg.cols - mParams.overlap * 2,mImgs.finalFilteredImg.rows);
//TO DO: max-min numero slots.
	mImgs.debugImg = !ftestMode ? mImgs.beginImg.clone() : mImgs.finalFilteredImg.clone()  ;
	cv::cvtColor(mImgs.debugImg,mImgs.debugImg,CV_GRAY2BGR);

	if(mParams.debug)
	{
		// Linea media
		cv::line(mImgs.debugImg,cv::Point(0, mParams.middlePosition), cv::Point(mImgs.debugImg.cols, mParams.middlePosition), cv::Scalar(204,204,0), 2, CV_AA);

		// Ventana A
		cv::line(mImgs.debugImg,windowA_middlePoint1,windowA_middlePoint2, cv::Scalar(255,0,0), 2, CV_AA);
		cv::line(mImgs.debugImg,windowA_middlePoint1 - cv::Point(0,mParams.windowSize),windowA_middlePoint2 - cv::Point(0,mParams.windowSize), cv::Scalar(255,0,0), 1, CV_AA);
		cv::line(mImgs.debugImg,windowA_middlePoint1 + cv::Point(0,mParams.windowSize),windowA_middlePoint2 + cv::Point(0,mParams.windowSize), cv::Scalar(255,0,0), 1, CV_AA);

		// Ventana B
		cv::line(mImgs.debugImg,windowB_middlePoint1,windowB_middlePoint2, cv::Scalar(255,0,0), 2, CV_AA);
		cv::line(mImgs.debugImg,windowB_middlePoint1 - cv::Point(0,mParams.windowSize),windowB_middlePoint2 - cv::Point(0,mParams.windowSize), cv::Scalar(255,0,0), 1, CV_AA);
		cv::line(mImgs.debugImg,windowB_middlePoint1 + cv::Point(0,mParams.windowSize),windowB_middlePoint2 + cv::Point(0,mParams.windowSize), cv::Scalar(255,0,0), 1, CV_AA);

		//Candidatos
		for(cv::Rect r : aBlobsJoined)
			cv::rectangle(mImgs.debugImg, cv::Point(r.x - mParams.overlap,r.y), cv::Point(r.x- mParams.overlap + r.width,r.y + r.height),cv::Scalar(0,255,255),3);
		for(cv::Rect r : bBlobsJoined)
			cv::rectangle(mImgs.debugImg, cv::Point(r.x- mParams.overlap,r.y), cv::Point(r.x - mParams.overlap+ r.width,r.y + r.height),cv::Scalar(0,255,255),3);

		//Rebajes encontrados
		if(ftestMode)
		{
			cv::line(mImgs.debugImg,cv::Point(mParams.overlap,0),cv::Point(mParams.overlap,mImgs.debugImg.rows), cv::Scalar(0,0,255), 6, CV_AA);
			cv::line(mImgs.debugImg,cv::Point(mImgs.debugImg.cols - mParams.overlap,0),cv::Point(mImgs.debugImg.cols - mParams.overlap,mImgs.debugImg.rows), cv::Scalar(0,0,255), 6, CV_AA);
			for(cv::Rect r : slotsSelected)
				cv::rectangle(mImgs.debugImg, cv::Point(r.x + mParams.overlap,r.y), cv::Point(r.x + r.width + mParams.overlap,r.y + r.height),cv::Scalar(0,255,0),5);
			for(cv::Rect r : expandFoundSlots)
				cv::rectangle(mImgs.debugImg, cv::Point(r.x + mParams.overlap,r.y), cv::Point(r.x + r.width + mParams.overlap,r.y + r.height),cv::Scalar(0,255,0),5);
		}
		else
		{
			for(cv::Rect r : slotsSelected)
				cv::rectangle(mImgs.debugImg, cv::Point(r.x,r.y), cv::Point(r.x + r.width,r.y + r.height),cv::Scalar(0,255,0),5);
			for(cv::Rect r : expandFoundSlots)
				cv::rectangle(mImgs.debugImg, cv::Point(r.x,r.y), cv::Point(r.x + r.width,r.y + r.height),cv::Scalar(0,255,0),5);
		}

		mImgs.debugImgPath = mParams.debug_filePath + QString("/7_SlotsDetector_Result.jpeg");
		cv::imwrite(mImgs.debugImgPath .toStdString(),mImgs.debugImg);
	}

	QList<cv::Rect> slotsFoundFixed;
	for(cv::Rect r : expandFoundSlots)
	{
		// CAMBIO 27/07/2021
//		cv::Rect rfix(r.y + cropOut.x(),r.x,r.height,r.width);
//		DSI_LOG_1(QString("%1 - Found slot in %2 size: [%3,%4] pixels. Position: [%5,%6].").arg(this->metaObject()->className())
//				  .arg(mMeasurementName).arg(rfix.width).arg(rfix.height).arg(rfix.x).arg(rfix.y));
//		//cv::Rect rfix(r.y,r.x + cropPoint.x(), r.height,r.width);
//		slotsFoundFixed.append(rfix);

		DSI_LOG_1(QString("%1 - Found slot in %2 size: [%3,%4] pixels. Position: [%5,%6].").arg(this->metaObject()->className())
				  .arg(mMeasurementName).arg(r.width).arg(r.height).arg(r.x).arg(r.y));
		cv::Rect rfix(r.y + cropOut.x(),r.x,r.height,r.width);
		DSI_LOG_1(QString("%1 - Cropped slot in %2 size: [%3,%4] pixels. Position: [%5,%6].").arg(this->metaObject()->className())
				  .arg(mMeasurementName).arg(rfix.width).arg(rfix.height).arg(rfix.x).arg(rfix.y));
		slotsFoundFixed.append(rfix);
	}

	if(!slotsSelected.count())
		DSI_LOG_1(QString("%1 -No slots found.").arg(this->metaObject()->className()));


	return slotsFoundFixed;

}

bool DpiSlotsDetector::filterImg(QPoint* cropPointOut)
{

	cv::Mat data;
	// Se recorta la imagen en base al diámetro
	QPoint cropPoint = DpiCommon::GetSectionFromAtScanCylGross(mData, data, mParams.minRadius, mParams.maxRadius, true);

	if(cropPointOut)
		*cropPointOut = cropPoint;

	if(cropPoint == QPoint(-1,-1))
	{
		DSI_LOG_WARNING(TR("%1 - Not enought data to slot detection.").arg(this->metaObject()->className()));
		return false;
	}
	// Se parte de la proyección de radios

	std::vector<cv::Mat> channels;
	cv::split(data,channels);


	mImgs.beginImg = channels[0].clone();

	// Se buscan los valores límite de los datos válidos

	cv::Point minPoint;
	cv::Point  maxPoint;
	cv::Mat mask = (channels[3] > 100) & 0x01;
	cv::Mat negateMask = (channels[3] < 100) & 0x01;
	cv::Mat rMaskmin = (channels[0]< mParams.minRadius);
	cv::Mat rMaskmax = (channels[0]>mParams.maxRadius);

	// Los datos no validos se igualan el minimo para que no afecten a la escala de grises
	//in.setTo(minRval,negateMask);
	mImgs.beginImg.setTo(mParams.minRadius - 20,rMaskmin);
	mImgs.beginImg.setTo(mParams.maxRadius - 20,rMaskmax);
	mImgs.beginImg.setTo(mParams.minRadius - 20,negateMask);


	// Se normalizan los datos para pasarlos a escala de grises 8bits
	cv::normalize(mImgs.beginImg, mImgs.beginImg, 255, 0,cv::NORM_MINMAX);
	mImgs.beginImg.convertTo(mImgs.beginImg, CV_8U);

	cv::transpose(mImgs.beginImg,mImgs.beginImg);

	// Se intensifica el borde del disco a traves de un threshold
	if (mParams.doThresholing)
	{
		cv::threshold(mImgs.beginImg,mImgs.thresholdImg,mParams.threshold,mParams.maxThresholdValue,cv::THRESH_TOZERO);
	}
	else
		mImgs.thresholdImg = mImgs.beginImg;

	// Se difuminan los bordes para reducir los bordes de la salida del filtro canny
	cv::GaussianBlur(mImgs.thresholdImg,mImgs.gaussianImg,cv::Size(mParams.gaussianKernel,mParams.gaussianKernel),mParams.gaussianSigmaX,mParams.gaussianSigmaY);
	// Se aplica el filtro canny
	cv::Canny(mImgs.gaussianImg,mImgs.cannyImg,mParams.minCannyThreshold,mParams.maxCannyThreshold);

	// Se realiza un closing
	cv::Mat kernel = cv::Mat::ones(mParams.closingKernel,mParams.closingKernel,CV_8UC1);
	cv::morphologyEx(mImgs.cannyImg,mImgs.closingImg, cv::MORPH_CLOSE, kernel,cv::Point(1,-1),mParams.closingIterations);


	// Se buscan las lineas
	std::vector<cv::Vec4i> alllines;
	QList<cv::Vec4i> aLines, bLines;
	cv::HoughLinesP(mImgs.closingImg, alllines, mParams.houghLinesRho, mParams.houghLinesTheta, mParams.houghLinesThreshold, mParams.houghLinesMinLine, mParams.houghLinesMaxGap);

	cv::Point windowA_middlePoint1(0,mParams.middlePosition - mParams.windowSeparation);
	cv::Point windowA_middlePoint2(mImgs.beginImg.cols,mParams.middlePosition - mParams.windowSeparation);
	cv::Point windowB_middlePoint1(0,mParams.middlePosition + mParams.windowSeparation);
	cv::Point windowB_middlePoint2(mImgs.beginImg.cols,mParams.middlePosition + mParams.windowSeparation);

	int windowA_maxHeight = std::min(windowA_middlePoint1.y + mParams.windowSize + 1,mImgs.beginImg.cols);
	int windowA_minHeight = std::max(windowA_middlePoint1.y - mParams.windowSize - 1, 0);
	int windowB_maxHeight = std::min(windowB_middlePoint1.y + mParams.windowSize + 1, mImgs.beginImg.cols);
	int windowB_minHeight = std::max(windowB_middlePoint1.y - mParams.windowSize - 1, 0);

	// Se creea una nueva imagen vacia para pintar unicamente los posibles rebajes
	mImgs.finalFilteredImg = cv::Mat::zeros(mImgs.beginImg.rows,mImgs.beginImg.cols,CV_8UC1);

	for( size_t i = 0; i < alllines.size(); i++ )
	{
		cv::Vec4i l = alllines[i];
		bool isP1windowA = l[1] > windowA_minHeight && l[1] < windowA_maxHeight;
		bool isP1windowB = l[1] > windowB_minHeight && l[1] < windowB_maxHeight;
		bool isP2windowA = l[3] > windowA_minHeight && l[3] < windowA_maxHeight;
		bool isP2windowB = l[3] > windowB_minHeight && l[3] < windowB_maxHeight;

		if(!((isP1windowA && isP2windowA) || (isP1windowB && isP2windowB)))
			continue;

		cv::line(mImgs.finalFilteredImg,cv::Point(l[0], l[1]), cv::Point(l[2], l[3]), 255, 3, CV_AA);
	}
	// Unimos los posibles espacios de las lineas a través de un dilate horizontal
	cv::Mat  lineskernel = cv::Mat::ones(cv::Size(mParams.finishHoriDilate,1),CV_8UC1);
	cv::dilate(mImgs.finalFilteredImg,mImgs.finalFilteredImg, lineskernel, cv::Point(-1,-1),5);

	if(mParams.debug && mParams.depthDebug)
	{
		cv::imwrite((mImgs.beginImgPath = QString(this->debugPath() + "/1_SlotsDetector_In.jpeg")).toStdString(),mImgs.beginImg);
		cv::imwrite((mImgs.thresholdImgPath = QString(this->debugPath() + "/2_SlotsDetector_Threshold.jpeg")).toStdString(),mImgs.thresholdImg);
		cv::imwrite((mImgs.gaussianImgPath = QString(this->debugPath() + "/3_SlotsDetector_Gaussian.jpeg")).toStdString(),mImgs.gaussianImg);
		cv::imwrite((mImgs.cannyImgPath = QString(this->debugPath() + "/4_SlotsDetector_Canny.jpeg")).toStdString(),mImgs.cannyImg);
		cv::imwrite((mImgs.closingImgPath = QString(this->debugPath() + "/5_lotsDetector_Closing.jpeg")).toStdString(),mImgs.closingImg);
		cv::imwrite((mImgs.finalFilteredImgPath = QString(this->debugPath() + "/6_SlotsDetector_Candidates.jpeg")).toStdString(),mImgs.finalFilteredImg);
	}

	return true;
}

bool DpiSlotsDetector::filterImgMicroSlot(QPoint* cropPointOut)
{

	cv::Mat data;
	cv::Mat dataSection;
	// Se recorta la imagen en base al diámetro
	QPoint cropPoint =  DpiCommon::GetSectionFromAtScanCylGross(mData, data, mParams.minRadius, mParams.maxRadius, true);

	if(cropPointOut)
		*cropPointOut = cropPoint;

	if(cropPoint == QPoint(-1,-1))
	{
		DSI_LOG_WARNING(TR("%1 - Not enought data to slot detection.").arg(this->metaObject()->className()));
		return false;
	}

	// Se pilla la sección que se usará para el cálculo del diámetro.
	if(DpiCommon::GetSectionFromAtScanCylPrecise(data,dataSection,mParams.minRadius,mParams.maxRadius,mParams.minZ,mParams.maxZ,true) == QPoint(-1,-1))
	{
		DSI_LOG_WARNING(TR("%1 - Not enought data to slot detection.").arg(this->metaObject()->className()));
		return false;
	}

	// Se pasa a cartesianas
	data = DpiCommon::cyl2cart(data);
	dataSection = DpiCommon::cyl2cart(dataSection);

	// Cogemos los puntos válidos
	QList<QVector3D> points;
	for(int r= 0; r < dataSection.rows; r++)
	{
		double* line = dataSection.ptr<double>(r);
		for(int c = 0; c < dataSection.cols; c++)
		{
			double* it = line + (c*4);
			if(it[3] < 1)
				continue;
			points.append(QVector3D(it[0],it[1],it[2]));
		}
	}

	// Comprobación mínima
	if(points.count() < 10000)
	{
		// TODO log
		return false;
	}

	QCircle3D circle("Taubin");
	QVector3D center;
	QVector3D normal;
	qreal radius;

	// Fit del círculo
	circle.FromPoints(points,center,normal,radius);

	// Corregimos el descentre
	for(int r= 0; r < data.rows; r++)
	{
		double* line = data.ptr<double>(r);
		for(int c = 0; c < data.cols; c++)
		{
			double* it = line + (c*4);
			it[0] = it[0] - center.x();
			it[1] = it[1] - center.y();
		}
	}

	// Volvemos a cilindricas
	data = DpiCommon::cart2cyl(data);

	// Se redefinen los radios de corte
	mParams.minRadius = radius - mParams.radiusThreshold;
	mParams.maxRadius = radius + mParams.radiusThreshold;


	// Se parte de la proyección de radios

	std::vector<cv::Mat> channels;
	cv::split(data,channels);


	mImgs.beginImg = channels[0].clone();

	// Se buscan los valores límite de los datos válidos

	cv::Point minPoint;
	cv::Point  maxPoint;
	cv::Mat mask = (channels[3] > 100) & 0x01;
	cv::Mat negateMask = (channels[3] < 100) & 0x01;
	cv::Mat rMaskmin = (channels[0]< mParams.minRadius);
	cv::Mat rMaskmax = (channels[0]>mParams.maxRadius);

	// Los datos no validos se igualan el minimo para que no afecten a la escala de grises
	//in.setTo(minRval,negateMask);
	mImgs.beginImg.setTo(mParams.minRadius - 20,rMaskmin);
	mImgs.beginImg.setTo(mParams.maxRadius - 20,rMaskmax);
	mImgs.beginImg.setTo(mParams.minRadius - 20,negateMask);


	// Se normalizan los datos para pasarlos a escala de grises 8bits
	cv::normalize(mImgs.beginImg, mImgs.beginImg, 255, 0,cv::NORM_MINMAX);
	mImgs.beginImg.convertTo(mImgs.beginImg, CV_8U);

	cv::transpose(mImgs.beginImg,mImgs.beginImg);

	// Se intensifica el borde del disco a traves de un threshold
	if (mParams.doThresholing)
	{
		cv::threshold(mImgs.beginImg,mImgs.thresholdImg,mParams.threshold,mParams.maxThresholdValue,cv::THRESH_TOZERO);
	}
	else
		mImgs.thresholdImg = mImgs.beginImg;

	// Se difuminan los bordes para reducir los bordes de la salida del filtro canny
	cv::GaussianBlur(mImgs.thresholdImg,mImgs.gaussianImg,cv::Size(mParams.gaussianKernel,mParams.gaussianKernel),mParams.gaussianSigmaX,mParams.gaussianSigmaY);
	// Se aplica el filtro canny
	cv::Canny(mImgs.gaussianImg,mImgs.cannyImg,mParams.minCannyThreshold,mParams.maxCannyThreshold);

	// Se realiza un closing
	cv::Mat kernel = cv::Mat::ones(mParams.closingKernel,mParams.closingKernel,CV_8UC1);
	cv::morphologyEx(mImgs.cannyImg,mImgs.closingImg, cv::MORPH_CLOSE, kernel,cv::Point(1,-1),mParams.closingIterations);


	// Se buscan las lineas
	std::vector<cv::Vec4i> alllines;
	QList<cv::Vec4i> aLines, bLines;
	cv::HoughLinesP(mImgs.closingImg, alllines, mParams.houghLinesRho, mParams.houghLinesTheta, mParams.houghLinesThreshold, mParams.houghLinesMinLine, mParams.houghLinesMaxGap);

	cv::Point windowA_middlePoint1(0,mParams.middlePosition - mParams.windowSeparation);
	cv::Point windowA_middlePoint2(mImgs.beginImg.cols,mParams.middlePosition - mParams.windowSeparation);
	cv::Point windowB_middlePoint1(0,mParams.middlePosition + mParams.windowSeparation);
	cv::Point windowB_middlePoint2(mImgs.beginImg.cols,mParams.middlePosition + mParams.windowSeparation);

	int windowA_maxHeight = std::min(windowA_middlePoint1.y + mParams.windowSize + 1,mImgs.beginImg.cols);
	int windowA_minHeight = std::max(windowA_middlePoint1.y - mParams.windowSize - 1, 0);
	int windowB_maxHeight = std::min(windowB_middlePoint1.y + mParams.windowSize + 1, mImgs.beginImg.cols);
	int windowB_minHeight = std::max(windowB_middlePoint1.y - mParams.windowSize - 1, 0);

	// Se creea una nueva imagen vacia para pintar unicamente los posibles rebajes
	mImgs.finalFilteredImg = cv::Mat::zeros(mImgs.beginImg.rows,mImgs.beginImg.cols,CV_8UC1);

	for( size_t i = 0; i < alllines.size(); i++ )
	{
		cv::Vec4i l = alllines[i];
		bool isP1windowA = l[1] > windowA_minHeight && l[1] < windowA_maxHeight;
		bool isP1windowB = l[1] > windowB_minHeight && l[1] < windowB_maxHeight;
		bool isP2windowA = l[3] > windowA_minHeight && l[3] < windowA_maxHeight;
		bool isP2windowB = l[3] > windowB_minHeight && l[3] < windowB_maxHeight;

		if(!((isP1windowA && isP2windowA) || (isP1windowB && isP2windowB)))
			continue;

		cv::line(mImgs.finalFilteredImg,cv::Point(l[0], l[1]), cv::Point(l[2], l[3]), 255, 3, CV_AA);
	}
	// Unimos los posibles espacios de las lineas a través de un dilate horizontal
	cv::Mat  lineskernel = cv::Mat::ones(cv::Size(mParams.finishHoriDilate,1),CV_8UC1);
	cv::dilate(mImgs.finalFilteredImg,mImgs.finalFilteredImg, lineskernel, cv::Point(-1,-1),5);

	if(mParams.debug && mParams.depthDebug)
	{
		cv::imwrite((mImgs.beginImgPath = QString(this->debugPath() + "/1_SlotsDetector_In.jpeg")).toStdString(),mImgs.beginImg);
		cv::imwrite((mImgs.thresholdImgPath = QString(this->debugPath() + "/2_SlotsDetector_Threshold.jpeg")).toStdString(),mImgs.thresholdImg);
		cv::imwrite((mImgs.gaussianImgPath = QString(this->debugPath() + "/3_SlotsDetector_Gaussian.jpeg")).toStdString(),mImgs.gaussianImg);
		cv::imwrite((mImgs.cannyImgPath = QString(this->debugPath() + "/4_SlotsDetector_Canny.jpeg")).toStdString(),mImgs.cannyImg);
		cv::imwrite((mImgs.closingImgPath = QString(this->debugPath() + "/5_lotsDetector_Closing.jpeg")).toStdString(),mImgs.closingImg);
		cv::imwrite((mImgs.finalFilteredImgPath = QString(this->debugPath() + "/6_SlotsDetector_Candidates.jpeg")).toStdString(),mImgs.finalFilteredImg);
	}

	return true;
}


QList<cv::Rect> DpiSlotsDetector::pairWindows(QList<cv::Rect> alist, QList<cv::Rect> blist, int maxGap, int minBlobSize, int minSlotSize)
{
	QList<cv::Rect>  out;
	for(int a = 0; a < alist.count(); a++)
	{
		cv::Rect ablob = alist.at(a);
		if(ablob.width < minBlobSize)
			continue;

		int aminx = ablob.x;
		int amaxx = ablob.x + ablob.width;
		for(int b = 0; b < blist.count(); b++)
		{
			cv::Rect bblob = blist.at(b);
			if(bblob.width < minBlobSize)
				continue;

			int bminx = bblob.x;
			int bmaxx = bblob.x + bblob.width;
			if(abs(aminx - bminx) < maxGap && (abs(bmaxx - amaxx)) < maxGap)
			{
				int xmin = std::min(ablob.x,bblob.x);
				int xmax = std::max(ablob.x + ablob.width,bblob.x + bblob.width);
				int ymin = std::min(ablob.y,bblob.y);
				int ymax = std::max(ablob.y + ablob.height,bblob.y + bblob.height);
				int slotWidth =  xmax - xmin;
				int slotHeight = ymax - ymin;
				if(slotWidth < minSlotSize)
					continue;
				out.append(cv::Rect(xmin,ymin,slotWidth, slotHeight));
			}
		}

	}
	return out;
}

QList<cv::Rect> DpiSlotsDetector::selectRects(QList<cv::Rect> inslots)
{
	QList<cv::Rect> slotsout;
	const int section1end = mParams.overlap;
	const int section2init = mImgs.finalFilteredImg.cols - mParams.overlap;
	for(cv::Rect r : inslots)
	{
		// Si el rebaje  comienza dentro de la sección 2 se descarta
		if(r.x > section2init)
			continue;
		// Si dentro de la sección1 y no llega hasta el incio del disco se descarta
		if(r.x < section1end && (r.x + r.width) < section1end)
			continue;

		cv::Rect rf = r;
		int finalPos = rf.x + rf.width;

		if(finalPos > section2init)
		{
			int cropSize =  finalPos - section2init;
			rf.width = rf.width - cropSize;
		}

		rf.x = rf.x - section1end;
		if(rf.x < 0)
		{
			rf.width += rf.x;
			rf.x = 0;
		}

		slotsout.append(rf);
	}
	return slotsout;
}
QList<cv::Rect> DpiSlotsDetector::expandRects(QList<cv::Rect> inslots, int width2expand, int height2expand, int maxImgWidth, int maxImgHeight)
{
	QList<cv::Rect> outSlots;
	for(int i = 0; i < inslots.size(); i++)
	{
		cv::Rect inslot = inslots.at(i);

		if(inslot.width < 1)
			continue;

		int finalHeight = inslot.height + 2 * height2expand;
		int finalWidth = inslot.width + 2 * width2expand;

		// Se comprueba que el ancho de rectángulo no sobrepase los límites de la imagen al expandirlo
		int beginPositionX = inslot.x - width2expand;
		int endPositionX = inslot.x + inslot.width + width2expand;
		int rectWidth2end = maxImgWidth - endPositionX;

		if(rectWidth2end < 0)
			finalWidth += rectWidth2end;

// CAMBIO 27/07/2021
//		if(beginPositionX < 0)
//		{
//			beginPositionX = 0;
//			finalWidth += beginPositionX;
//		}

		// Se comprueba que el alto del rectángulo no sobrepase los límites de la imagen al expandirlo
		int beginPositionY = inslot.y - height2expand;
		int endPositionY = inslot.y + inslot.height + height2expand;
		int rectHeight2end = maxImgHeight - endPositionY;

		if(rectHeight2end < 0)
			finalHeight += rectHeight2end;

		if(beginPositionY < 0)
		{
			beginPositionY = 0;
			finalHeight += beginPositionY;
		}

		// CAMBIO 27/07/2021
		if(rectWidth2end<0)
		{
			cv::Rect clearanceCompensation (0,beginPositionY,abs(rectWidth2end),finalHeight);
			outSlots.append(clearanceCompensation);

		}
		if(beginPositionX < 0)
		{
			cv::Rect clearanceCompensation (maxImgWidth-width2expand,beginPositionY,width2expand,finalHeight);
			outSlots.append(clearanceCompensation);
			beginPositionX = 0;
			finalWidth += beginPositionX;
		}
		// ---

		cv::Rect out(beginPositionX,beginPositionY,finalWidth,finalHeight);

		outSlots.append(out);
	}
	return outSlots;
}


QList<cv::Rect> DpiSlotsDetector::joinBlobs(QList<BlobStats> in, int maxGap)
{
	QList<QList<BlobStats>> kOut;

	double maxPosition = 0;

	for(int i = 0; i < in.count(); i++)
	{
		BlobStats inBlob = in.at(i);
		if(i == 0)
		{
			kOut.append(QList<BlobStats>() << inBlob);
			maxPosition = inBlob.maxx;
			continue;
		}
		QList<BlobStats> prevGroup = kOut.last();
		if(inBlob.minx <= maxPosition || inBlob.minx - maxPosition < maxGap)
		{
			kOut.last().append(inBlob);
			maxPosition = std::max(inBlob.maxx,maxPosition);
		}
		else
		{
			kOut.append(QList<BlobStats>() << inBlob);
			maxPosition = inBlob.maxx;
		}

	}
	QList<cv::Rect> out;



	for(QList<BlobStats> blobs : kOut)
	{
		int minvalx = std::numeric_limits<int>::max();
		int maxvalx = std::numeric_limits<int>::lowest();
		int minvaly = std::numeric_limits<int>::max();
		int maxvaly = std::numeric_limits<int>::lowest();

		for(int i = 0; i < blobs.count(); i++)
		{
			minvalx = std::min(int(blobs.at(i).minx),minvalx);
			maxvalx = std::max(int(blobs.at(i).maxx),maxvalx);
			minvaly = std::min(int(blobs.at(i).miny),minvaly);
			maxvaly = std::max(int(blobs.at(i).maxy),maxvaly);
		}
		out.append(cv::Rect(minvalx,minvaly,maxvalx-minvalx,maxvaly - minvaly));
	}

	return out;
}

QList<BlobStats> DpiSlotsDetector::sortBlobs(QList<BlobStats> in)
{
	QList<BlobStats> out;

	for(int i = 0; i < in.count(); i++)
	{
		BlobStats newBlob = in.at(i);
		if(!out.count())
		{
			out.append(newBlob);
			continue;
		}

		if(newBlob.minx <= out.first().minx)
		{
			out.prepend(newBlob);
			continue;
		}

		bool added = false;
		for(int j = 1; j < out.count(); j++)
		{
			BlobStats prevOutBlob = out.at(j-1);
			BlobStats nextOutBlob = out.at(j);

			if(newBlob.minx <= nextOutBlob.minx && newBlob.minx >= prevOutBlob.minx)
			{
				out.insert(j,newBlob);
				added = true;
				break;
			}
		}

		if(!added)
			out.append(newBlob);
	}

	return out;
}
QString DpiSlotsDetector::generateXml(QString measurement, QString type)
{
	QString tag = QString("<Defect type =\"%5\" zone =\"%1\"  diameter=\"%2\" depth=\"%3\" limitcontrol=\"%4\"/>" );
	tag = tag.arg(measurement).arg("-").arg("-").arg("false").arg(type);
	return tag;
}

QString DpiSlotsDetector::generateXml(QString measurement, QString type, int zone_id)
{
	QString tag = QString("<Defect type =\"%5\" zone =\"%1\"  diameter=\"%2\" depth=\"%3\" limitcontrol=\"%4\" zone_id = \"%6\"/>" );
	tag = tag.arg(measurement).arg("-").arg("-").arg("false").arg(type).arg(zone_id);
	return tag;
}

