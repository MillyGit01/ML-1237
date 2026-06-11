#ifndef ACTIONMOTORWAIT_H
#define ACTIONMOTORWAIT_H

#include "ActionMotorWaitPosition_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_MOTOR_WAIT_POSITION  "ActionMotorWaitPosition"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* sequence, MachineEntity *scanParent); }

class ACTIONMOTORWAIT_EXPORT ActionMotorWaitPosition : public Sm::MachineAction
{
		int mWaitTimeout = 1000;
		bool fAbort = false;
		int mSensorId = -1;
		QVector3D mPositionTrigger;
		qreal mDistanceTrigger;
	public:
		ActionMotorWaitPosition(MachineSequence* parent, MachineEntity *scanParent);
		virtual ~ActionMotorWaitPosition() { }
		virtual bool loadFromXml(QDomElement* element) override;
		virtual bool exec() override;
		virtual bool abort() override;
		QString timeoutStrErr() const override;
};

}
#endif // ACTIONMOTORWAIT_H
