#include "DpiHoleDetector.h"
#include "Blobs.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <02-AuxFunctions/HampelFilterVariant.h>
#include <QElapsedTimer>
#include <DpiCommon.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <03-DSIplusUtil/MathUtil.h>
#include "Defines.h"

QList<cv::Rect> DpiHoleDetector::detect()
{
	int n_files=250;
	cv::Mat inImgAux(mInImg.rows+n_files*2,mInImg.cols,mInImg.type());
	DpiCommon::prepostMatrix(mInImg,inImgAux,n_files);
	cv::Mat binarizedImg(inImgAux.rows,inImgAux.cols,CV_8UC1);
	double median = Median(inImgAux.ptr<double>(),inImgAux.cols*inImgAux.rows);
	binarizedImg =  inImgAux < (median-mParams.holesMedianDistance);
	if(mParams.debug && DEBUG_FULL)
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("0_holes_bin.raw"),'w',binarizedImg);
	cv::Size  ksize=cv::Size(mParams.holesHorizontalOpening,mParams.holesVerticalOpening);
	cv::Mat kernel=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
	cv::morphologyEx(binarizedImg,binarizedImg,cv::MORPH_OPEN,kernel);
	cv::Rect zeros1(0,0,mParams.holesCropSize,binarizedImg.rows);
	cv::Rect zeros2(binarizedImg.cols-mParams.holesCropSize,0,mParams.holesCropSize-1,binarizedImg.rows);
	if(mParams.debug && DEBUG_FULL)
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("1_holes_open.raw"),'w',binarizedImg);

	binarizedImg(zeros1).setTo(0);
	binarizedImg(zeros2).setTo(0);
	ksize = cv::Size(mParams.holesDilatingSize,mParams.holesDilatingSize);
	if(mParams.debug && DEBUG_FULL)
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("1_holes_dilate.raw"),'w',binarizedImg);


   kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
   cv::morphologyEx(binarizedImg,binarizedImg,cv::MORPH_DILATE,kernel);
   Blobs  blobs(((binarizedImg != 0) & 0x01),mParams.holesMinThreshold,mParams.holesMaxThreshold);
   BlobStats stats;
   mHolesFound = blobs.GetNBlobs();
   if(mParams.debug && DEBUG_FULL)
	   ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("2_holes_blobs.raw"),'w',blobs.GetBlobImage());

    QList<cv::Rect> holes;
   for (int b = 0; b < mHolesFound; b++)
   {
	   stats = blobs.GetBlobStats<uchar>(b,inImgAux);
	   if((stats.maxy>n_files-1) && (stats.miny<mInImg.rows+n_files-1))
	   {
			   int initPointx = std::max(int(stats.minx-mParams.holesClearance),0);
			   int initPointy = std::max(int(stats.miny-mParams.holesClearance-n_files),0);
			   int endPointx = std::min(int(stats.maxx+mParams.holesClearance+20),mInImg.cols);
			   int endPointy = std::min(int(stats.maxy+mParams.holesClearance-n_files),mInImg.rows);

			   int w = std::min(int(endPointx - initPointx), (mInImg.cols-initPointx));
			   int h = std::min((endPointy -initPointy), (mInImg.rows-initPointy));
			   cv::Rect holeRectagle(std::max(initPointx,0),std::max(initPointy,0),w,h);
			   holes.append(holeRectagle);
	  }



   }
return holes;
}

bool DpiHoleDetector::loadFromXml(QString xmlPath)
{
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml from ") <<xmlPath);
		return false;
	}
	config.SendToLog(true);
	QString ok;
	config.GetParameter("holesMedianDistance#DpiHoleDetector",&mParams.holesMedianDistance,mParams.holesMedianDistance);
	config.GetParameter("holesMinThreshold#DpiHoleDetector",&mParams.holesMinThreshold,mParams.holesMinThreshold);
	config.GetParameter("holesMaxThreshold#DpiHoleDetector",&mParams.holesMaxThreshold,mParams.holesMaxThreshold);
	config.GetParameter("holesHorizontalOpening#DpiHoleDetector",&mParams.holesHorizontalOpening,mParams.holesHorizontalOpening);
	config.GetParameter("holesVerticalOpening#DpiHoleDetector",&mParams.holesVerticalOpening,mParams.holesVerticalOpening);
	config.GetParameter("holesHorizontalClosing#DpiHoleDetector",&mParams.holesHorizontalClosing,mParams.holesHorizontalClosing);
	config.GetParameter("holesVerticalClosing#DpiHoleDetector",&mParams.holesVerticalClosing,mParams.holesVerticalClosing);
	config.GetParameter("holesVerticalClosing#DpiHoleDetector",&mParams.holesSecondOpeningSize,mParams.holesSecondOpeningSize);
	config.GetParameter("holesDilatingSize#DpiHoleDetector",&mParams.holesDilatingSize,mParams.holesDilatingSize);
	config.GetParameter("holesCropSize#DpiHoleDetector",&mParams.holesCropSize,mParams.holesCropSize);
	return true;
}


