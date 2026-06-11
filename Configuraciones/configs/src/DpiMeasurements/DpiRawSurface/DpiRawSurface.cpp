#include "DpiRawSurface.h"
// Qt
#include <QElapsedTimer>
// CommonLibs
#include <02-AuxFunctions/HampelFilter.h>
#include <02-AuxFunctions/SavGolayFilter.h>
#include <02-AuxFunctions/MedianFilter1D.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <15-Camera/ReadWriteMatRaw.h>
// Project
#include <DpiCommon/DpiCommon.h>
#include <DpiCommon/DpiPoreDetector.h>
#include <DpiCommon/Defines.h>


void* NewMeasurement()
{
    DpiRawSurface * m = new DpiRawSurface();
    return dynamic_cast<void*>(m);
}

DpiRawSurface::DpiRawSurface(QString name)
    : Measurement(name,DISK_PORE_INSPECTION_RAW_SURFACE)
{

}

void DpiRawSurface::calculate()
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
    if(DpiCommon::GetSectionFromAtScanCylGross(scan->img(),grossData,mRmin - 2, mRmax + 2, true)==QPoint(-1,-1))
        return calculatesNoOk();

    cv::Mat  precciseData;
    if(DpiCommon::GetSectionFromAtScanCylPrecise(grossData,precciseData,mRmin, mRmax, mZmin,mZmax,true)==QPoint(-1,1))
        return calculatesNoOk();


    //Sacamos los canales de la imagen
    vector<cv::Mat> channels;
    cv::split(precciseData,channels);

    int profilesCount = precciseData.rows;
    int profileWidth = precciseData.cols;

    // Aplicamos un filtro inicial hampel agresivo y de ventana pequela para eliminar posibles reflejos
	HampelFilter hampelfilter(20,10); 	//TODO: Cargar por parámetro
    cv::Mat outHampel(precciseData.rows,precciseData.cols,CV_64F);
    el.start();

    DSI_LOG_1_IF(this->fDebug,TR("%1 - Measurement: %2. Starting Hamppel calculates").arg(this->metaObject()->className()).arg(this->debugPath()));

    for (int i = 0; i < channels[3].rows; i++)
    {
        hampelfilter.Apply((const double*)channels[3].ptr(i),channels[3].cols,(double*)outHampel.ptr(i));
    }


    // Preparamos la imagen para el filtro golay circunferencial evitando así el efecto borde
    cv::Mat zs(outHampel.rows + 1000,outHampel.cols,CV_64FC1);
    cv::Mat pre, post;
    pre  =  outHampel(cv::Rect(0,outHampel.rows - 500,outHampel.cols,500));
    post =  outHampel(cv::Rect(0,0,outHampel.cols,500));
    pre.copyTo(zs(cv::Rect(0,0,outHampel.cols,500)));
    outHampel.copyTo(zs(cv::Rect(0,500,outHampel.cols,outHampel.rows)));
    post.copyTo(zs(cv::Rect(0,outHampel.rows + 500,outHampel.cols,500)));


    // Transponemos la imagen para aplicar el filtro circunferencialmente (en el futuro eliminar la excentricidad  un paso antes)
    cv::transpose(zs,zs);
	cv::Mat outGolay(zs.rows,zs.cols,CV_64FC1);

	SavGolayFilter<double> golay(51,1); 	//TODO: Cargar por parámetro
    for (int i = 0; i < zs.rows; i++)
    {
        golay.Apply((const double*)zs.ptr(i),zs.cols,(double*)outGolay.ptr(i));
    }

    // Threshold y binarización
    cv::Mat diff = zs - outGolay;
    cv::Mat diffbin;
	diffbin = (abs(diff) > 100) & 0x01; //TODO: Cargar por parámetro

    if(this->fDebug)
    {
        ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("outgolay.raw"),'w',outGolay);
        ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("diff.raw"),'w',diff);
        ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("diffbin.raw"),'w',diffbin);
    }

    // Volvemos la imagen a su formato original
    cv::transpose(diffbin,diffbin);
    diffbin = diffbin(cv::Rect(0,500,precciseData.cols,precciseData.rows));




	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_CROSS,cv::Size(5,5)); //NOTE: Estudiar su uso en pista
    cv::morphologyEx(diffbin,diffbin,cv::MORPH_CLOSE,kernel);


    // Se desenvuelve el radio para poder pasárselo al algoritmo de busqueda de poros.
    double radius = MedianFilter1D::Median(channels[RADIUS].ptr<double>(0),profilesCount*profileWidth);
    cv::Mat unwrapped(precciseData.rows,precciseData.cols,CV_64FC1);
    double arcLength = 0;
    for(int r = 0; r < profilesCount; r++)
    {
        double* ptrUnwrapped = unwrapped.ptr<double>(r);
        // double* ptrRadius = unwrapped.ptr<double>(r);     // Debería funcionar mejor en base a cada uno de los radios.
        arcLength = 2 * M_PI * double(r)  / profilesCount * radius;
        for(int c = 0; c <  profileWidth; c++)
        {
            ptrUnwrapped[c] = arcLength;
        }
    }

	// Se recorta un poco la imagen por los bordes para eliminar artefactos. Estudiar por que aparecen.
	int cropSize = unwrapped.cols * 0.15; //TODO cargar como parametro
	cv::Rect crop(cropSize,0,unwrapped.cols - (cropSize * 2.8),unwrapped.rows);

    DpiPoreDetector poreDetector(mName,unwrapped(crop), channels[0](crop),channels[2](crop), channels[3](crop));

    if(this->fDebug)
    {
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("hori.raw"),'w',unwrapped(crop).clone());
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("verti.raw"),'w',channels[2](crop).clone());
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("depth.raw"),'w',channels[0](crop).clone());
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("valids.raw"),'w',channels[3](crop).clone());
    }

    DpiPore::Criterion poreCriterion;

    poreCriterion.maxDiameter = 2;
    poreCriterion.maxDepth= 0.8;
    poreCriterion.nebulaThreshold= 0.2;
    poreCriterion.orangeThreshold= 0.5;
    poreCriterion.redThreshold= 1;

    DpiPoreDetector::Params params;

	params.detectionLimit_mm = 0.05;
    // Detection parameters
    params.invertedDepth = false;
    params.depth_ratio = 1.5;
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

    poreDetector.setFilteredData(diffbin(crop));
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

void DpiRawSurface::loadOptions()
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

