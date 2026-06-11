#ifndef DPINEBULA_H
#define DPINEBULA_H

#include <QObject>
#include <DpiCommon/DpiPore.h>

class DpiNebula
{
		QString mMeasurementName;
		int mMaxNumPores = 2;
		QList<DpiPore> mNebulaPores;
		double mDepth=0;
		double mDiameter=0;
		double mNumberOfPores;
public:
	DpiNebula()
	{

	}
	DpiNebula(QString measurementName, QList<DpiPore> nebulaPores)
	: mMeasurementName(measurementName),mNebulaPores(nebulaPores)
	{

	}

	QString generateXml(QString measurement);
	void addPoreToNebula(DpiPore pore)		{mNebulaPores.append(pore);		}
	void setMaxNumPores(int maxNumPores)	{mMaxNumPores = maxNumPores;	}
	int  getNumNebulaPores()					{return mNebulaPores.length();	}
	void getNebulaParameters();
	double getDepth()							{return mDepth;}
	double getDiameter()							{return mDiameter;}
	void drawInImg(cv::Mat img);
	bool calculateNebulaParameters();

};

#endif // DPINEBULA_H
