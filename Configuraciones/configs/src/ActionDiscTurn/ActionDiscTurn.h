#ifndef ACTIONDISCTURN
#define ACTIONDISCTURN

#include "ActionDiscTurn_global.h"
#include <Machine/MachineAction.h>

class MachineSequence;
class MachineEntity;

#define ACTION_DISC_TURN       "ActionDiscTurn"

namespace Sm {

extern "C"  { void* NewAction(MachineSequence* sequence, MachineEntity *scanParent); }

class ACTIONDISCTURN_EXPORT ActionDiscTurn : public Sm::MachineAction
{
		qreal mSpeed =0;
	public:
		ActionDiscTurn(MachineSequence* parent, MachineEntity *scanParent);
		virtual ~ActionDiscTurn() { }
		virtual bool loadFromXml(QDomElement* element) override;
		virtual bool exec() override;
		virtual bool abort() override;
};

}
#endif // ACTIONDISCTURN
