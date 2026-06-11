#ifndef SPINATSCAN_H
#define SPINATSCAN_H

#include "SpinAtScan_global.h"
#include "../AtSensorBase/AtScanBase.h"

extern "C" {  void* NewScan(const char* name);   }

#define __AT_CIRCULAR_SCAN_TYPE__ "SpinAtScan"

//#define OLD_RAW_FORMAT

class SPINATSCAN_EXPORT SpinAtScan : public AtScanBase
{
		Q_OBJECT
		int mTurnResolution = 0;
		int mScanMaxPoints = 0;
		int mAngleProfileOffset = 0;  //< Da un offset al perfil actual para controlar el iniio en ángulo del escaneo. Sólo afecta al ángulo.
		int mCropSize = -1;
		int mCropOffset = 0;
	public:
		SpinAtScan(QString mName = "Undefined", int turnResolution = 0, int profileResolution = 0);
		void setAngleProfileOffset(int offset);
		virtual ~SpinAtScan() override;
		bool saveScan(QString path) override;
		bool loadScan(QString path) override;

	private:
		virtual void run() override;
		virtual QMap<QString,QString> scanFileDataToSave() override;
		virtual bool scanFileDataToLoad(CProcesaConfiguracionXml* xml) override;
		void loadSensorSettings();

#ifdef	OLD_RAW_FORMAT
		bool loadScanData(QString path);
		bool saveScanData(QString path);
#endif
};
typedef QSharedPointer<SpinAtScan> SpinAtScanPtr;

#endif // SPINATSCAN_H
