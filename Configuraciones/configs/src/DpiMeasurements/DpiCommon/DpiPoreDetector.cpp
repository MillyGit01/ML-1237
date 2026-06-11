#include "DpiPoreDetector.h"
#include "Blobs.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <061-GeomMaths/QPlane3D.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <02-AuxFunctions/HampelFilterVariant.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <QElapsedTimer>
#include <QThread>
#include <QVector2D>
#include <DpiPoreGrouper.h>
#include "Defines.h"

DpiPoreDetector::DpiPoreDetector(QString name, const cv::Mat hcoord, const cv::Mat vcoord, const cv::Mat dcoord, const cv::Mat scoord)
    :  mName(name), mHorizontalCoord(hcoord), mVerticalCoord(vcoord), mDepthCoord(dcoord),mSensorCoord(scoord)
{

}

void DpiPoreDetector::detect(bool filter)
{
    QElapsedTimer el;
    el.start();
    filterDataExec(!filter);
    QThread::msleep(10);
    searchPoresExec();
    QThread::msleep(10);
	if(mParams.mCalculateNebula)
		  searchNebulaExec();
    DSI_LOG_1_IF(mParams.debug,TR("%1 - Measurement: %2. Detection total time: %3 ms.").arg(this->metaObject()->className()).arg(mName).arg(el.elapsed()));
}

bool DpiPoreDetector::loadFromXml(QString xmlPath)
{
    CProcesaConfiguracionXml config;
    if(config.LoadFile(xmlPath))
    {
        DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml from ") <<xmlPath);
        return false;
    }

    QString ok;
	config.GetParameter("DetectionLimit_mm#DpiPoreDetector",&mParams.detectionLimit_mm,0.07);
    config.GetParameter("InvertDepth#DpiPoreDetector",&ok);
    config.GetParameter("DepthFactor#DpiPoreDetector",&mParams.depth_ratio,1);
    config.GetParameter("DiameterFactor#DpiPoreDetector",&mParams.diameter_ratio,1);
    config.GetParameter("DepthOffset#DpiPoreDetector",&mParams.depth_offset,0);
    config.GetParameter("DiameterOffset#DpiPoreDetector",&mParams.diameter_offset,0);
	config.GetParameter("MaxInertia#DpiPoreDetector",&mParams.maxInertia,mParams.maxInertia);
    config.GetParameter("InvertDepth#DpiPoreDetector",&ok);
	mParams.invertedDepth = ok.compare("true",Qt::CaseInsensitive) == 0;
	config.GetParameter("FilterHampelWindow#DpiPoreDetector",&mParams.filter_hampelWindow,150);
    config.GetParameter("FilterHampelSigma#DpiPoreDetector",&mParams.filter_hampelSigma,3);
    config.GetParameter("FilterClosingRatio#DpiPoreDetector",&mParams.filter_closingRatio,5);
    config.GetParameter("FilterCropSize#DpiPoreDetector",&mParams.filter_crop_size,0);
	config.GetParameter("FilterMinWidth_mm#DpiPoreDetector",&mParams.filter_min_width,mParams.filter_min_width);
	config.GetParameter("FilterMinHeight_mm#DpiPoreDetector",&mParams.filter_min_height,mParams.filter_min_height);
    config.GetParameter("DetectionMinBlobSize#DpiPoreDetector",&mParams.detection_minBlobSize,5);
    config.GetParameter("DetectionMaxBlobSize#DpiPoreDetector",&mParams.detection_maxBlobSize,40000);
    config.GetParameter("DetectionPlanePixelOffset#DpiPoreDetector",&mParams.detection_planeRegionPixelOffset,5);
    config.GetParameter("DetectionPlaneAlgorithmType#DpiPoreDetector",&mParams.detection_planeAlgorithm);
	config.GetParameter("DoubleHampel#DpiPoreDetector",&mParams.doubleHampel,0);

	config.GetParameter("xmax#DpiPoreDetector",&mParams.xmax,0);
	config.GetParameter("xmin#DpiPoreDetector",&mParams.xmin,0);
	config.GetParameter("ymax#DpiPoreDetector",&mParams.ymax,0);
	config.GetParameter("ymin#DpiPoreDetector",&mParams.ymin,0);
	config.GetParameter("zmax#DpiPoreDetector",&mParams.zmax,100);
	config.GetParameter("zmin#DpiPoreDetector",&mParams.zmin,-100);


    if(mParams.detection_planeAlgorithm.isEmpty())
        mParams.detection_planeAlgorithm = "DirectSVD";

    config.GetParameter("DetectionPlaneIterations#DpiPoreDetector",&mParams.detection_planeIterations,3);
    config.GetParameter("DetectionPlaneDistanceTimes#DpiPoreDetector",&mParams.detection_planeDistanceTimes,2);
    config.GetParameter("MaxDiameter#PoreCriterion#DpiPoreDetector",&mParams.poreCriterion.maxDiameter,2);
    config.GetParameter("MaxDepth#PoreCriterion#DpiPoreDetector",&mParams.poreCriterion.maxDepth,0.5);
    config.GetParameter("RedThreshold#PoreCriterion#DpiPoreDetector",&mParams.poreCriterion.redThreshold,1);
    config.GetParameter("OrangeThreshold#PoreCriterion#DpiPoreDetector",&mParams.poreCriterion.orangeThreshold,0.5);
    config.GetParameter("NebulaThreshold#PoreCriterion#DpiPoreDetector",&mParams.poreCriterion.nebulaThreshold,0.2);

    return true;

}

