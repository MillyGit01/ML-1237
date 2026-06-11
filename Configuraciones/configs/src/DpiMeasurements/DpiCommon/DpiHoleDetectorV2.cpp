#include "DpiHoleDetectorV2.h"
#include "Blobs.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <02-AuxFunctions/HampelFilterVariant.h>
#include <02-AuxFunctions/MedianFilter1D.h>
#include <QElapsedTimer>
#include <DpiCommon.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <03-DSIplusUtil/MathUtil.h>
#include "Defines.h"

void DpiHoleDetectorV2::detect()
{
    DSI_LOG_1_IF(mParams.debug,TR("%1 - Finding holes in  %2.").arg(this->metaObject()->className()).arg(this->mMeasName));

    cv::Mat transposeImgBase;
	int n_files=250;
	cv::Mat inImgAux(mInImg.rows+n_files*2,mInImg.cols,mInImg.type());
	DpiCommon::composeMatrix(mInImg,inImgAux,n_files);
	cv::transpose(inImgAux,transposeImgBase);

    QElapsedTimer timeTaladros;
    timeTaladros.start();
    if(mParams.debug && DEBUG_FULL)
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("detecto_holes0.raw"),'w',mInImg);

    //ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("detecto_holes1.raw"),'w',transposeImgBase);

    //cv::Mat hampelOutTranspose(transposeImgBase.rows,transposeImgBase.cols,CV_64F);
    //HampelFilterVariant filter(mParams.filter_hampelWindow,mParams.filter_hampelWindow);

    //for (int i = 0; i < transposeImgBase.rows; i++)
    //  filter.Apply((const double*)transposeImgBase.ptr(i),transposeImgBase.cols,(double*)hampelOutTranspose.ptr(i));

    cv::Mat grad1(transposeImgBase.rows,transposeImgBase.cols,CV_64F);
	cv::Mat grad21(inImgAux.rows,inImgAux.cols,CV_64F);
	QVector<double>Kernel{-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,1,1,1,1,1,1,1,1,1,1};
	bool ret = convolve1D((double*)transposeImgBase.ptr(),(double*)grad1.ptr(),transposeImgBase.cols*transposeImgBase.rows,Kernel.data(),Kernel.length());
	ret = convolve1D((double*)inImgAux.ptr(),(double*)grad21.ptr(),inImgAux.cols*inImgAux.rows,Kernel.data(),Kernel.length());

	//
	//cv::Mat hampelOut(inImgAux.rows,inImgAux.cols,CV_64F);
	//for (int i = 0; i < inImgAux.rows; i++)
		//filter.Apply((const double*)inImgAux.ptr(i),inImgAux.cols,(double*)hampelOut.ptr(i));
	 //cv::Mat diffBin2(hampelOut.rows,hampelOut.cols,CV_8UC1);
	//diffBin2 =  abs(inImgAux - hampelOut) < 0.01;
	//ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("detecto_holes_trans.raw"),'w',diffBin2);

    cv::Mat holesOutBin(mInImg.rows,mInImg.cols,CV_8U);

    cv::Mat diffBin(transposeImgBase.rows,transposeImgBase.cols,CV_8UC1);
	double median = Median(transposeImgBase.ptr<double>(),transposeImgBase.cols*transposeImgBase.rows);
	diffBin =  transposeImgBase < median-mParams.holesMedianDistance;
	if(mParams.debug)
		cv::imwrite(QString().append(mParams.debug_filePath).append("0_holes_bin.jpg").toStdString(),diffBin);

    cv::Mat filteredImg;
    cv::transpose(diffBin,filteredImg);
	cv::transpose(grad1,grad1);
	cv::Mat binGrad1(grad1.rows,grad1.cols,CV_8U);
	binGrad1= abs(grad1)>mParams.holesMinThreshold;
    cv::Mat binGrad21(grad21.rows,grad21.cols,CV_8U);
    binGrad21=abs(grad21)>mParams.holesMinThreshold; //TODO: hacer más óptimo (con menos transpose y menos operaciones)
    if(mParams.debug && DEBUG_FULL)
    {
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("detecto_holes_conv1.raw"),'w',binGrad1);
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("detecto_holes_conv2.raw"),'w',binGrad21);
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("detecto_holes_conv12.raw"),'w',grad1);
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("detecto_holes_conv22.raw"),'w',grad21);
    }

    filteredImg = filteredImg+binGrad1+binGrad21;
	if(mParams.debug)
		cv::imwrite(QString().append(mParams.debug_filePath).append("3_holes.jpg").toStdString(),filteredImg);

    cv::Size  ksize2=cv::Size(mParams.holesHorizontalOpening,mParams.holesVerticalOpening);//TODO: parametro
    cv::Mat kernel2=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize2);
    cv::morphologyEx(filteredImg,filteredImg,cv::MORPH_OPEN,kernel2);
    if(mParams.debug && DEBUG_FULL)
	{
		cv::imwrite(QString().append(mParams.debug_filePath).append("4_holes_blopen.jpg").toStdString(),filteredImg);
	}
    //eliminamos todo lo que no está en la franja de los agujeros
	cv::Rect zeros1(0,0,mParams.holesCropSize,filteredImg.rows);
	cv::Rect zeros2(filteredImg.cols-mParams.holesCropSize,0,mParams.holesCropSize-1,filteredImg.rows);
	
    filteredImg(zeros1).setTo(0);
    filteredImg(zeros2).setTo(0);
    	cv::Size ksize_closing = cv::Size(mParams.holesHorizontalClosing,mParams.holesVerticalClosing);
	cv::Mat kernel_closing=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize_closing);
	cv::morphologyEx(filteredImg,filteredImg,cv::MORPH_CLOSE,kernel_closing);

    //eliminar otros blobs que no sean los taladros. Todo lo 'pequeño'
	cv::Size  ksize=cv::Size(mParams.holesSecondOpeningSize,mParams.holesSecondOpeningSize);

    cv::Mat kernel=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
    cv::morphologyEx(filteredImg,filteredImg,cv::MORPH_OPEN,kernel);

	if(mParams.debug)
		cv::imwrite(QString().append(mParams.debug_filePath).append("5_holes_blopen.jpg").toStdString(),filteredImg);

    //dilatar los taladros

    	 ksize = cv::Size(mParams.holesDilatingSize,mParams.holesDilatingSize);

    kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
    cv::morphologyEx(filteredImg,filteredImg,cv::MORPH_DILATE,kernel);
    
    if(mParams.debug)
		cv::imwrite(QString().append(mParams.debug_filePath).append("6_holes_bldilate.jpg").toStdString(),filteredImg);

    cv::Mat filteredImgTrimmed(mInImg.rows,mInImg.cols,CV_8UC1);
    memcpy(filteredImgTrimmed.ptr<uchar>(), filteredImg.ptr<uchar>(n_files), sizeof (uchar)*filteredImgTrimmed.rows*filteredImgTrimmed.cols);
    if(mParams.debug && DEBUG_FULL)
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("defectos_holesTrimmed.raw"),'w',filteredImgTrimmed);

    // crear blobs con los taladros

    Blobs  blobs(((filteredImgTrimmed != 0) & 0x01),400,1000000);

    mHolesImg = ((filteredImgTrimmed != 0) & 0x01);
	if(mParams.debug)
		cv::imwrite(QString().append(mParams.debug_filePath).append("7_holes_trimmer.jpg").toStdString(),filteredImgTrimmed);

    mHolesFound = blobs.GetNBlobs();
    int choppedEndHole=0;
	int choppedStartHole=0;
	BlobStats stats;

	for (int b = 0; b < mHolesFound; b++)
	{
		stats = blobs.GetBlobStats<uchar>(b,mHolesImg);
		if (stats.maxy>mHolesImg.rows-2) //revisar
			choppedEndHole=1;
		if (stats.miny<2)
			choppedStartHole=1;
	}
	if (choppedEndHole && choppedStartHole)
		mHolesFound=mHolesFound-1;
	DSI_LOG_1_IF(mParams.debug,TR("%1 - Found %2 holes in  %3.").arg(this->metaObject()->className()).arg(mHolesFound).arg(this->mMeasName));

	if(false)//this->mMeasName.compare("Apoyo cubo")==0)
	{
		cv::Rect garras(500,0,100,mHolesImg.rows);
		mHolesImg(garras).setTo(1);
	}

    if(mParams.debug && DEBUG_FULL)
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("holes_garra.raw"),'w',mHolesImg);
    DSI_LOG_1_IF(mParams.debug,TR("%1 - Found %2 holes in  %3.").arg(this->metaObject()->className()).arg(mHolesFound).arg(this->mMeasName));

}

bool DpiHoleDetectorV2::loadFromXml(QString xmlPath)
{
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml from ") <<xmlPath);
		return false;
	}
	config.SendToLog(true);
	QString ok;
	config.GetParameter("holesMedianDistance#DpiHoleDetector",&mParams.holesMedianDistance,2000);
	config.GetParameter("holesMinThreshold#DpiHoleDetector",&mParams.holesMinThreshold,1000);
	config.GetParameter("holesHorizontalOpening#DpiHoleDetector",&mParams.holesHorizontalOpening,100);
	config.GetParameter("holesVerticalOpening#DpiHoleDetector",&mParams.holesVerticalOpening,100);
	config.GetParameter("holesHorizontalClosing#DpiHoleDetector",&mParams.holesHorizontalClosing,100);
	config.GetParameter("holesVerticalClosing#DpiHoleDetector",&mParams.holesVerticalClosing,100);
	config.GetParameter("holesVerticalClosing#DpiHoleDetector",&mParams.holesSecondOpeningSize,100);
	config.GetParameter("holesDilatingSize#DpiHoleDetector",&mParams.holesDilatingSize,100);
	config.GetParameter("holesCropSize#DpiHoleDetector",&mParams.holesCropSize,100);
	return true;
}
