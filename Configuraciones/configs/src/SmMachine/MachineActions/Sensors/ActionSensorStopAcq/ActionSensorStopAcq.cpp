#include "ActionSensorStopAcq.h"
#include "../ActionSensorsCommon.h"
#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/MachineEntity.h>
#include <QDir>


namespace Sm {


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionSensorStopAcq * m = new ActionSensorStopAcq(sequence,scanParent);
	return dynamic_cast<void*>(m);
}

ActionSensorStopAcq::ActionSensorStopAcq(MachineSequence* machineParent, MachineEntity *scanParent)
	: MachineAction(machineParent,scanParent,ACTION_SENSOR_STOP_ACQ)
{
}

bool ActionSensorStopAcq::loadFromXml(QDomElement *element)
{
	QStringList sensorsList =  element->attribute(ATTR_SENSOR_ID).split(",");
	for(QString idStr : sensorsList)
	{
		mSensorsId.append(idStr.toInt());
	}
	mLoaded = true;
	return true;
}

bool ActionSensorStopAcq::exec()
{
	int sensorsCount = mSensorsId.count();

	for(int i = 0; i < sensorsCount; i++)
	{
		int idSensor = mSensorsId.at(i);
		DSIsensorConcurrentInterface* sensor = this->sensors()[idSensor];
		if(!sensor)
		{
			emitMachineMessage(E01_02_00,Machine::ALARM);
			return false;
		}

		if(sensor->stopAcquisition())
		{
			emitMachineMessage((E01_02_02).arg(sensor->getSensorName()),Machine::ALARM);
			return false;
		}
	}

	return true;
}

}
