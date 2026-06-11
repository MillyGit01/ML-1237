#ifndef LINEARATSENSOR_H
#define LINEARATSENSOR_H
#include "linearatsensor_global.h"
#include <17-AtSensor/AtSensorBase/AtSensorBase.h>
#include <17-AtSensor/LinearAtScan/LinearAtScan.h>

extern "C" {  void* NewSensor(const char* init_xml_filename);   }


class LINEARATSENSORSHARED_EXPORT LinearAtSensor : public AtSensorBase
{
		Q_OBJECT

	protected:
		int mCurrentPointsCount = 0;
		int mCurrentFramesCount = 0;
		int mCurrentFramesForScanCount = 0;
		bool mAutoReleaseScans = false;
		qreal mScanIncrementY = 1.0;
		AtScanBase::ScanDirection mDirectionY = AtScanBase::POSITIVE;

		QList<LinearAtScanPtr> mAcquisitionScans;

	public:
		explicit LinearAtSensor(const QString& init_xml_filename);
		virtual ~LinearAtSensor();
		virtual bool loadConfigFromXml(const QString& xmlPath) override;


		void enableAutorelease()		{	mAutoReleaseScans = true;	}
		void disableAutorelease()		{	mAutoReleaseScans = false;	}
		bool isAutoreleaseEnabled()		{	return mAutoReleaseScans;	}

		void setScanIncrement(qreal increment)			{ mScanIncrementY = increment; }
		void setScanIncrementDirection(AtScanBase::ScanDirection direction)	{ mDirectionY = direction; }

	signals:
		void sgNewAtFrame(AtFrame frame);

	protected:
		void newAcquisition(AtFrame frame) override;
		void started(int aoisCount) override;
		void stopped() override;
		void translateScanParameters();
};

#endif // LINEARATSENSOR_H
