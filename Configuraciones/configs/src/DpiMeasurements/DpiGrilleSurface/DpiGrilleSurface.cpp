#include "DpiGrilleSurface.h"
// Qt
#include <QElapsedTimer>
// CommonLibs
#include <03-DSIplusUtil/LogCompose.h>
// Project
#include <DpiCommon/DpiCommon.h>
#include <DpiCommon/DpiPoreDetector.h>
#include <DpiCommon/Defines.h>


void* NewMeasurement()
{
    DpiGrilleSurface * m = new DpiGrilleSurface();
    return dynamic_cast<void*>(m);
}

DpiGrilleSurface::DpiGrilleSurface(QString name)
    : Measurement(name,DISK_PORE_INSPECTION_GRILLE_SURFACE)
{

}

void DpiGrilleSurface::calculate()
{
    QElapsedTimer el;
    el.start();

    DSI_LOG_1_IF(fDebug,TR("%1 - Starting measurement %2 calculates").arg(this->metaObject()->className()).arg(this->mName));

    loadOptions();

    // Se asegura tener el escaneo correcto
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

    // Nos quedamos con la sección de la imagen que nos intereasa en base a radio y z
    cv::Mat grossData;
    if(DpiCommon::GetSectionFromAtScanCylGross(scan->img(),grossData,mRmin - 2, mRmax + 2, true)==QPoint(-1,-1))
        return calculatesNoOk();

    cv::Mat  precciseData;
    if(DpiCommon::GetSectionFromAtScanCylPrecise(grossData,precciseData,mRmin, mRmax, mZmin,mZmax)==QPoint(-1,-1))
        return calculatesNoOk();

    // algoritmo de roseeeeee

    return calculatesOk();
}

void DpiGrilleSurface::loadOptions()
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