QStringList DpiPoreDetector::getRedResults()
{
    QStringList results;
    for(auto pore : mRedDefects)
    {
        results.append(pore.generateXml(this->mName));
    }
    return results;
}

QStringList DpiPoreDetector::getOrangeResults()
{
    QStringList results;
    for(auto pore : mOrangeDefects)
    {
        results.append(pore.generateXml(this->mName));
    }
	return results;
}

QStringList DpiPoreDetector::getNebulaResults()
{
	QStringList results;
	for(auto nebulosa : mNebulaPores)
	{
		 results.append(nebulosa.generateXml(this->mName));
	}
	return results;
}

//GET NEBULA RESULTS
void DpiPoreDetector::searchPoresExec()
{
    QElapsedTimer el;
    el.start();

    DSI_LOG_1_IF(mParams.debug,TR("%1 - Measurement: %2. Starting the searching of blobs").arg(this->metaObject()->className()).arg(mName));

    cv::Mat filteredData = mFilteredData(mROI);

    Blobs  detectedPores(filteredData,mParams.detection_minBlobSize,mParams.detection_maxBlobSize);
    detectedPores.setValidCoords(mValidCoords(mROI));
	detectedPores.setFilterValidPoints(true);
    int blobCount = detectedPores.GetNBlobs();
	detectedPores.setRange(0,0,0,0,mParams.zmax,mParams.zmin);
    if(mParams.debug && DEBUG_FULL)
	{
			ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("profundidad_.raw"),'w',mDepthCoord(mROI).clone());
			ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("radio.raw"),'w',mHorizontalCoord(mROI).clone());
			ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("vertical.raw"),'w',mVerticalCoord(mROI).clone());
			ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("filteredData.raw"),'w',mFilteredData.clone());

			ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("bruto.raw"),'w',mSensorCoord(mROI).clone());
			ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("/blobImage.raw"),'w',detectedPores.GetBlobImage());
	}

    for (int bIt = 0; bIt < blobCount; bIt++)
    {
        std::vector<cv::Point> points = detectedPores.GetBlobPoints(bIt);


        // Relaja los cálculos cada 25 iteraciones
        if(bIt >= 25 && (bIt % 25) == 0)
            QThread::usleep(10);

        DpiPore pore(bIt+1,mParams.poreCriterion);
        pore.setDepthOffset(mParams.depth_offset);
		pore.setDiameterOffset(mParams.diameter_offset);

		auto blobDescription = detectedPores.GetBlobStats<double>(bIt,mDepthCoord(mROI));


        pore.setBlobPoints(detectedPores.GetBlobPoints(bIt));
	   // pore.setBlobRect(cv::Rect(blobDescription.minx,blobDescription.miny,blobDescription.maxx-blobDescription.minx,blobDescription.maxy-blobDescription.miny));
		if(blobDescription.maxx<blobDescription.minx || blobDescription.maxy<blobDescription.miny )
			continue;
		double xHorMax = mHorizontalCoord(mROI).at<double>(blobDescription.maxx_y,blobDescription.maxx);
		double yHorMax = mVerticalCoord(mROI).at<double>(blobDescription.maxx_y,blobDescription.maxx);

		double xHorMin = mHorizontalCoord(mROI).at<double>(blobDescription.minx_y,blobDescription.minx);
		double yHorMin = mVerticalCoord(mROI).at<double>(blobDescription.minx_y,blobDescription.minx);

		double yVertMin = mVerticalCoord(mROI).at<double>(blobDescription.miny,blobDescription.miny_x);
		double xVertMin = mHorizontalCoord(mROI).at<double>(blobDescription.miny,blobDescription.miny_x);

		double yVertMax = mVerticalCoord(mROI).at<double>(blobDescription.maxy,blobDescription.maxy_x);
		double xVertMax = mHorizontalCoord(mROI).at<double>(blobDescription.maxy,blobDescription.maxy_x);


		double width = sqrt((xHorMax-xHorMin)*(xHorMax-xHorMin)+(yHorMax-yHorMin)*(yHorMax-yHorMin));
		double height =  sqrt((xVertMax-xVertMin)*(xVertMax-xVertMin)+(yVertMax-yVertMin)*(yVertMax-yVertMin));

        // NEW DANI - 2020.06.23. No se calcula el diámetro a menos que cumpla un mínimo de ancho en las dos direcciones.
		if(width < mParams.filter_min_width || height < mParams.filter_min_height)
			continue;

        // NEW DANI - 2020.06.23. Además se busca que al menos el defecto tenga una inerce de 1 a 10.
        double inertia = height / width;

		if(!(inertia < mParams.maxInertia && inertia > 1/mParams.maxInertia))
		{
			//DSI_LOG_1(TR("%1 - Measurement: %2. Pore descarted inertia:%3").arg(this->metaObject()->className()).arg(mName).arg(inertia));

		}
		//chapuza de momento
		auto diameter = sqrt(width * width + height * height) * mParams.diameter_ratio;
		//if(diameter>10*expDiameter)
			//continue;
		// inercia en pixeles:
		qreal xdistance = blobDescription.maxx-blobDescription.minx;
		qreal ydistance = blobDescription.maxy-blobDescription.miny;
		qreal pInertia = xdistance/ydistance;
		if(!(pInertia < mParams.maxInertia && pInertia >1/mParams.maxInertia))
			continue;
		pore.setDiameter(diameter);



        if(pore.diameterClasification() < DpiPore::ORANGE)        // Si el defecto en díametro es más pequeño que lo estipulado como naranaja no hace falta mirar la profundidad
        {
			if(!(pore.diameterClasification() == DpiPore::NEBULA))    // Si no sirve para el estudio de tipo nebula se descarta
            {
				 mGreenPores.append(pore);
				continue;
            }
        }

        // Pillamos una region mayor a la detectada para asegurar puntos buenos
        int sectionXori = std::max(int(blobDescription.minx - mParams.detection_planeRegionPixelOffset),0);
        int sectionYori = std::max(int(blobDescription.miny - mParams.detection_planeRegionPixelOffset),0);
        int sectionXend = std::min(int(blobDescription.maxx + mParams.detection_planeRegionPixelOffset),filteredData.cols);
        int sectionYend = std::min(int(blobDescription.maxy + mParams.detection_planeRegionPixelOffset),filteredData.rows);

        pore.setPlaneRect(cv::Rect(sectionXori,sectionYori, sectionXend - sectionXori, sectionYend - sectionYori));

        double depth =  calculatePoreDepthPlane(pore);
		if (pore.nOrangePoints()<2)
			continue;
		pore.setDepth(depth * mParams.depth_ratio + mParams.depth_offset);

		//DSI_LOG_1_IF(mParams.debug,TR("CANDIDATO EN X: %1 Y: %2 profundidad: %3 diametro: %4" ).arg(blobDescription.cdm.x()).arg(blobDescription.cdm.y()).arg(pore.depth()).arg(pore.diameter()));
        DpiPore::Clasification poreClasification = pore.poreClasification();
        if(poreClasification == DpiPore::RED)
        {
            DSI_LOG_1_IF(mParams.debug,TR("%1 - Measurement: %2. Red defect found with radius: %3 mm and depth: %4 mm")
                         .arg(this->metaObject()->className()).arg(mName).arg(pore.diameter()).arg(pore.depth()));
            mRedDefects.append(pore);
        }
        else if(poreClasification == DpiPore::ORANGE)
        {
			double cogx = mHorizontalCoord(mROI).at<double>(int(blobDescription.cdm.y()),int(blobDescription.cdm.x()));
			double cogy = mVerticalCoord(mROI).at<double>(int(blobDescription.cdm.y()),int(blobDescription.cdm.x()));
			pore.setCenterOfGravity(QPointF(cogx,cogy));
            mOrangeDefects.append(pore);
        }
        else if(poreClasification == DpiPore::GREEN)
        {
            mGreenPores.append(pore);
            continue;
        }
		double cogx = mHorizontalCoord(mROI).at<double>(int(blobDescription.cdm.y()),int(blobDescription.cdm.x()));
		double cogy = mVerticalCoord(mROI).at<double>(int(blobDescription.cdm.y()),int(blobDescription.cdm.x()));
		pore.setCenterOfGravity(QPointF(cogx,cogy));
        mNebulaCandidates.append(pore);
    }

    if(mParams.debug) // Este lo queremos siempre si el debug está activo
	{
		cv::Mat debugImg(mFilteredData.rows,mFilteredData.cols,CV_8UC3,cv::Scalar(255,255,255));
		for(DpiPore& p : mRedDefects)
			p.drawInImg(debugImg);
		for(DpiPore& p : mOrangeDefects)
			p.drawInImg(debugImg);
        cv::imwrite(QString().append(mParams.debug_filePath).append("detections.jpg").toStdString(),debugImg);
	}

    DSI_LOG_1_IF(mParams.debug,TR("%1 - Measurement: %2. Searching of blobs finished! (%3 ms). Reds: %4 - Oranges: %5")
                 .arg(this->metaObject()->className()).arg(mName).arg(el.elapsed()).arg(mRedDefects.count()).arg(mOrangeDefects.count()));

}


