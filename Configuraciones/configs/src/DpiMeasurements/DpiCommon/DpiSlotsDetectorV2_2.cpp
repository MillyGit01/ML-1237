#include "DpiSlotsDetectorV2_2.h"
#include "DpiCommon.h"
#include "Blobs.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <02-AuxFunctions/MedianFilter1D.h>
#include <DpiFindCorner.h>
#include <03-DSIplusUtil/MathUtil.h>
#include <02-AuxFunctions/HampelFilterVariant.h>
#include <Defines.h>


DpiSlotsDetectorV2_2::DpiSlotsDetectorV2_2(QString measurementName, cv::Mat img)
    : mMeasurementName(measurementName), mData(img)
{

}

bool DpiSlotsDetectorV2_2::loadParamsFromXml(QString xmlPath)
{
    bool ok;
	mParams = DpiSlotsDetectorV2_2::LoadParamsFromXml(xmlPath,&ok);
    return ok;
}

DpiSlotsDetectorV2_2::Params DpiSlotsDetectorV2_2::LoadParamsFromXml(QString xmlPath, bool* ok)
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
    QString okstr;
    config.GetParameter("DepthDebug#DpiSlotsDetector",&okstr);
    params.depthDebug = okstr.compare("true",Qt::CaseInsensitive) == 0;
	//Reference corner configurations
	config.GetParameter("RmaxCorner#ReferenceCornerConfigurations#DpiSlotsDetector",&params.slotReferenceCorner.rmaxCorner,params.slotReferenceCorner.rmaxCorner);
	config.GetParameter("RminCorner#ReferenceCornerConfigurations#DpiSlotsDetector",&params.slotReferenceCorner.rminCorner,params.slotReferenceCorner.rminCorner);
	config.GetParameter("ZmaxCorner#ReferenceCornerConfigurations#DpiSlotsDetector",&params.slotReferenceCorner.zmaxCorner,params.slotReferenceCorner.zmaxCorner);
	config.GetParameter("ZminCorner#ReferenceCornerConfigurations#DpiSlotsDetector",&params.slotReferenceCorner.zminCorner,params.slotReferenceCorner.zminCorner);
	config.GetParameter("GradMaxValue#ReferenceCornerConfigurations#DpiSlotsDetector",&params.slotReferenceCorner.gradMaxValue,params.slotReferenceCorner.gradMaxValue);
	config.GetParameter("GradMinValue#ReferenceCornerConfigurations#DpiSlotsDetector",&params.slotReferenceCorner.gradMinValue,params.slotReferenceCorner.gradMinValue);
	//Top corner configurations
	config.GetParameter("RmaxCorner#TopCornerReference#DpiSlotsDetector",&params.topReferenceCorner.rmaxCorner,params.topReferenceCorner.rmaxCorner);
	config.GetParameter("RminCorner#TopCornerReference#DpiSlotsDetector",&params.topReferenceCorner.rminCorner,params.topReferenceCorner.rminCorner);
	config.GetParameter("ZmaxCorner#TopCornerReference#DpiSlotsDetector",&params.topReferenceCorner.zmaxCorner,params.topReferenceCorner.zmaxCorner);
	config.GetParameter("ZminCorner#TopCornerReference#DpiSlotsDetector",&params.topReferenceCorner.zminCorner,params.topReferenceCorner.zminCorner);
	config.GetParameter("GradMaxValue#TopCornerReference#DpiSlotsDetector",&params.topReferenceCorner.gradMaxValue,params.topReferenceCorner.gradMaxValue);
	config.GetParameter("GradMinValue#TopCornerReference#DpiSlotsDetector",&params.topReferenceCorner.gradMinValue,params.topReferenceCorner.gradMinValue);
	config.GetParameter("NumLinesEvaluated#TopCornerReference#DpiSlotsDetector",&params.topReferenceCorner.numLinesEvaluated,params.topReferenceCorner.numLinesEvaluated);
	//Bottom corner configurations
	config.GetParameter("RmaxCorner#BottomCornerReference#DpiSlotsDetector",&params.bottonReferenceCorner.rmaxCorner,params.bottonReferenceCorner.rmaxCorner);
	config.GetParameter("RminCorner#BottomCornerReference#DpiSlotsDetector",&params.bottonReferenceCorner.rminCorner,params.bottonReferenceCorner.rminCorner);
	config.GetParameter("ZmaxCorner#BottomCornerReference#DpiSlotsDetector",&params.bottonReferenceCorner.zmaxCorner,params.bottonReferenceCorner.zmaxCorner);
	config.GetParameter("ZminCorner#BottomCornerReference#DpiSlotsDetector",&params.bottonReferenceCorner.zminCorner,params.bottonReferenceCorner.zminCorner);
	config.GetParameter("GradMaxValue#BottomCornerReference#DpiSlotsDetector",&params.bottonReferenceCorner.gradMaxValue,params.bottonReferenceCorner.gradMaxValue);
	config.GetParameter("GradMinValue#BottomCornerReference#DpiSlotsDetector",&params.bottonReferenceCorner.gradMinValue,params.bottonReferenceCorner.gradMinValue);
	config.GetParameter("NumLinesEvaluated#BottomCornerReference#DpiSlotsDetector",&params.bottonReferenceCorner.numLinesEvaluated,params.bottonReferenceCorner.numLinesEvaluated);
	//General configurations
	config.GetParameter("SlotDiffMaxLimit#DpiSlotsDetector",&params.slotDiffMaxLimit,params.slotDiffMaxLimit);
    config.GetParameter("SlotDiffMinLimit#DpiSlotsDetector",&params.slotDiffMinLimit,params.slotDiffMinLimit);
    config.GetParameter("SlotVerticalOffset#DpiSlotsDetector",&params.slotVerticalOffset,params.slotVerticalOffset); // ++
    config.GetParameter("MedianLimit#DpiSlotsDetector",&params.mMedianLimit,params.mMedianLimit); // ++
    config.GetParameter("MaxPixelDistance#DpiSlotsDetector",&params.maxPixelDistance,params.maxPixelDistance);
    config.GetParameter("SlotClearance#DpiSlotsDetector",&params.slotClearance,params.slotClearance);
    config.GetParameter("SlotChannel#DpiSlotsDetector",&params.slotChannel,params.slotChannel);

