#include "DpiSlotsDetectorV2.h"
#include "DpiCommon.h"
#include "Blobs.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <02-AuxFunctions/MedianFilter1D.h>
#include <DpiFindCorner.h>
#include <03-DSIplusUtil/MathUtil.h>
#include "Defines.h"


DpiSlotsDetectorV2::DpiSlotsDetectorV2(QString measurementName, cv::Mat img)
    : mMeasurementName(measurementName), mData(img)
{

}

bool DpiSlotsDetectorV2::loadParamsFromXml(QString xmlPath)
{
    bool ok;
    mParams = DpiSlotsDetectorV2::LoadParamsFromXml(xmlPath,&ok);
    return ok;
}

DpiSlotsDetectorV2::Params DpiSlotsDetectorV2::LoadParamsFromXml(QString xmlPath, bool* ok)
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

    config.GetParameter("RmaxCorner#DpiSlotsDetector",&params.mRmaxCorner,params.mRmaxCorner);
    config.GetParameter("RminCorner#DpiSlotsDetector",&params.mRminCorner,params.mRminCorner);
    config.GetParameter("ZmaxCorner#DpiSlotsDetector",&params.mZmaxCorner,params.mZmaxCorner);
    config.GetParameter("ZminCorner#DpiSlotsDetector",&params.mZminCorner,params.mZminCorner);
    config.GetParameter("GradMaxValue#DpiSlotsDetector",&params.mGradMaxValue,params.mGradMaxValue);
    config.GetParameter("GradMinValue#DpiSlotsDetector",&params.mGradMinValue,params.mGradMinValue);
    config.GetParameter("SlotDiffMaxLimit#DpiSlotsDetector",&params.slotDiffMaxLimit,params.slotDiffMaxLimit);
    config.GetParameter("SlotDiffMinLimit#DpiSlotsDetector",&params.slotDiffMinLimit,params.slotDiffMinLimit);
    config.GetParameter("SlotVerticalOffset#DpiSlotsDetector",&params.slotVerticalOffset,params.slotVerticalOffset); // ++
    config.GetParameter("MedianLimit#DpiSlotsDetector",&params.mMedianLimit,params.mMedianLimit); // ++
    config.GetParameter("DiffPixelOffset#DpiSlotsDetector",&params.diffPixelOffset,params.diffPixelOffset);
	config.GetParameter("DiffPixelOffset2#DpiSlotsDetector",&params.diffPixelOffset2,params.diffPixelOffset2);
    config.GetParameter("MaxPixelDistance#DpiSlotsDetector",&params.maxPixelDistance,params.maxPixelDistance);
    config.GetParameter("SlotClearance#DpiSlotsDetector",&params.slotClearance,params.slotClearance);
	config.GetParameter("SlotTolerance#DpiSlotsDetector",&params.slotTolerance,params.slotTolerance);
config.GetParameter("SlotChannel#DpiSlotsDetector",&params.slotChannel,params.slotChannel);
	config.GetParameter("SlotMinWidth#DpiSlotsDetector",&params.SlotMinWidth,params.SlotMinWidth);



    *ok = true;
    return params;
}

