#ifndef ACTIONSENSORWAITFINISH_H
#define ACTIONSENSORWAITFINISH_H

#include "ActionSensorWaitFinish_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_SENSOR_WAIT_FINISH  "ActionSensorWaitFinish"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* machineParent, MachineEntity *scanParent); }

class ACTIONSENSORWAITFINISH_EXPORT ActionSensorWaitFinish : public Sm::MachineAction
{
		QList<int> mSensorsId;
	public:
		ActionSensorWaitFinish(MachineSequence* machineParent, MachineEntity* scanParent);
		virtual ~ActionSensorWaitFinish() { }
		bool loadFromXml(QDomElement* element) override;
		bool exec() override;
		bool abort() override;
		QString timeoutStrErr() const override;
};

}
#endif // ACTIONSENSORWAITFINISH_H
