#ifndef MACHINE_ACTION_H
#define MACHINE_ACTION_H
#include <QString>
#include "Machine.h"
#include "MachineSequence.h"

#include <QMap>
#include <15-DSIsensorConcurrentInterface/DSIsensorConcurrentInterface.h>
#include <QElapsedTimer>
#include <Machine/MachineErrors.h>

class QDomElement;
class DSImotorInterface;

namespace Sm {

class MachineEntity;

class MachineAction
{
		MachineSequence* mSequence = nullptr;
		MachineEntity* mEntityParent = nullptr;
		QString mActionName;
		QElapsedTimer mElapsedTimer;

	protected:
		int mTimeout = 5000;
		bool mLoaded = false;
		bool mLock = true;
		bool mStarted = false;

	public:
		MachineAction(MachineSequence* seq, MachineEntity* scanParent, const QString& actionName)
			: mSequence(seq), mEntityParent(scanParent), mActionName(actionName) { }
		virtual ~MachineAction() { }

		static MachineAction* LoadPlugin(const QString& pluginType, const QString& pluginPath, MachineSequence* machine, MachineEntity* entity);
		static MachineAction* LoadPlugin(QDomElement &e, QString pluginsPath, MachineSequence* machine, MachineEntity* entity);
		virtual bool loadFromXml(QDomElement* element) = 0;
		virtual bool exec() = 0;
		virtual bool abort() = 0;
		void configure(bool lock, int timeout)		{	mLock = lock; mTimeout = timeout; }
		QString name()								{	return mActionName; }
		bool isLoaded()								{	return mLoaded; }
		void start()								{	mStarted = true; mElapsedTimer.start(); }
		void stop()									{	mStarted = false; }
		bool isStarted()							{	return mStarted; }
		bool isLocked()								{	return mLock; }
		quint64 isTimeout()							{	return mElapsedTimer.elapsed() > mTimeout; }
		virtual QString timeoutStrErr() const			{	return E01_00_00; }
		void emitMachineMessage(QString message, Machine::MessageType type = Machine::INFO) { machine()->emitMachineMessage(message,type); }

	protected:
		Machine* machine()									{	return mSequence->mParentMachine;	}
		MachineSequence* sequence()							{	return mSequence;	}
		MachineEntity* entity()								{	return mEntityParent;	}
		DSImotorInterface* motorController()				{	return mSequence->mParentMachine->mMotorController;	}
		QMap<int,DSIsensorConcurrentInterface*> sensors()	{	return mSequence->mParentMachine->mSensors;		}
		SmKinematicsPtr kinematics()						{	return mSequence->mParentMachine->mKinematics;	}

};

typedef QSharedPointer<MachineAction>  MachineActionPtr;
}

#endif // MACHINE_ACTION_H