QList<cv::Rect> DpiSlotsDetectorV2::detect()
{
    DSI_LOG_3(QString("%1 - Starting slot detection on %2.").arg(this->metaObject()->className()).arg(mMeasurementName));

    cv::Rect zone;
    cv::Mat cornerMatrix(mData.rows,mData.cols,CV_8U);
    if (!DpiFindCorner::getRegion(mData,zone,mParams.mRminCorner,mParams.mRmaxCorner,mParams.mZminCorner,mParams.mZmaxCorner))
    {
        DSI_LOG_WARNING(TR("%1 - Not valid region found in data").arg(this->metaObject()->className()));
        return QList<cv::Rect>();

    }

    DpiFindCorner findcorner(this->mMeasurementName,mData,zone,mParams.mGradMinValue,mParams.mGradMaxValue);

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

	ok = this->candidatesSelection(channels[mParams.slotChannel], contour, firstSlot, -5, mParams.diffPixelOffset); //TODO poner como parámetro
    if(!ok)
    {
        return QList<cv::Rect>();
    }


	ok = this->candidatesSelection(channels[mParams.slotChannel], contour, secondSlot, mParams.slotVerticalOffset, mParams.diffPixelOffset2);
    if(!ok)
    {
        return QList<cv::Rect>();
    }
    for (auto slotdown:firstSlot)
    {
        for(auto slotsup:secondSlot)
        {
			if(slotdown.y>slotsup.y-mParams.slotTolerance && slotdown.y<slotsup.y+mParams.slotTolerance)
            {
				if((slotdown.y+slotdown.height)>((slotsup.y+slotsup.height)-mParams.slotTolerance) && (slotdown.y+slotdown.height)<((slotsup.height+slotsup.y)+mParams.slotTolerance))
				{
					int slotBeginning = std::max(0, std::min(slotsup.y,slotdown.y)-mParams.slotClearance);
					int slotEnd =std::min(std::max(slotsup.y+slotsup.height,slotdown.y+slotdown.height)+mParams.slotClearance,mData.rows);
					int slotHeight = slotEnd-slotBeginning;
					cv::Rect slotFound(0,slotBeginning,mData.cols,slotHeight);
					foundSlots.append(slotFound);
				}
            }
        }
    }

    // ++

    for(cv::Rect slot : foundSlots)
    {
        DSI_LOG_3(TR("%1 - Found slot  width  x: %2 y:%3 width: %4 height: %5")
                  .arg(this->metaObject()->className()).arg(slot.x).arg(slot.y).arg(slot.width).arg(slot.height));
    }
	// recortar el rebaje correctamente (hacer funcion)
	if(mParams.cropSlot)
	{
		QList<cv::Rect> foundSlotsCropped = cropSlot(foundSlots);

		for(cv::Rect slot : foundSlotsCropped)
		{
			DSI_LOG_1(TR("%1 - Found slot  width  x: %2 y:%3 width: %4 height: %5")
					  .arg(this->metaObject()->className()).arg(slot.x).arg(slot.y).arg(slot.width).arg(slot.height));
		}
		return foundSlotsCropped;
	}
	else
		return  foundSlots;

}

bool DpiSlotsDetectorV2::candidatesSelection(cv::Mat channelR, QVector<int> contour, QList<cv::Rect> &foundSlots, int verticalOffset, int pixelOffset)
{
    QList<float> radius;
    QList<float> radiusOffset;
	QList<double> diff;
	QList<float> diffMean;

    QList<int> candidates;
	qreal sumDiff=0;
    for(int i = 0; i < contour.count(); i++)
    {
        qreal r = channelR.at<double>(i,contour[i]+verticalOffset); // para la primera mitad del slot el vertical offset sera 0, pero para la seg
		qreal sumR1 = 0;
		qreal sumR2 = 0;
		int nPoints = 10;
		for (int point = contour[i]+verticalOffset; point<contour[i]+verticalOffset+nPoints;point++)
		{
			qreal r = channelR.at<double>(i,point); // para la primera mitad del slot el vertical offset sera 0, pero para la seg
			sumR1+=r;
			qreal r2 = channelR.at<double>(i,std::max(0,point+pixelOffset));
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
	QVector<double> diffVector = diff.toVector();
	double medianDiff = Median(diffVector.data(),diffVector.length());
	for(auto dp:diff)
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
			int minx = std::max(0, p.x());// - mParams.slotClearance);
			int maxx = std::min(mData.rows+500,p.y());// + mParams.slotClearance);//80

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
QList<cv::Rect> DpiSlotsDetectorV2::cropSlot(QList<cv::Rect> foundSlots)
{
	QList<cv::Rect> foundSlotsCropped;
	cv::Rect zone;
	for(cv::Rect slot : foundSlots)
	{
		if (!DpiFindCorner::getRegion(mData(slot),zone,141,mParams.mRmaxCorner,mParams.zMinSlot,mParams.zMinSlot))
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
		cv::Rect slotCropped(slot.x,std::max(slot.y-mParams.slotClearance,0),maxSlotValue-slot.x+20,std::min(slot.height+2*mParams.slotClearance,mData.rows));
		foundSlotsCropped.append(slotCropped);
	}
	return foundSlotsCropped;
}

