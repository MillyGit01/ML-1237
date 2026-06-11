#ifndef DPIHORIZONTALMEASUREMENT_H
#define DPIHORIZONTALMEASUREMENT_H

#include "DpiHorizontalSurface_global.h"
#include <SmMachine/Machine/Measurement.h>

extern "C"  { void* NewMeasurement(); }

class DPIHORIZONTALSURFACE_EXPORT DpiHorizontalSurface : public Sm::Measurement
{
        Q_OBJECT

        qreal mRmin = 0;
        qreal mRmax = 100000;
        qreal mZmin = -100000;
        qreal mZmax =  100000;
        int mHolesExpected = 0;
        QString mDpiPoreDetectorConfig;
		QString mDpiHoleDetectorConfig;
		bool mCalculateNebula = false;

        QStringList mResultsTemp;
        MeasurementResult mResultTemp;

    public:
        DpiHorizontalSurface(QString name = QString());
        virtual ~DpiHorizontalSurface() { }

    private:
        virtual void evaluateResult() override;							// Sobrecargar en caso de querer evaluar la medida en base a otros criterios (Poros)
        virtual bool createXmlResultTag() override;
        void calculate() override;
        void loadOptions();
};



#endif // DPIHORIZONTALMEASUREMENT_H