void DpiPoreDetector::filterDataExec(bool skip)
{
    QElapsedTimer el;
    cv::Mat data = mDepthCoord;

    mValidCoords = cv::Mat(data.rows,data.cols,CV_8UC1);
	mValidCoords = (mSensorCoord > 10000) & 0x01; //TODO: meter como parámetro

    cv::Size ms = mSensorCoord.size();
    if(!qFuzzyIsNull(mParams.filter_crop_size))
    {
        int cropSize = mSensorCoord.cols * mParams.filter_crop_size * 0.5;
        mROI = cv::Rect(cropSize,0,mSensorCoord.cols - (cropSize * 2),mSensorCoord.rows);
    }
    else
        mROI = cv::Rect(0,0,mSensorCoord.cols,mSensorCoord.rows);


    if(skip)
        return;

    HampelFilterVariant filter(mParams.filter_hampelWindow,mParams.filter_hampelSigma);
    cv::transpose(data,data);
    cv::Mat outHampel(data.rows,data.cols,CV_64F);
    el.start();

    DSI_LOG_1_IF(mParams.debug,TR("%1 - Measurement: %2. Starting Hamppel calculates").arg(this->metaObject()->className()).arg(mParams.debug_filePath));

    for (int i = 0; i < data.rows; i++)
    {
        filter.Apply((const double*)data.ptr(i),data.cols,(double*)outHampel.ptr(i));
    }

    DSI_LOG_1_IF(mParams.debug,TR("%1 - Measurement: %2. Hamppel calculates finished (%3 ms)").arg(this->metaObject()->className()).arg(mName).arg(el.elapsed()));

    // Se buscan los outliers y se filtran en base a la rugosidad del disco
	cv::Mat outliersImg = (data - outHampel);
	if(mParams.invertedDepth)
		outliersImg = -outliersImg;
    cv::transpose(data,data);
    cv::transpose(outliersImg,outliersImg);
    cv::Mat hampelBin(outHampel.rows,outHampel.cols,CV_8UC1);

	hampelBin = (outliersImg < mParams.detectionLimit_mm) & 0x01;   // WARNING: Comprobar si se carga detectionLimit_mm

    cv::Mat kernel = cv::getStructuringElement(cv::MORPH_CROSS,cv::Size(mParams.filter_closingRatio,mParams.filter_closingRatio));
    cv::morphologyEx(hampelBin,mFilteredData,cv::MORPH_CLOSE,kernel);

    //  mFilteredData =  hampelBin;

    if(mMask.ptr())
    {
        cv::Mat src = cv::Mat::zeros(mFilteredData.size(), mFilteredData.type());
        if(mParams.debug && DEBUG_FULL)
            ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("coord_sensor_hampelbin_with_holes.raw"),'w',mFilteredData);

        src.copyTo(mFilteredData,mMask);
    }

    if(mParams.debug && DEBUG_FULL)
    {
        DSI_LOG_1(TR("%1 - Measurement: %2. Saving data selected from scan").arg(this->metaObject()->className()).arg(mName));
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("coord_sensor_in.raw"),'w',data);
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("coord_sensor_hampel.raw"),'w',outHampel);
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("outliersImg.raw"),'w',outliersImg);
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("coord_sensor_hampelbin.raw"),'w',mFilteredData);
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("horizontal.raw"),'w',mHorizontalCoord);
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("vertical.raw"),'w',mVerticalCoord);
		ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("profundidad.raw"),'w',mDepthCoord);
        ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("coord_sensor_hampelbin_cropped.raw"),'w',cv::Mat(mFilteredData,mROI).clone());
    }
}

