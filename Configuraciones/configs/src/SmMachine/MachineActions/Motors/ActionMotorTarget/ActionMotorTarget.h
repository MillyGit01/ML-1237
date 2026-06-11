#ifndef ACTIONMOTORTARGET_H
#define ACTIONMOTORTARGET_H

#include "ActionMotorTarget_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_MOTOR_TARGET "ActionMotorTarget"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* sequence, MachineEntity *scanParent); }

class ACTIONMOTORTARGET_EXPORT ActionMotorTarget : public Sm::MachineAction
{
		struct MotorCfg
		{
			int id;
			qreal position;
			qreal speed = -1;
			qreal accel = -1;
		};
		int mSensorId = -1;
		QVector3D mTargetPosition;
		QVector3D mTargetOrientation;
		qreal mStandOff;
		typedef QMap<int, MotorCfg> MotorsConfigs;

		MotorsConfigs mMotorConfigs;

	public:
		ActionMotorTarget(MachineSequence* machineParent, MachineEntity *scanParent);
		virtual ~ActionMotorTarget() { }
		bool loadFromXml(QDomElement* element) override;
		bool exec() override;
		bool abort() override;
};

}
#endif // ACTIONMOTORTARGET_H
