#ifndef ACTIONSENSORCONFIGURE_H
#define ACTIONSENSORCONFIGURE_H

#include "ActionSensorConfigure_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_SENSOR_CONFIGURE  "ActionSensorConfigure"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* machineParent, MachineEntity *scanParent); }

class ACTIONSENSORCONFIGURE_EXPORT ActionSensorConfigure : public Sm::MachineAction
{
		typedef QMap<QString,QString> SensorCfg;
		typedef QMap<int, SensorCfg> SensorsConfigs;
		SensorsConfigs mSensorsConfig;
		QMap<int,QString> mScansNames;
		QMap<int,bool> mScanSaves;
	public:
		ActionSensorConfigure(MachineSequence* machineParent, MachineEntity* scanParent);
		virtual ~ActionSensorConfigure() { }
		bool loadFromXml(QDomElement* element) override;
		bool exec() override;
		bool abort() override { return true; }
};

}
#endif // ACTIONSENSORCONFIGURE_H