void DpiPoreDetector::searchNebulaExec()
{
	// Aquí estudiar los candidatos a nebulosa //  mNebulaCandidates;
	DpiPoreGrouper poreGrouper(mName,mNebulaCandidates,mParams.nebulaPoresDistance);
	poreGrouper.groupPores();
	if(poreGrouper.isNebula())
	{
		mNebulaPores = poreGrouper.getNebulae();

	}
    if(mParams.debug && DEBUG_FULL)
	{
		cv::Mat debugImg(mFilteredData.rows,mFilteredData.cols,CV_8UC3,cv::Scalar(255,255,255));
		for(DpiPore& p : mRedDefects)
			p.drawInImg(debugImg);
		for(DpiPore& p : mOrangeDefects)
			p.drawInImg(debugImg);
		for(DpiNebula& p : mNebulaPores)
			p.drawInImg(debugImg);
		cv::imwrite(QString().append(mParams.debug_filePath).append("detectionsNebula.jpg").toStdString(),debugImg);
	}

}


qreal DpiPoreDetector::calculatePoreDepthPlane(DpiPore& pore)
{
    QElapsedTimer el;
    el.start();

    // Se seleccionan los puntos  del blob
    QList<QVector3D> blobPoints;
    blobPoints.reserve(pore.blobPointsCount());

    cv::Mat horizontalROI(mHorizontalCoord,mROI);
    cv::Mat verticalROI(mVerticalCoord,mROI);
    cv::Mat depthROI(mDepthCoord,mROI);
    cv::Mat validsROI(mValidCoords,mROI);


    for(int p = 0;  p < pore.blobPointsCount(); p++ )
    {
        cv::Point pixel = pore.blobPoints().at(p);
        const double& xPtr = horizontalROI.ptr<const double>(pixel.y)[pixel.x];
        const double& yPtr = verticalROI.ptr<const double>(pixel.y)[pixel.x ];
        const double& zPtr = depthROI.ptr<const double>(pixel.y)[pixel.x];
        const uchar& vPtr = validsROI.ptr<const uchar>(pixel.y)[pixel.x];
        if(!vPtr)
            continue;
        qreal x = xPtr;
        qreal y = yPtr;
        qreal z = zPtr;
        blobPoints.insert(p,QVector3D(x,y,z));
    }

    // Se seleccionan los puntos para el plano
    QList<QVector3D> planePoints;
    planePoints.reserve(pore.planeRect().width * pore.planeRect().height);
    int endRow = pore.planeRect().y + pore.planeRect().height;
    int endCol= pore.planeRect().x + pore.planeRect().width;
    for(int r = pore.planeRect().y,  p = 0; r <endRow; r++ )
    {
        const double* xPtr = horizontalROI.ptr<const double>(r);
        const double* yPtr = verticalROI.ptr<const double>(r);
        const double* zPtr = depthROI.ptr<const double>(r);
        const uchar* vPtr = validsROI.ptr<const uchar>(r);
        for(int c = pore.planeRect().x; c < endCol; c++, p++)
        {
            if(!vPtr[c])
                continue;
            qreal x = xPtr[c];
            qreal y = yPtr[c];
            qreal z = zPtr[c];
            planePoints.insert(p,QVector3D(x,y,z));
        }
    }

    if(mParams.debug && DEBUG_FULL)
    {
        SavePoints2File(blobPoints,QString().append(mParams.debug_filePath).append("/blob_%1_blob_points.txt").arg(pore.id()));
        SavePoints2File(planePoints,QString().append(mParams.debug_filePath).append("/blob_%1_all_region_points.txt").arg(pore.id()));
    }
    // Se genera el plano de los puntos
    QPlane3D plane;
    QVector3D centerPlane, normalPlane;
    QList<QVector3D> toFilter = planePoints;
    plane.SetAlgorithm(mParams.detection_planeAlgorithm);
    plane.FromPoints(toFilter,centerPlane,normalPlane,mParams.detection_planeIterations,mParams.detection_planeDistanceTimes);


    if(normalPlane.z() < 0)
        normalPlane *= -1;

    plane.SetNormal(normalPlane);

    // Se calcula la distancia de todos los puntos del blob
    QList<double> distances = plane.DistanceToPointsSigned(blobPoints);
	int nOrangePoints= 0;
	for (auto distance:distances)
	{
		if(abs(distance)>mParams.poreCriterion.orangeThreshold*mParams.poreCriterion.maxDepth)
			nOrangePoints += 1;
	}
	pore.setNumOrangePoints(nOrangePoints);
    // Si el plano es invertido entonces se pilla el máximo de profundidad y se le cambia el signo
    double maxDepth = *std::max_element(distances.begin(),distances.end());
    double minDepth = *std::min_element(distances.begin(),distances.end());
    double depthResult =  mParams.invertedDepth ? -maxDepth : minDepth;

    if(mParams.debug && DEBUG_FULL)
    {
        SavePoints2File(planePoints,QString().append(mParams.debug_filePath).append("/blob_%1_valid_region_points.txt").arg(pore.id()));
        SavePoints2File(toFilter,QString().append(mParams.debug_filePath).append("/blob_%1_plane_points.txt").arg(pore.id()));
        SaveValues2File(distances,QString().append(mParams.debug_filePath).append("/blob_%1_blob_distances.txt").arg(pore.id()),false);
    }

	depthResult -= (mParams.detectionLimit_mm / 2);

    return depthResult; //mm
}