//    config.GetParameter("CropSlot#DpiSlotsDetector",&okstr); // CROPSLOT
//    params.cropSlot = okstr.compare("true",Qt::CaseInsensitive) == 0; // CROPSLOT

    *ok = true;
    return params;
}

QList<cv::Rect> DpiSlotsDetectorV2_2::detect()
{
    DSI_LOG_3(QString("%1 - Starting slot detection on %2.").arg(this->metaObject()->className()).arg(mMeasurementName));

    cv::Rect zone;
    cv::Mat cornerMatrix(mData.rows,mData.cols,CV_8U);
	if (!DpiFindCorner::getRegion(mData,zone,mParams.slotReferenceCorner.rminCorner,mParams.slotReferenceCorner.rmaxCorner,mParams.slotReferenceCorner.zminCorner,mParams.slotReferenceCorner.zmaxCorner))
    {
        DSI_LOG_WARNING(TR("%1 - Not valid region found in data").arg(this->metaObject()->className()));
        return QList<cv::Rect>();

    }

	DpiFindCorner findcorner(this->mMeasurementName,mData,zone,mParams.slotReferenceCorner.gradMinValue,mParams.slotReferenceCorner.gradMaxValue);

    findcorner.enableDebug(this->mParams.debug);
    findcorner.setDebugPath(this->debugPath());
    //findcorner.setMedianLimit(mParams.mMedianLimit); // ++

    bool find= findcorner.FindCorner();
    if (!find)
    {
        DSI_LOG_WARNING(TR("%1 - Not corner found in data").arg(this->metaObject()->className()));
        return QList<cv::Rect>();
    }

    cv::Mat data;
    data=mData;

    std::vector<cv::Mat> channels;
    cv::split(data,channels);

    QVector<int> contour;

    // Contorno seleccionado
    for(int i = 0; i < data.rows; i++)
        contour.append(findcorner.GetOutColVector().at<double>(i,0));

    // ++
    QList <cv::Rect> firstSlot, secondSlot;
    QList<cv::Rect> foundSlots;
    bool ok;

    ok = this->candidatesSelection(channels[mParams.slotChannel], contour, firstSlot, 0, mParams.bottonReferenceCorner); //TODO poner como parámetro
    if(!ok)
    {
		return QList<cv::Rect>();
    }


    ok = this->candidatesSelection(channels[mParams.slotChannel], contour, secondSlot, mParams.slotVerticalOffset, mParams.topReferenceCorner);
    if(!ok)
    {
		return QList<cv::Rect>();
    }
    for (auto slotdown:firstSlot)
    {
        for(auto slotsup:secondSlot)
        {
            if(slotdown.y>slotsup.y-mParams.slotClearance && slotdown.y<slotsup.y+mParams.slotClearance)
            {
				if((slotdown.y+slotdown.height)>((slotsup.y+slotsup.height)-mParams.slotClearance) && (slotdown.y+slotdown.height)<((slotsup.height+slotsup.y)+mParams.slotClearance))
                    foundSlots.append(slotdown);
            }
        }
    }

    // ++
	if(foundSlots.isEmpty())
		DSI_LOG_3(TR("%1 - Not Slot found").arg(this->metaObject()->className()));
    for(cv::Rect slot : foundSlots)
    {
        DSI_LOG_3(TR("%1 - Found slot  width  x: %2 y:%3 width: %4 height: %5")
                  .arg(this->metaObject()->className()).arg(slot.x).arg(slot.y).arg(slot.width).arg(slot.height));
    }
	// recortar el rebaje correctamente (hacer funcion)
	if(mParams.cropSlot)
	{
        DSI_LOG_3(TR("%1 - CropSlot enabled: cropping data").arg(this->metaObject()->className()));
		QList<cv::Rect> foundSlotsCropped = cropSlot(foundSlots);

        //QList<cv::Rect> foundSlotsExtended; // CROPSLOT

		for(cv::Rect slot : foundSlotsCropped)
		{
            //cv::Rect slotExtended(slot.x,slot.y-mParams.slotClearance,slot.width,slot.height+mParams.slotClearance); // CROPSLOT
			DSI_LOG_1(TR("%1 - Found slot  width  x: %2 y:%3 width: %4 height: %5")
					  .arg(this->metaObject()->className()).arg(slot.x).arg(slot.y).arg(slot.width).arg(slot.height));
            //foundSlotsExtended.append(slotExtended); // CROPSLOT

		}
        return foundSlotsCropped;
        //return foundSlotsExtended; // CROPSLOT
	}
	else
		return  foundSlots;

}

