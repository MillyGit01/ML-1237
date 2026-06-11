#include "ActionMotorGo.h"
#include "../ActionMotorsCommon.h"

#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/MachineEntity.h>
#include <Machine/MachineErrors.h>

namespace Sm {


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionMotorGoto * m = new ActionMotorGoto(sequence,scanParent);
	return dynamic_cast<void*>(m);
}


ActionMotorGoto::ActionMotorGoto(MachineSequence *machineParent, MachineEntity* scanParent)
	: MachineAction(machineParent,scanParent,ACTION_MOTOR_GOTO)
{

}

bool ActionMotorGoto::loadFromXml(QDomElement *element)
{
	(void)  element;
	mLoaded = true;
	return  true;
}

bool ActionMotorGoto::exec()
{
	DSImotorInterface* mMotorController = this->motorController();

	if(!mMotorController)
	{
		DSI_LOG_WARNING(TR("Action %1 - DSImotorInterface* nullptr in the scan %3.")
							.arg(this->name()).arg(this->entity()->name()));
		emitMachineMessage(E01_01_00,Machine::ALARM);
		return false;
	}
    DSI_LOG_1(TR("%1 - Starting movements!").arg(this->name()));
	return mMotorController->MoveSync() == 0;
}

bool ActionMotorGoto::abort()
{
	return true;
}

}
