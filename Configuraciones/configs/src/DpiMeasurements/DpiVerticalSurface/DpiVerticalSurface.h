#ifndef DPIVERTICALSURFACEMEASUREMENT_H
#define DPIVERTICALSURFACEMEASUREMENT_H

#include "DpiVerticalSurface_global.h"
#include <SmMachine/Measurement/Measurement.h>

extern "C"  { void* NewMeasurement(); }

class DPIVERTICALSURFACE_EXPORT DpiVerticalSurface : public Sm::Measurement
{
        Q_OBJECT

        qreal mRmin = 0;
        qreal mRmax = 100000;
        qreal mZmin = -100000;
        qreal mZmax =  100000;

    public:
        DpiVerticalSurface(QString name = QString());
        virtual ~DpiVerticalSurface() { }

    private:
       void calculate() override;
       void loadOptions();
};



#endif // DPIVERTICALSURFACEMEASUREMENT_H
