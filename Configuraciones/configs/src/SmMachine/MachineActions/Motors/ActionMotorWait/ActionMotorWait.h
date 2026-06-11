#ifndef ACTIONMOTORWAIT_H
#define ACTIONMOTORWAIT_H

#include "ActionMotorWait_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_MOTOR_WAIT  "ActionMotorWait"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* sequence, MachineEntity *scanParent); }

class ACTIONMOTORWAIT_EXPORT ActionMotorWait : public Sm::MachineAction
{
		int mWaitTimeout = 1000;
		bool fAbort = false;
	public:
		ActionMotorWait(MachineSequence* parent, MachineEntity *scanParent);
		virtual ~ActionMotorWait() { }
		virtual bool loadFromXml(QDomElement* element) override;
		virtual bool exec() override;
		virtual bool abort() override;
		QString timeoutStrErr() const override;
};

}
#endif // ACTIONMOTORWAIT_H
