#include "DpiHorizontalSurface.h"
#include <03-DSIplusUtil/LogCompose.h>

#include "../DpiCommon/DpiCommon.h"
#include "../DpiCommon/DpiPoreDetector.h"
#include "../DpiCommon/DpiHoleDetectorV2.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <QElapsedTimer>
#include "DpiCommon/Defines.h"

void* NewMeasurement()
{
	DpiHorizontalSurface * m = new DpiHorizontalSurface();
	return dynamic_cast<void*>(m);
}

DpiHorizontalSurface::DpiHorizontalSurface(QString name)
	: Measurement(name,DISK_PORE_INSPECTION_HORIZONTAL_SURFACE)
{

}

void DpiHorizontalSurface::evaluateResult()
{
    mResult = mResultTemp;
}

bool DpiHorizontalSurface::createXmlResultTag()
{
    mResults = mResultsTemp;
    return true;
}

void DpiHorizontalSurface::calculate()
{
    QElapsedTimer el;
    el.start();

    DSI_LOG_1_IF(isDebugEnable(),TR("%1 - Starting measurement %2 calculates").arg(this->metaObject()->className()).arg(this->name()));

	loadOptions();

    mResultTemp = MEAS_CORRECT;

    SensorScanPtr scan = this->entities().first()->scans().first();

	if(scan->outputType() != DSIscanConcurrent::CILYNDRICAL)
	{
		DSI_LOG_WARNING(TR("%1 - Scan coordinates are not cilyndricals in scan").arg(this->metaObject()->className()).arg(scan->name()));
		return calculatesNoOk();
	}

	// Nos quedamos con la sección de la imagen que nos intereasa en base a radio y z
	cv::Mat grossData;
	if(DpiCommon::GetSectionFromAtScanCylGross(scan->img(),grossData,mRmin - 2, mRmax + 2, true)==QPoint(-1,-1))
		return calculatesNoOk();

	cv::Mat  precciseData;
	if(DpiCommon::GetSectionFromAtScanCylPrecise(grossData,precciseData,mRmin, mRmax, mZmin,mZmax)==QPoint(-1,-1))
		return calculatesNoOk();

	// Pasamos la medida a cartesianas
	cv::Mat cart = DpiCommon::cyl2cart(precciseData);

	//Sacamos los canales de la imagen
	std::vector<cv::Mat> channels;
	cv::split(cart,channels);


    DpiPoreDetector poreDetector(name(),channels[0], channels[1],channels[2], channels[3]);

	if(!poreDetector.loadFromXml(mDpiPoreDetectorConfig))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR("Impossible load DpiPoreDetectorConfig from: ") << mDpiPoreDetectorConfig);
		return calculatesNoOk();
	}

	// Debug parameters
    poreDetector.enableDebug(this->isDebugEnable());
	poreDetector.setDebugPath(this->debugPath());

	if(mHolesExpected > 0)
	{
		//TODO seleccionar algoritmo de deteccion de agujeros por XML
        DpiHoleDetectorV2 holeDetector(name(),channels[3].clone());
        holeDetector.enableDebug(this->isDebugEnable());
		holeDetector.setDebugPath(this->debugPath());
		holeDetector.loadFromXml(mDpiHoleDetectorConfig);
		holeDetector.detect();
		if(holeDetector.foundHoles() != mHolesExpected)
		{
            DSI_LOG_3(TR("%1 -  Measurement %2 holes found (%3) and expected (%4) mismatched.").arg(this->metaObject()->className()).arg(this->name()).arg(holeDetector.foundHoles()).arg(mHolesExpected));

			QString tag = QString("<Defect type =\"Holes\" zone =\"%1\"  holes=\"%2\" diameter=\"-\" depth=\"-\"/> " );
			tag = tag.arg(this->name()).arg(holeDetector.foundHoles());
            mResultsTemp.append(tag);
			//mResult = MEAS_HIGH;
		}
		poreDetector.setMask(holeDetector.finalImg());
	}

	poreDetector.detect();


    if(this->isDebugEnable())
	{
        DSI_LOG_3(TR("%1 -  Measurement %2 results:").arg(this->metaObject()->className()).arg(this->name()));
		for(auto r : poreDetector.getRedResults())
            DSI_LOG_3(r);

		for(auto r : poreDetector.getOrangeResults())
            DSI_LOG_3(r);
	}

    DSI_LOG_3(TR("%1 -  Measurement %2 calculates finished (%3 ms)").arg(this->metaObject()->className()).arg(this->name()).arg(el.elapsed()));
    DSI_LOG_3(TR("%1 -  Measurement %2 result : %3").arg(this->metaObject()->className()).arg(this->name()).arg((poreDetector.getRedResults().count()) ? "NO OK" : "OK"));

    mResultsTemp.append(poreDetector.getRedResults());
	if(mCalculateNebula)
        mResultsTemp.append(poreDetector.getNebulaResults());
    if(mResultsTemp.count())
        mResultTemp = MEAS_HIGH;
    mResultsTemp.append(poreDetector.getOrangeResults());
	calculatesOk();
}

void DpiHorizontalSurface::loadOptions()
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
	mHolesExpected = loadDoubleOption(OPTION_HOLES,"0");
	mDpiPoreDetectorConfig = this->option(OPTION_PORE_CONF);
	mDpiHoleDetectorConfig = this->option(OPTION_HOLE_CONF);
    //mDpiPoreDetectorConfig = this->option(OPTION_Z_CORRECTION_CONF);
}


