#ifndef ACTIONSENSORSTART_H
#define ACTIONSENSORSTART_H

#include "ActionSensorStart_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_SENSOR_START_ACQ  "ActionSensorStartAcq"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* machineParent, MachineEntity *scanParent); }

class ACTIONSENSORSTARTACQ_EXPORT ActionSensorStartAcq : public Sm::MachineAction
{
		QList<int> mSensorsId;
		bool mApplyWorkingDistance = false;
		bool mPosToRadians = false;
		QVector3D mForcedPosition;
		QVector3D mForcedOrientation;
		bool mForcedPositionEnable = false;
		bool mForcedOrientationEnable = false;

	public:
		ActionSensorStartAcq(MachineSequence* machineParent, MachineEntity* scanParent);
		virtual ~ActionSensorStartAcq() { }
		bool loadFromXml(QDomElement* element) override;
		bool exec() override;
		bool abort() override { return true; }
};

}
#endif // ACTIONSENSORSTART_H
