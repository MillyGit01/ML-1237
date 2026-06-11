#include "ActionWait.h"
#include <QDomElement>

#include <03-DSIplusUtil/LogCompose.h>
#include <Machine/MachineEntity.h>

namespace Sm {

void* NewAction(MachineSequence *sequence, MachineEntity* scanParent)
{
	ActionWait * m = new ActionWait(sequence,scanParent);
	return dynamic_cast<void*>(m);
}


ActionWait::ActionWait(MachineSequence *machineParent, MachineEntity* scanParent)
	: MachineAction(machineParent,scanParent,ACTION_WAIT)
{

}

bool ActionWait::loadFromXml(QDomElement *element)
{
	mWait =  element->attribute("wait_ms","-1").toInt();
	mTimeout =  element->attribute("timeout",QString::number(mTimeout)).toInt();
	mLoaded = true;
	return true;
}

bool ActionWait::exec()
{
	if(!mInitialized)
	{
		mElapsed.start();
		mInitialized = true;
	}

	while(mElapsed.elapsed() < mWait && !fAbort)
	{
		QThread::usleep(500);
		if(!isLocked())
			return false;
	}

	return true;
}

bool ActionWait::abort()
{
	fAbort = true;
	return true;
}}
