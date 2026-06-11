#ifndef MACHINESEQUENCE_H
#define MACHINESEQUENCE_H

#include <QList>
#include <QDomElement>
#include <QMap>
#include <QSharedPointer>
#include <QDateTime>

class DSIsensorConcurrentInterface;

namespace Sm {

class Machine;
class MachineEntity;
typedef QSharedPointer<MachineEntity> MachineEntityPtr;

class MachineSequence
{
		QString mSequenceName  = "Undefined";
		QString mVersion;
		QString mPath;
		QString mDataFolder;
		QDateTime mStartDate;
		bool mLoaded = false;
		QMap<int,MachineEntityPtr> mEntities;
		Machine* mParentMachine = nullptr;

	public:
		explicit MachineSequence(Machine *machine, QString sequenceFile = QString());
		bool readFile(QString path);
		bool readXmlfromQDomElement(const QDomElement &element);
		bool parseXml(const QDomElement &element);
		void setName(const QString& name)		{ mSequenceName = name; }
		void resetStartDate()					{ mStartDate = QDateTime::currentDateTime(); }

		MachineEntityPtr entity(int it);
		QString name()							{ return mSequenceName; }
		bool isReady()							{ return mLoaded && mEntities.count() > 0; }
		int entitiesCount()						{ return mEntities.count(); }
		QString xmlPath()						{ return mPath; }
		QString dataFolder()					{ return mDataFolder; }
		QDateTime startDate()					{ return mStartDate; }

	private:
		void releaseEntities();

		friend class MachineAction;
};

typedef QSharedPointer<MachineSequence> MachineSequencePtr;
}
#endif // MACHINESEQUENCE_H
