#ifndef DPIPOREGROUPER_H
#define DPIPOREGROUPER_H
#include <QObject>
#include <DpiPore.h>
#include <DpiNebula.h>

class DpiPoreGrouper: public QObject
{
	Q_OBJECT

public:
	DpiPoreGrouper(QString measurementName, QList<DpiPore> nebulaCandidates,qreal poreDistance)
		: mMeasurementName(measurementName),mNebulaCandidates(nebulaCandidates),mPoreDistance(poreDistance)
	{

	}
private:
	QString mMeasurementName;
	QList<DpiPore> mNebulaCandidates;
	qreal mPoreDistance;
	QList<DpiNebula> mNebulae;
public:
	//calculate
	bool groupPores();
	bool isNebula()						{	return !mNebulae.isEmpty();	}
	const QList<DpiNebula>& getNebulae()		{	return  mNebulae;	}

};

#endif // DPIPOREGROUPER_H
