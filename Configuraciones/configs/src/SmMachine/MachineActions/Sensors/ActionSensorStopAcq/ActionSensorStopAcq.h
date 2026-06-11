#ifndef ACTIONSENSORSTOP_H
#define ACTIONSENSORSTOP_H

#include "ActionSensorStopAcq_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_SENSOR_STOP_ACQ  "ActionSensorStopAcq"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* machineParent, MachineEntity *scanParent); }

class ACTIONSENSORSTOPACQ_EXPORT ActionSensorStopAcq : public Sm::MachineAction
{
		QList<int> mSensorsId;
	public:
		ActionSensorStopAcq(MachineSequence* machineParent, MachineEntity* scanParent);
		virtual ~ActionSensorStopAcq() { }
		bool loadFromXml(QDomElement* element) override;
		bool exec() override;
		bool abort() override { return true; }
};

}
#endif // ACTIONSENSORSTOP_H
