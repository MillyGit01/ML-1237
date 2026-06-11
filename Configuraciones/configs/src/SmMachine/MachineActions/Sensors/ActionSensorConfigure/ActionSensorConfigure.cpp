#include "ActionSensorConfigure.h"
#include "../ActionSensorsCommon.h"
#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <Machine/MachineEntity.h>
#include <Machine/MachineErrors.h>
#include <QDir>

namespace Sm {


void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionSensorConfigure * m = new ActionSensorConfigure(sequence,scanParent);
	return dynamic_cast<void*>(m);
}

ActionSensorConfigure::ActionSensorConfigure(MachineSequence* machineParent, MachineEntity *scanParent)
	: MachineAction(machineParent,scanParent,ACTION_SENSOR_CONFIGURE) { }

bool ActionSensorConfigure::loadFromXml(QDomElement *element)
{
	QDomNode n = element->firstChild();
	bool ok = true;
	while(!n.isNull())
	{
		QDomElement e = n.toElement();
		if(!e.hasAttribute(ATTR_SENSOR_ID) || !e.hasAttribute(ATTR_SCAN_NAME))
		{
			DSI_LOG_WARNING(TR("Sensor tag hasn't got id attribute or scan name in entity %1").arg(this->entity()->name()));
			return false;
		}

		int id = e.attribute(ATTR_SENSOR_ID,"-1").toInt();
		if(mSensorsConfig.contains(id))
		{
			DSI_LOG_WARNING(TR("Sensor tag  with id %1 repeated in entity %2").arg(id).arg(this->entity()->name()));
			return false;
		}
		bool save = e.attribute(ATTR_SCAN_NAME,"false").compare("true",Qt::CaseInsensitive) == 0;

		mScansNames.insert(id,e.attribute(ATTR_SCAN_NAME));
		mScanSaves.insert(id,save);

		SensorCfg sensorCnf;
		QDomNode nParam = e.firstChild();
		while(!nParam.isNull())
		{
			QDomElement e = nParam.toElement();
			if(!e.isNull())
			{
				sensorCnf.insert(e.tagName(),e.text());
			}
			nParam = nParam.nextSibling();
		}
		mSensorsConfig.insert(id,sensorCnf);
		n = n.nextSibling();
	}
	mLoaded = ok;
	return  ok;
}

bool ActionSensorConfigure::exec()
{
	int sensorsCount = mSensorsConfig.count();
	for(int i = 0; i < sensorsCount; i++)
	{
		int idSensor = mSensorsConfig.keys().at(i);
		SensorCfg sensorParams = mSensorsConfig.values().at(i);
		int parameters2Cnf = sensorParams.count();
		DSIsensorConcurrentInterface* sensor = this->sensors()[idSensor];
		if(!sensor)
		{
			DSI_LOG_WARNING(TR("Impossible find sensor with id: %1.  %2 aborted.").arg(idSensor).arg(this->name()));
			emitMachineMessage(E01_02_00,Machine::ALARM);
			return false;
		}
		sensor->setScanName(mScansNames[idSensor]);

		if(mScanSaves[idSensor])
		{
			QString date = sequence()->startDate().toString("yyyy-MM-dd_hh.mm.ss");
			QString savePath = QString(sequence()->dataFolder() + QDir::separator() + "Scans_" + date +"_Sequence_") + sequence()->name() + QDir::separator();
			QDir dir(savePath);
			if(!dir.exists())
				dir.mkpath(savePath);
			sensor->setOutputRawFilePath(savePath);
		}
		else
			sensor->setOutputRawFilePath("");

		for(int p =0; p < parameters2Cnf; p++)
			sensor->setParam(sensorParams.keys().at(p),sensorParams.values().at(p));
	}
	return true;
}

}
