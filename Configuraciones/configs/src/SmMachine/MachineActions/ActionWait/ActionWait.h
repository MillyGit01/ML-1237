#ifndef ACTIONWAIT_H
#define ACTIONWAIT_H

#include "ActionWait_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_WAIT  "ActionWait"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* machineParent, MachineEntity *scanParent); }

class ACTIONWAIT_EXPORT ActionWait : public Sm::MachineAction
{
		QElapsedTimer mElapsed;
		bool mInitialized = false;
		bool fAbort = false ;
		int mWait = 1000;
	public:
		ActionWait(MachineSequence* parent, MachineEntity *scanParent);
		virtual ~ActionWait() { }
		virtual bool loadFromXml(QDomElement* element) override;
		virtual bool exec() override;
		virtual bool abort() override;
};

}
#endif // ACTIONWAIT_H
