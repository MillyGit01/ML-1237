#include "ActionMotorConfigure.h"
#include "../ActionMotorsCommon.h"
#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/MachineEntity.h>

namespace Sm {


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionMotorConfigure * m = new ActionMotorConfigure(sequence,scanParent);
	return dynamic_cast<void*>(m);
}


ActionMotorConfigure::ActionMotorConfigure(MachineSequence *machineParent, MachineEntity* scanParent)
	: MachineAction(machineParent,scanParent,ACTION_MOTOR_CONFIGURE)
{

}

bool ActionMotorConfigure::loadFromXml(QDomElement *element)
{
	QDomNode n = element->firstChild();
	bool ok = true;
	while(!n.isNull())
	{
		QDomElement e = n.toElement();
		if(e.isNull() || e.tagName().compare(TAG_MOTOR) != 0)
		{
			ok = false;
			break;
		}
		if(!e.hasAttribute(ATTR_MOTOR_ID) || !e.hasAttribute(ATTR_MOTOR_POS))
		{
			DSI_LOG_WARNING(TR("Motor tag hasn't got all attributes (id, pos) in scan %2.").arg(this->entity()->name()));
			ok = false;
			break;
		}

		int id = e.attribute(ATTR_MOTOR_ID,"-1").toInt();

		if(mMotorConfigs.contains(id))
		{
			DSI_LOG_WARNING(TR("Motor tag  with id %1 repeated in scan %2").arg(id).arg(this->entity()->name()));
			ok = false;
			break;
		}

		MotorCfg motorCnf;
		motorCnf.id = id;
		motorCnf.position = e.attribute(ATTR_MOTOR_POS,"-100000000").toDouble();
		motorCnf.speed = e.attribute(ATTR_MOTOR_SPEED,"-1").toDouble();
		motorCnf.accel = e.attribute(ATTR_MOTOR_ACCEL,"-1").toDouble();

		mMotorConfigs.insert(id,motorCnf);

		n = n.nextSibling();
	}
	mLoaded = ok;
	return  ok;
}



bool ActionMotorConfigure::exec()
{
	DSImotorInterface* mMotorController = this->motorController();

	if(!mMotorController)
	{
		DSI_LOG_WARNING(TR("Action %1 - DSImotorInterface* nullptr in the scan %3.")
							.arg(this->name()).arg(this->entity()->name()));
		emitMachineMessage(E01_01_00,Machine::ALARM);
		return false;
	}
	for(auto m : mMotorConfigs)
	{
		QString id = QString::number(m.id);
		bool ok = true;
		if(m.speed > 0)
			ok &= ( mMotorController->SetSpeed(m.speed,id.toStdString().c_str()) == 0 );

		if(m.accel > 0)
			ok &= ( mMotorController->SetAcceleration(m.accel,id.toStdString().c_str())== 0 );

		ok &= ( mMotorController->MoveTo(m.position,false,id.toStdString().c_str(),true)== 0);
		if(!ok)
		{
			DSI_LOG_WARNING(TR("Action %1 - Configuration of the motor with id %2 in the scan %3 failed")
								.arg(this->name()).arg(id).arg(this->entity()->name()));
			emitMachineMessage(E01_01_01,Machine::ALARM);
			return false;
		}
	}
	return true;
}

bool ActionMotorConfigure::abort()
{
	return true;
}

}
