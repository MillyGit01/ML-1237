#ifndef DPISLOTSURFACE_H
#define DPISLOTSURFACE_H

#include "DpiEccentricityCalculator_global.h"
#include <SmMachine/Machine/Measurement.h>

extern "C"  { void* NewMeasurement(); }

class DPIECCENTRICITYCALCULATOR_EXPORT DpiEccentricityCalculator: public Sm::Measurement
{
        Q_OBJECT

        qreal mRmin = 0;
        qreal mRmax = 100000;
        qreal mZmin = -100000;
        qreal mZmax =  100000;
		double mRoughness = 0.05;
		size_t mChannel = 0;
		qreal mMaxValueAllowed = 0.3;
		qreal mEccentricity = 0;

		QStringList mResultsTemp;
		MeasurementResult mResultTemp;
    public:
		DpiEccentricityCalculator(QString name = QString());
		virtual ~DpiEccentricityCalculator() { }


		QString generateXml(QString measurement);
private:
       void calculate() override;
	   bool createXmlResultTag() override
	   {
		   mResults = mResultsTemp;
		   return true;
	   }
       void loadOptions();
};



#endif // DPISLOTSURFACE_H
