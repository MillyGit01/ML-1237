#ifndef ACTIONMOTORGOTO_H
#define ACTIONMOTORGOTO_H

#include "ActionMotorGo_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_MOTOR_GOTO       "ActionMotorGo"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* sequence, MachineEntity *scanParent); }

class ACTIONMOTORGOTO_EXPORT ActionMotorGoto : public Sm::MachineAction
{
	public:
		ActionMotorGoto(MachineSequence* parent, MachineEntity *scanParent);
		virtual ~ActionMotorGoto() { }
		virtual bool loadFromXml(QDomElement* element) override;
		virtual bool exec() override;
		virtual bool abort() override;
};

}
#endif // ACTIONMOTORGOTO_H
