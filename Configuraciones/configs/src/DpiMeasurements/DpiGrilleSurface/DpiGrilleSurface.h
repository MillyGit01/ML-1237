#ifndef DPIGRILLESURFACEMEASUREMENT_H
#define DPIGRILLESURFACEMEASUREMENT_H

#include "DpiGrilleSurface_global.h"
#include <SmMachine/Measurement/Measurement.h>

extern "C"  { void* NewMeasurement(); }

class DPIGRILLERSURFACE_EXPORT DpiGrilleSurface : public Sm::Measurement
{
        Q_OBJECT

        qreal mRmin = 0;
        qreal mRmax = 100000;
        qreal mZmin = -100000;
        qreal mZmax =  100000;

    public:
        DpiGrilleSurface(QString name = QString());
        virtual ~DpiGrilleSurface() { }

    private:
       void calculate() override;
       void loadOptions();
};



#endif // DPIGRILLESURFACEMEASUREMENT_H