bool DpiSlotsDetectorV2_2::candidatesSelection(cv::Mat channelR, QVector<int> contour, QList<cv::Rect> &foundSlots, int verticalOffset, CornerParameters referenceCornerParameters)
{
    QList<float> radius;
    QList<float> radiusOffset;
	QList<double> diff;
	QList<float> diffMean;

    QList<int> candidates;
	qreal sumDiff=0;
	//buscamos la esquina de referencia:
	cv::Rect zone;
	cv::Mat cornerMatrix(mData.rows,mData.cols,CV_8U);
	if (!DpiFindCorner::getRegion(mData,zone,referenceCornerParameters.rminCorner,referenceCornerParameters.rmaxCorner,referenceCornerParameters.zminCorner,referenceCornerParameters.zmaxCorner))
	{
		DSI_LOG_WARNING(TR("%1 - Not reference zone found in data").arg(this->metaObject()->className()));
		return false;

	}

	DpiFindCorner findcorner(this->mMeasurementName,mData,zone,referenceCornerParameters.gradMinValue,referenceCornerParameters.gradMaxValue);

	findcorner.enableDebug(this->mParams.debug);
	findcorner.setDebugPath(this->debugPath());

	bool find= findcorner.FindCorner();
	if (!find)
	{
		DSI_LOG_WARNING(TR("%1 - Not reference corner found in data").arg(this->metaObject()->className()));
		return false;
	}
	QVector<int> referenceContour;
	for(int i = 0; i < mData.rows; i++)
		referenceContour.append(findcorner.GetOutColVector().at<double>(i,0));


    for(int i = 0; i < contour.count(); i++)
    {
        qreal r = channelR.at<double>(i,contour[i]+verticalOffset); // para la primera mitad del slot el vertical offset sera 0, pero para la seg
		qreal sumR1 = 0;
		qreal sumR2 = 0;
		int nPoints = abs(referenceCornerParameters.numLinesEvaluated);
		int sing = referenceCornerParameters.numLinesEvaluated/nPoints;
		for (int point = 0; point<nPoints;point++)
		{
			qreal r = channelR.at<double>(i,contour[i]+verticalOffset-(sing)*point); // para la primera mitad del slot el vertical offset sera 0, pero para la seg
			sumR1+=r;
			qreal r2 = channelR.at<double>(i,std::max(0,referenceContour[i]+(sing)*point));
			sumR2+=r2;
		}
		qreal meanR1  = sumR1/nPoints;
		qreal meanR2  = sumR2/nPoints;
		qreal d = qAbs(meanR1 - meanR2);
		radius.append(meanR1); // Estos tres solo se utilizan para salidas en debug
		radiusOffset.append(meanR2);
        diff.append(d);
		sumDiff += d;
//        int calif = d > mParams.slotDiffMinLimit && d < mParams.slotDiffMaxLimit;//d > 1 && d < 10;
//		candidates.append(calif);
    }


	QVector<double> diffVector_aux = diff.toVector();
	QVector<double> diffVector(diffVector_aux.length());
	HampelFilterVariant hampelFilter(15,10);
	hampelFilter.Apply(diffVector_aux.data(),diffVector_aux.length(),diffVector.data());
//	diffVector = diffVector_aux;
	double medianDiff = Median(diffVector.data(),diffVector.length());
//	qreal meanDiff = sumDiff/diff.length();
	for(auto dp:diffVector)
	{

		int calif = (abs(dp-medianDiff)) > mParams.slotDiffMinLimit && (abs(dp-medianDiff)) < mParams.slotDiffMaxLimit;//d > 1 && d < 10;
		candidates.append(calif);
		diffMean.append(abs(dp-medianDiff));
	}
    QList<int> candidatesExpanded;
    candidatesExpanded.append(candidates.mid(candidates.count() - 501,candidates.count()));
    candidatesExpanded.append(candidates);
    candidatesExpanded.append(candidates.mid(0,500));

    QList<QPoint> groups;

    for(int pixel = 0; pixel < candidatesExpanded.count(); pixel++)
    {
        int currentPixelIsValid = candidatesExpanded.value(pixel);

        if(!currentPixelIsValid)
            continue;

        if(!groups.count())
        {
            groups.append(QPoint(pixel,pixel));
            continue;
        }

        int lastPixel = groups.last().y();

        if(pixel - lastPixel < mParams.maxPixelDistance) //30
            groups.last().setY(pixel);
        else
            groups.append(QPoint(pixel,pixel));
    }

    QList<cv::Rect> foundSlots_aux;

	for(QPoint p : groups)
	{
		if(p.y() - p.x() > mParams.SlotMinWidth) // configurable
		{
			int minx = std::max(0, p.x() - mParams.slotClearance);
			int maxx = std::min(mData.rows+500,p.y() + mParams.slotClearance);//80

			if(minx >= maxx)
				continue;

			if(minx < 499)
			{
				if(maxx < 499)
					continue;
				int diff = 499 - minx;
				cv::Rect r(0,mData.rows - diff,mData.cols,diff);
				foundSlots_aux.append(r);
				minx = 500;
			}
			int width = maxx - minx;
			foundSlots_aux.append(cv::Rect(0,std::max((minx - 500),0),mData.cols,width));
		}
	}
    if(mParams.debug && DEBUG_FULL)
	{
		DpiCommon::SaveData(radius,this->debugPath() + "/cornerRadius.txt");
		DpiCommon::SaveData(radiusOffset,this->debugPath() + "/radiusOffset.txt");
		//DpiCommon::SaveData(diff,this->debugPath() + "/diff.txt");
		DpiCommon::SaveData(diffMean,this->debugPath() + "/diffMean.txt");
        DpiCommon::SaveData(candidatesExpanded,this->debugPath() + "/candidatese.txt");
    }


    for(cv::Rect slot : foundSlots_aux)
    {
        DSI_LOG_3(TR("%1 - Found slot candidates width  x: %2 y:%3 width: %4 height: %5")
                  .arg(this->metaObject()->className()).arg(slot.x).arg(slot.y).arg(slot.width).arg(slot.height));
    }



    foundSlots = foundSlots_aux;
    return true;

}
QList<cv::Rect> DpiSlotsDetectorV2_2::cropSlot(QList<cv::Rect> foundSlots)
{
	QList<cv::Rect> foundSlotsCropped;
	cv::Rect zone;
	for(cv::Rect slot : foundSlots)
	{
        if (!DpiFindCorner::getRegion(mData(slot),zone,mParams.slotReferenceCorner.rminCorner,mParams.slotReferenceCorner.rmaxCorner,mParams.zMinSlot,mParams.zMaxSlot))
		{
			DSI_LOG_WARNING(TR("%1 - Not valid region found in slot").arg(this->metaObject()->className()));
			cv::Rect slotCropped(slot.x,std::max(slot.y-mParams.slotClearance,0),slot.width,std::min(slot.height+2*mParams.slotClearance,mData.rows));
			foundSlotsCropped.append(slotCropped);
			continue;
		}

		DpiFindCorner findcorner(this->mMeasurementName,mData(slot),zone,35,45);

		findcorner.enableDebug(this->mParams.debug);
		findcorner.setDebugPath(this->debugPath());
		findcorner.setSmoothing(false);

		bool find= findcorner.FindCorner();
		if (!find)
		{
			DSI_LOG_WARNING(TR("%1 - Not corner found in slot").arg(this->metaObject()->className()));
			cv::Rect slotCropped(slot.x,std::max(slot.y-mParams.slotClearance,0),slot.width,std::min(slot.height+2*mParams.slotClearance,mData.rows));
			foundSlotsCropped.append(slotCropped);
			continue;
		}
		double maxSlotValue=0;
		for(int i = 0; i < mData(slot).rows; i++)
			maxSlotValue = std::max(findcorner.GetOutColVector().at<double>(i,0),maxSlotValue);
		maxSlotValue = std::min(int(maxSlotValue),mData.cols);
        cv::Rect slotCropped(slot.x,std::max(slot.y-mParams.slotClearance,0),maxSlotValue-slot.x+35,std::min(slot.height+2*mParams.slotClearance,mData.rows));
		foundSlotsCropped.append(slotCropped);
	}
	return foundSlotsCropped;
}

