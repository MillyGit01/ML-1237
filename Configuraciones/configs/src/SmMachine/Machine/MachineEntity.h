#ifndef MACHINE_ENTITY_H
#define MACHINE_ENTITY_H

#include <QObject>
#include <QMap>
#include <QDomElement>
#include <QSharedPointer>
#include <15-DSIsensorConcurrentInterface/DSIscanConcurrent.h>

#define GENERIC_ENTITY_TYPE "GenericEntityType"

namespace Sm {


class DSIMotorInterface;
struct MotorConfig;


class MachineSequence;
class MachineAction;
typedef QSharedPointer<MachineAction> MachineActionPtr;

typedef  QString MachineEntityType;


class MachineEntity : public QObject
{
		Q_OBJECT

	private:
		QString mName;
		int mOrder;
		bool mSave = false;

		bool mLoaded = false;
		bool mEntityReady = false;
		bool mEntityCalculating = false;
		MachineEntityType mType = GENERIC_ENTITY_TYPE;

		MachineSequence* mSeqParent = nullptr;
		QList<MachineActionPtr> mActions;
		QList<SensorScanPtr> mScans;
		QString mActionsPluginsPath;

	public:
		MachineEntity(MachineEntityType type, MachineSequence* seq);
        ~MachineEntity() { mScans.clear(); }
		bool parseXml(const QDomElement &element);

		QString name()									{	return mName;	}
		Sm::MachineEntityType type()					{	return mType;	}
		int order()										{	return mOrder;	}
		bool isLoaded()									{	return mLoaded;	}

		virtual void calculate();	// Preparar para async

		// Actions control
		int actionsCount()								{	return mActions.count();	}
		QList<MachineActionPtr> actions()				{	return  mActions;			}

		// Scans control
		void addScan(SensorScanPtr scan)				{	mScans.append(scan); }
		void addScans(const QList<SensorScanPtr>& scans)		{	mScans = scans; }
		QList<SensorScanPtr> scans()					{	return mScans; }
		SensorScanPtr scan(int id)						{	if(id >= mScans.count()) return  SensorScanPtr(); return mScans[id]; }
		bool scansReady();
		bool isReady()									{	return mEntityReady;	}
		bool isCalculating()							{	return mEntityCalculating;	}
		void abort();

	protected:
		void setReady()									{	mEntityReady = true; mEntityCalculating = false;	}

	private:
		MachineActionPtr parseAction(QDomElement& e);
};

typedef QSharedPointer<MachineEntity> MachineEntityPtr;

}
#endif // MACHINE_ENTITY_H
