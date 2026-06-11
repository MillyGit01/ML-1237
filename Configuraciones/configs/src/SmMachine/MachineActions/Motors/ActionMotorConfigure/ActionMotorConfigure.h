#ifndef ACTIONMOTORCONFIGURE_H
#define ACTIONMOTORCONFIGURE_H

#include "ActionMotorConfigure_global.h"
#include "../../../Machine/MachineAction.h"

class MachineSequence;
class MachineEntity;

#define ACTION_MOTOR_CONFIGURE  "ActionMotorConfigure"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* sequence, MachineEntity *scanParent); }

class ACTIONMOTORCONFIGURE_EXPORT ActionMotorConfigure : public Sm::MachineAction
{
		struct MotorCfg
		{
			int id;
			qreal position;
			qreal speed = -1;
			qreal accel = -1;
		};

		typedef QMap<int, MotorCfg> MotorsConfigs;
		MotorsConfigs mMotorConfigs;

	public:
		ActionMotorConfigure(MachineSequence* machineParent, MachineEntity *scanParent);
		virtual ~ActionMotorConfigure() { }
		bool loadFromXml(QDomElement* element) override;
		bool exec() override;
		bool abort() override;
};

}
#endif // ACTIONMOTORCONFIGURE_H
