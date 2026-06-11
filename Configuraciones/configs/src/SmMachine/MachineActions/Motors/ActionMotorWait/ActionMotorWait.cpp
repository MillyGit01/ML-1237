#include "ActionMotorWait.h"
#include "../ActionMotorsCommon.h"

#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/MachineEntity.h>

namespace Sm {


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionMotorWait * m = new ActionMotorWait(sequence,scanParent);
	return dynamic_cast<void*>(m);
}


ActionMotorWait::ActionMotorWait(MachineSequence *machineParent, MachineEntity* scanParent)
	: MachineAction(machineParent,scanParent,ACTION_MOTOR_WAIT)
{

}

bool ActionMotorWait::loadFromXml(QDomElement *element)
{
	mWaitTimeout =  element->attribute("timeout","-1").toInt();
	mLoaded = true;
	return true;
}

bool ActionMotorWait::exec()
{
	DSImotorInterface* motorController = this->motorController();

	if(!motorController)
	{
		DSI_LOG_WARNING(TR("Action %1 - DSImotorInterface* nullptr in the scan %3.")
							.arg(this->name()).arg(this->entity()->name()));
		emitMachineMessage(E01_01_00,Machine::ALARM);
		return false;
	}
	return motorController->WaitFinish(isLocked() ? mTimeout : 5) == 0;

}

bool ActionMotorWait::abort()
{
	fAbort = true;
	DSImotorInterface* motorController = this->motorController();
	// Detiene todos los motores
	motorController->Stop("-1");
	return true;
}

QString ActionMotorWait::timeoutStrErr() const
{
	return E01_01_02;
}
}
