#include "ActionMotorWaitPosition.h"
#include "../ActionMotorsCommon.h"

#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/MachineEntity.h>
#include <MachineKinematics/MachineKinematics.h>

namespace Sm {


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionMotorWaitPosition * m = new ActionMotorWaitPosition(sequence,scanParent);
	return dynamic_cast<void*>(m);
}


ActionMotorWaitPosition::ActionMotorWaitPosition(MachineSequence *machineParent, MachineEntity* scanParent)
	: MachineAction(machineParent,scanParent,ACTION_MOTOR_WAIT_POSITION)
{

}

bool ActionMotorWaitPosition::loadFromXml(QDomElement *element)
{
	mWaitTimeout =  element->attribute("timeout","-1").toInt();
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

		if(e.isNull() || e.tagName().compare(TAG_POSITION_TRIGGER) == 0)
		{
			if(!e.hasAttribute(ATTR_X) || !e.hasAttribute(ATTR_Y) || !e.hasAttribute(ATTR_Z))
			{
				DSI_LOG_WARNING(TR("%1 - %2 : %3 hasn't got all attributes")
								.arg(this->entity()->name()).arg(this->name()).arg(TAG_POSITION_TRIGGER));
				ok = false;
				break;
			}
			mPositionTrigger =  QVector3D(e.attribute(ATTR_X).toDouble(),e.attribute(ATTR_Y).toDouble(),e.attribute(ATTR_Z).toDouble());
		} else if(e.isNull() || e.tagName().compare(TAG_DISTANCE_TRIGGER) == 0)
		{
			mDistanceTrigger =  e.text().toDouble();
		}
		n = n.nextSibling();
	}

	if(mSensorId == -1 || !sensors().contains(mSensorId))
	{
		DSI_LOG_WARNING(TR("%1 - %2 : hasn't got sensor with id %3")
						.arg(this->entity()->name()).arg(this->name()).arg(mSensorId));
		return false;
	}

	mLoaded = ok;

	return  ok;
}

bool ActionMotorWaitPosition::exec()
{
	DSImotorInterface* mMotorController = this->motorController();

	if(!mMotorController)
	{
		DSI_LOG_WARNING(TR("Action %1 - DSImotorInterface* nullptr in the scan %3.")
							.arg(this->name()).arg(this->entity()->name()));
		emitMachineMessage(E01_01_00,Machine::ALARM);
		return false;
	}

	QVector3D p,o;

	QStringList allMotors = mMotorController->GetIdMotors();
	QMap<int,qreal> positions;

	for(QString id : allMotors)
	{
		float pos;
		mMotorController->GetPosition(&pos,id.toStdString().c_str());
		positions.insert(id.toInt(),pos);
		//DSI_LOG_1(TR("%1 - Loading to kinematics the position of the motor %2 =  %3 ").arg(this->name()).arg(id).arg(pos));
	}

	kinematics()->setMotorPositions(positions);
	kinematics()->getSensorPosition(mSensorId,p,o);

	qreal distance = mPositionTrigger.distanceToPoint(p);

	if(distance >  mDistanceTrigger)
	{
		QThread::msleep(5);
		return false;
	}

	return true;
}

bool ActionMotorWaitPosition::abort()
{
	fAbort = true;
	return true;
}

QString ActionMotorWaitPosition::timeoutStrErr() const
{
	return E01_01_02;
}
}
