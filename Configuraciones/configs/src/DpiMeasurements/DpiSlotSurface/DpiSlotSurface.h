#ifndef DPISLOTSURFACE_H
#define DPISLOTSURFACE_H

#include "DpiSlotSurface_global.h"
#include <SmMachine/Measurement/Measurement.h>

extern "C"  { void* NewMeasurement(); }

class DPISLOTSURFACE_EXPORT DpiSlotSurface : public Sm::Measurement
{
        Q_OBJECT

        qreal mRmin = 0;
        qreal mRmax = 100000;
        qreal mZmin = -100000;
        qreal mZmax =  100000;

    public:
        DpiSlotSurface(QString name = QString());
        virtual ~DpiSlotSurface() { }

    private:
       void calculate() override;
       void loadOptions();
};



#endif // DPISLOTSURFACE_H
