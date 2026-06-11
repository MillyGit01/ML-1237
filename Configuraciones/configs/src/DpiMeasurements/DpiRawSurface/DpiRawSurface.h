#ifndef DPIRAWSURFACEMEASUREMENT_H
#define DPIRAWSURFACEMEASUREMENT_H

#include "DpiRawSurface_global.h"
#include <SmMachine/Measurement/Measurement.h>

extern "C"  { void* NewMeasurement(); }

class DPIRAWSURFACE_EXPORT DpiRawSurface : public Sm::Measurement
{
        Q_OBJECT

        qreal mRmin = 0;
        qreal mRmax = 100000;
        qreal mZmin = -100000;
        qreal mZmax =  100000;

    public:
        DpiRawSurface(QString name = QString());
        virtual ~DpiRawSurface() { }

    private:
       void calculate() override;
       void loadOptions();
};



#endif // DPIRAWSURFACEMEASUREMENT_H
