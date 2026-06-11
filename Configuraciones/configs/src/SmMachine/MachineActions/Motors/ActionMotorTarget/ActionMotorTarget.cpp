#include "ActionMotorTarget.h"
#include "../ActionMotorsCommon.h"
#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/Machine.h>
#include <Machine/MachineEntity.h>
#include <MachineKinematics/MachineKinematics.h>

namespace Sm {


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionMotorTarget * m = new ActionMotorTarget(sequence,scanParent);
	return dynamic_cast<void*>(m);
}


ActionMotorTarget::ActionMotorTarget(MachineSequence *machineParent, MachineEntity* scanParent)
	: MachineAction(machineParent,scanParent,ACTION_MOTOR_TARGET)
{

}

bool ActionMotorTarget::loadFromXml(QDomElement *element)
{

	if(!element->hasAttribute(ATTR_SENSOR))
	{
		DSI_LOG_WARNING(TR("ActionMotorTarget tag hasn't got sensor id attribute"));
		return false;
	}

	mSensorId = element->attribute(ATTR_SENSOR).toInt();

	QDomNode n = element->firstChild();
	bool ok = true;
	QMap<QString, QString> anchors;
	while(!n.isNull())
	{
		QDomElement e = n.toElement();

		if(e.isNull())
			continue;

		if(e.tagName().compare(TAG_MOTOR) == 0)
		{
			if(!e.hasAttribute(ATTR_MOTOR_ID))
			{
				DSI_LOG_WARNING(TR("Motor tag hasn't got all attribute id").arg(this->entity()->name()));
				ok = false;
				break;
			}

			int id = e.attribute(ATTR_MOTOR_ID,"-1").toInt();

			MotorCfg motorCnf;
			if(mMotorConfigs.contains(id))
				motorCnf = mMotorConfigs[id];

			motorCnf.id = id;
			motorCnf.speed = e.attribute(ATTR_MOTOR_SPEED,"-1").toDouble();
			motorCnf.accel = e.attribute(ATTR_MOTOR_ACCEL,"-1").toDouble();
			mMotorConfigs.insert(id,motorCnf);

		}
		else if(e.tagName().compare(TAG_POSITION) == 0)
		{
			if(!e.hasAttribute(ATTR_X) || !e.hasAttribute(ATTR_Y) || !e.hasAttribute(ATTR_Z))
			{
				DSI_LOG_WARNING(TR("%1 - %2 : %3 hasn't got all attributes")
								.arg(this->entity()->name()).arg(this->name()).arg(TAG_POSITION));
				ok = false;
				break;
			}
			mTargetPosition =  QVector3D(e.attribute(ATTR_X).toDouble(),e.attribute(ATTR_Y).toDouble(),e.attribute(ATTR_Z).toDouble());
		}
		else if(e.tagName().compare(TAG_ORIENTATION) == 0)
		{
			if(!e.hasAttribute(ATTR_X) || !e.hasAttribute(ATTR_Y) || !e.hasAttribute(ATTR_Z))
			{
				DSI_LOG_WARNING(TR("%1 - %2 : %3 hasn't got all attributes")
								.arg(this->entity()->name()).arg(this->name()).arg(TAG_ORIENTATION));
				ok = false;
				break;
			}
			mTargetOrientation =  QVector3D(e.attribute(ATTR_X).toDouble(),e.attribute(ATTR_Y).toDouble(),e.attribute(ATTR_Z).toDouble());
		}
		else if(e.tagName().compare(TAG_ANCHOR) == 0)
		{
			if(!e.hasAttribute(ATTR_NAME) || e.text().isEmpty())
			{
				DSI_LOG_WARNING(TR("%1 - %2 : %3 hasn't got all attributes or contents.")
								.arg(this->entity()->name()).arg(this->name()).arg(TAG_ANCHOR));
				ok = false;
				break;
			}
			anchors.insert(e.attribute(ATTR_NAME),e.text());
		}
		n = n.nextSibling();
	}

	if(mSensorId == -1 || !sensors().contains(mSensorId))
	{
		DSI_LOG_WARNING(TR("%1 - %2 : hasn't got sensor with id %3")
						.arg(this->entity()->name()).arg(this->name()).arg(mSensorId));

		return false;
	}

	for(QString id : anchors.keys())
		kinematics()->addAnchor(id,anchors[id]);

	QMap<int,qreal> motorsPosition;
	if(!kinematics()->getIK(mSensorId,mTargetPosition,mTargetOrientation,sensors()[mSensorId]->standOff(),motorsPosition))
	{
		DSI_LOG_WARNING(TR("%1 - %2 : inverse kinematics failed!.") .arg(this->entity()->name()).arg(this->name()));
		return false;
	}

	for(int id : motorsPosition.keys())
	{
        mMotorConfigs[id].id = id;
		mMotorConfigs[id].position = motorsPosition[id];
		DSI_LOG_1(TR("%1 - Motor %2 configured (Pos = %3, Speed = %4)")
				  .arg(this->name()).arg(id).arg(mMotorConfigs[id].position).arg(mMotorConfigs[id].speed));
	}
	mLoaded = ok;

	return  ok;
}

bool ActionMotorTarget::exec()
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
    DSI_LOG_1(TR("Action %1 - Configure motor to position: ").arg(this->name()) << mTargetPosition);
	return true;
}

bool ActionMotorTarget::abort()
{
	return true;
}

}
