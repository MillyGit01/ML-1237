#include "ActionDiscTurn.h"
#include <SmMachine/MachineActions/Motors/ActionMotorsCommon.h>

#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/MachineEntity.h>
#include <Machine/MachineErrors.h>

#include "../NissanCore/IdmCore.h"
namespace Sm
{
extern "C"  { void* NewAction(MachineSequence* sequence, MachineEntity *scanParent); }


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionDiscTurn * m = new ActionDiscTurn(sequence,scanParent);
	return dynamic_cast<void*>(m);
}

ActionDiscTurn::ActionDiscTurn(Sm::MachineSequence *machineParent, Sm::MachineEntity *scanParent)
	: MachineAction(machineParent,scanParent,ACTION_DISC_TURN)
{

}

bool ActionDiscTurn::loadFromXml(QDomElement *element)
{
	mSpeed =  qreal(element->attribute("speed","0").toFloat());
	mLoaded = true;
	return true;
}

bool ActionDiscTurn::exec()
{
	IdmCore*  machine = dynamic_cast<IdmCore*>(this->machine());
	if(!machine)
		DSI_LOG_WARNING(TR("Impossible cast machine object to BrakeDiscInspectionMachine in exec from action %2")
							.arg("BrakeDiscInspectionMachine").arg(this->name()));
	return machine->turnDisc(mSpeed);
}

bool ActionDiscTurn::abort()
{
	return true;
}
}
