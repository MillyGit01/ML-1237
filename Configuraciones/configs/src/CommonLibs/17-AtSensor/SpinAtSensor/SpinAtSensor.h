#ifndef DISKSENSORAT_H
#define DISKSENSORAT_H

#include "SpinAtSensor_global.h"
#include <17-AtSensor/AtSensorBase/AtSensorBase.h>
#include <17-AtSensor/SpinAtScan/SpinAtScan.h>

extern "C" {  void* NewSensor(const char* init_xml_filename);   }

class SPINATSENSOR_SHARED_EXPORT  SpinAtSensor : public AtSensorBase
{
		Q_OBJECT

		int mTurnResolution = 0;
		int mAngleProfileOffset = 0;  //< Da un offset al perfil actual para controlar el iniio en ángulo del escaneo. Sólo afecta al ángulo. = 0;
		int mMaxPointsCount = 0;
		int mCurrentPointsCount = 0;

		int mEncoderStartValue = 0;
		int mEncoderStopValue = 0;

		QList<SpinAtScanPtr> mAcquisitionScans;

	public:
		explicit SpinAtSensor(const QString& init_xml_filename);
		virtual ~SpinAtSensor();
		virtual bool loadConfigFromXml(const QString& xmlPath) override;
	private:
		void newAcquisition(AtFrame frame) override;
		void started(int aoisCount) override;
		void stopped() override;
};


#endif // DISKSENSORAT_H
