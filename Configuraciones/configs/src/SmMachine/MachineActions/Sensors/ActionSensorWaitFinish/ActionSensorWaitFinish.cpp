#include "ActionSensorWaitFinish.h"
#include "../ActionSensorsCommon.h"

#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/MachineEntity.h>
#include <QDir>

namespace Sm {


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionSensorWaitFinish * m = new ActionSensorWaitFinish(sequence,scanParent);
	return dynamic_cast<void*>(m);
}

ActionSensorWaitFinish::ActionSensorWaitFinish(MachineSequence* machineParent, MachineEntity *scanParent)
	: MachineAction(machineParent,scanParent,ACTION_SENSOR_WAIT_FINISH)
{

}

bool ActionSensorWaitFinish::loadFromXml(QDomElement *element)
{
	QStringList sensorsList =  element->attribute(ATTR_SENSOR_ID).split(",");
	for(QString idStr : sensorsList)
	{
		mSensorsId.append(idStr.toInt());
	}
	mLoaded = true;
	return true;
}

bool ActionSensorWaitFinish::exec()
{
	int sensorsCount = mSensorsId.count();

	for(int i = 0; i < sensorsCount; i++)
	{
		int idSensor = mSensorsId.at(i);
		DSIsensorConcurrentInterface* sensor = this->sensors()[idSensor];
		return sensor->waitAcquisitionFinish(10);
	}
	return true;
}

bool ActionSensorWaitFinish::abort()
{
	int sensorsCount = mSensorsId.count();

	for(int i = 0; i < sensorsCount; i++)
	{
		int idSensor = mSensorsId.at(i);
		DSIsensorConcurrentInterface* sensor = this->sensors()[idSensor];
		DSI_LOG_WARNING(TR("ActionSensorWaitFinish - Aborting. Stop sensor %2").arg(sensor->getSensorName()));
		return sensor->stopAcquisition();
	}
	return true;
}

QString ActionSensorWaitFinish::timeoutStrErr() const
{
	return E01_02_03;
}
}
