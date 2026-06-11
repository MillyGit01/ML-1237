#include "DpiEccentricityCalculator.h"
#include <03-DSIplusUtil/LogCompose.h>

#include "../DpiCommon/DpiCommon.h"
#include "../DpiCommon/DpiPoreDetector.h"
#include "DpiCommon/DpiFindCorner.h"
#include "02-AuxFunctions/HampelFilter.h"

#include <QElapsedTimer>

#define OPTION_RMIN     "rmin"
#define OPTION_RMAX     "rmax"
#define OPTION_ZMIN     "zmin"
#define OPTION_ZMAX     "zmax"
#define OPTION_ROUGHNESS "roughness"
#define OPTION_MAX_ECCENTRICITY "max_eccentricity"


#define DISK_PORE_INSPECTION_ECCENTRICITY_CALCULATOR "DpiEccentricityCalculator"

void* NewMeasurement()
{
	DpiEccentricityCalculator * m = new DpiEccentricityCalculator();
    return dynamic_cast<void*>(m);
}

DpiEccentricityCalculator::DpiEccentricityCalculator(QString name)
	: Measurement(name,DISK_PORE_INSPECTION_ECCENTRICITY_CALCULATOR)
{

}

void DpiEccentricityCalculator::calculate()
{
    QElapsedTimer el;
    el.start();
	this->setAuxiliary(true);

	DSI_LOG_1(TR("%1 - Starting measurement %2 calculates").arg(this->metaObject()->className()).arg(this->name()));

    loadOptions();


    // Se asegura tener el escaneo correcto
	if(this->requiredEntities().count() != this->entities().count())
    {
        DSI_LOG_WARNING(TR("%1 - Not enought scans in %2.").arg(this->metaObject()->className()).arg(name()));
		return calculatesOk();
    }


	SensorScanPtr scan = this->entities().first()->scans().first();

    if(scan->outputType() != DSIscanConcurrent::CILYNDRICAL)
    {
        DSI_LOG_WARNING(TR("%1 - Scan coordinates are not cilyndricals in scan").arg(this->metaObject()->className()).arg(scan->name()));
		return calculatesOk();
    }

	cv::Mat  data;
	data=scan->img().clone();
	// Nos quedamos con la sección de la imagen que nos intereasa en base a radio y z
	cv::Rect zone;
	DpiFindCorner::getRegion(data,zone,mRmin,mRmax,mZmin,mZmax);
	std::vector<cv::Mat> channelsOut;
	cv::split(data,channelsOut);
	cv::Mat horizontal(data.rows,data.cols,CV_64F);
	horizontal=channelsOut[mChannel];
	//suavizamos la arista
	HampelFilter hampel(int(data.rows/50),1.5); //PARAMETRICOOOO
	int col = int((2*zone.x+zone.width)/2);
	cv::Mat profile = horizontal.col(col);

	cv::transpose(profile,profile);
	QVector<double> hampelVector(horizontal(zone).rows,1);
	hampel.Apply(profile.ptr<double>(),profile.rows*profile.cols,hampelVector.data());
	//calculamos la excentricidad en el punto medio de la region:
	double eccentricity = (*std::max_element(hampelVector.constBegin(),hampelVector.constEnd())-*std::min_element(hampelVector.constBegin(),hampelVector.constEnd())) - mRoughness;
	if(eccentricity>mMaxValueAllowed)
	{
		mEccentricity = eccentricity;
		mResultsTemp.append(generateXml(this->name()));
		DSI_LOG_WARNING(TR("%1 - High eccentricity value (%2mm) ").arg(metaObject()->className()).arg(eccentricity));
	}
	else
		DSI_LOG_1(TR("%1 - Eccentricity value in range (%2mm). Calculated in %3 ms").arg(metaObject()->className()).arg(eccentricity).arg(el.elapsed()));



    return calculatesOk();
}

void DpiEccentricityCalculator::loadOptions()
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
	mRoughness = loadDoubleOption(OPTION_ROUGHNESS,"0.05");
	mMaxValueAllowed = loadDoubleOption(OPTION_MAX_ECCENTRICITY,"0.4");
}

QString DpiEccentricityCalculator::generateXml(QString measurement)
{
	QString tag = QString("<Defect type =\"Eccentricty\" zone =\"%1\"  diameter=\"%3\" depth=\"-\" limitcontrol=\"%2\"/>" );
	tag = tag.arg(measurement).arg("true").arg(mEccentricity);
	return tag;
}
