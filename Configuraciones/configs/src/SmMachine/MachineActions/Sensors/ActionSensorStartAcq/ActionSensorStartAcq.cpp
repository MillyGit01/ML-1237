#include "ActionSensorStartAcq.h"
#include "../ActionSensorsCommon.h"
#include <QDir>
#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <15-DSIsensorConcurrentInterface/DSIsensorConcurrentInterface.h>

#include <MachineKinematics/MachineKinematics.h>
#include <Machine/MachineEntity.h>


namespace Sm {


	void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
	{
		ActionSensorStartAcq * m = new ActionSensorStartAcq(sequence,scanParent);
		return dynamic_cast<void*>(m);
	}
	ActionSensorStartAcq::ActionSensorStartAcq(MachineSequence* machineParent, MachineEntity *scanParent)
		: MachineAction(machineParent,scanParent,ACTION_SENSOR_START_ACQ) { }


	bool ActionSensorStartAcq::loadFromXml(QDomElement *element)
	{
		(void) element;
		QStringList sensorsList =  element->attribute(ATTR_SENSOR_ID).split(",");
		for(QString idStr : sensorsList)
			mSensorsId.append(idStr.toInt());

		mApplyWorkingDistance = element->attribute(ATTR_SENSOR_APPLY_WORKING_DISTANCE,"false").compare("true") == 0;		//NOTE: Añadir en las recetas de Nissan
        mPosToRadians = !(element->attribute(ATTR_SENSOR_POSITIONS_TO_RADIANS,"true").compare("false") == 0);		//NOTE: Añadir en las recetas de Nissan a false

		QDomNode n = element->firstChild();
		bool ok = true;
		QMap<QString, QString> anchors;
		while(!n.isNull())
		{
			QDomElement e = n.toElement();

			if(e.isNull())
			{
				n = n.nextSibling();
				continue;
			}

			if(e.tagName().compare(TAG_FORCED_POSITION) == 0)
			{
				if(!e.hasAttribute(ATTR_X) || !e.hasAttribute(ATTR_Y) || !e.hasAttribute(ATTR_Z))
				{
					DSI_LOG_WARNING(TR("%1 - %2 : %3 hasn't got all attributes")
									.arg(this->entity()->name()).arg(this->name()).arg(TAG_FORCED_POSITION));
					ok = false;
					break;
				}
				mForcedPosition=  QVector3D(e.attribute(ATTR_X).toDouble(),e.attribute(ATTR_Y).toDouble(),e.attribute(ATTR_Z).toDouble());
				mForcedPositionEnable = e.attribute(ATTR_ENABLE,"true").compare("true") == 0;
			}
			else if(e.tagName().compare(TAG_FORCED_ORIENTATION) == 0)
			{
				if(!e.hasAttribute(ATTR_X) || !e.hasAttribute(ATTR_Y) || !e.hasAttribute(ATTR_Z))
				{
					DSI_LOG_WARNING(TR("%1 - %2 : %3 hasn't got all attributes")
									.arg(this->entity()->name()).arg(this->name()).arg(TAG_FORCED_ORIENTATION));
					ok = false;
					break;
				}
				mForcedOrientation =  QVector3D(e.attribute(ATTR_X).toDouble(),e.attribute(ATTR_Y).toDouble(),e.attribute(ATTR_Z).toDouble());
				mForcedOrientationEnable = e.attribute(ATTR_ENABLE,"true").compare("true") == 0;
			}
			n = n.nextSibling();
		}
		mLoaded = true;
		return true;
	}

	bool ActionSensorStartAcq::exec()
	{
		QMap<int,qreal> positions;
		if(this->motorController())
		{
			QStringList allMotors = this->motorController()->GetIdMotors();

			for(QString id : allMotors)
			{
				float pos;
				this->motorController()->GetPosition(&pos,id.toStdString().c_str());
				positions.insert(id.toInt(),pos);
           //     DSI_LOG_1(TR("%1 - Loading to kinematics the position of the motor %2 =  %3 ").arg(this->name()).arg(id).arg(pos));
			}
		}

		this->kinematics()->setMotorPositions(positions,mPosToRadians);
		int sensorsCount = mSensorsId.count();

		for(int i = 0; i < sensorsCount; i++)
		{
			QVector3D sensorOri, sensorPos;
			int idSensor = mSensorsId.at(i);
			DSIsensorConcurrentInterface* sensor = this->sensors()[idSensor];

			if(!sensor)
			{
				emitMachineMessage(E01_02_00,Machine::ALARM);
				return false;
			}

			this->kinematics()->getSensorPosition(idSensor,sensorPos,mApplyWorkingDistance ? sensor->standOff() : QVector3D());

            this->kinematics()->getSensorOrientation(idSensor,sensorOri,true);
			if(mForcedPositionEnable)
				sensorPos = mForcedPosition;

			if(mForcedOrientationEnable)
				sensorOri = mForcedOrientation;

            DSI_LOG_1(TR("%1 - Sensor %2 starting acquisitions in ").arg(this->name()).arg(sensor->getSensorName()) << sensorPos <<  " " << sensorOri);
			if(sensor->startAcquisition(sensorPos,sensorOri) != 0)
			{
				emitMachineMessage((E01_02_01).arg(sensor->getSensorName()),Machine::ALARM);
				return false;
			}
		}
		return true;
	}

}
