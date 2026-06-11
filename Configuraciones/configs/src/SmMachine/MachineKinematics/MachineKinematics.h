#ifndef SMKINEMATICS_H
#define SMKINEMATICS_H
#include <QObject>
#include "Node.h"
#include "MachineKinematicsDefinitions.h"


class DSImotorInterface;


namespace Sm {

class MachineKinematics;
typedef QSharedPointer<MachineKinematics> SmKinematicsPtr;

class MachineIKinematics;

class MachineKinematics : public QObject
{
		Q_OBJECT

		SmNodePtr mNode;
		DSImotorInterface* mMotorController = nullptr;
		MachineIKinematics* mInverseKinematics = nullptr;

		struct Links
		{
				QList<SmTransformLinkPtr> transformLinks;
				QList<SmNodeLinkPtr> nodeLinks;
				QMap<int,SmNodeLinkPtr> sensorLinks;
				QMap<int,SmTransformLinkPtr> motorLinks;
		} mLinks;

		QString mPath;
		QMap<QString, QString> mAnchors;

	public:
		MachineKinematics(DSImotorInterface* controller = nullptr);
		~MachineKinematics();
		bool readXmlFromFile(QString path);
		bool readXmlfromQDomElement(const QDomElement &element);
		SmNodePtr getNode() const { return mNode;  }

		bool getSensorPosition(int id, QVector3D& position, QVector3D point = QVector3D());
		bool getSensorOrientation(int id, QVector3D& orientation, bool degrees = false);
		bool getIK(int sensorId, QVector3D pos, QVector3D ori, QVector3D standOff, QMap<int,qreal>& motorsPosition);

		bool setMotorPositions(QMap<int,qreal> positions, bool toRadians = false);
		bool attachMotorController(DSImotorInterface* controller);
		void addAnchor(QString id, QString value)	{ mAnchors.insert(id,value); }
		QString anchor(QString id)					{ return mAnchors.value(id); }

		QList<SmTransformLinkPtr> transformLinks()  { return mLinks.transformLinks; }
		QList<SmNodeLinkPtr> nodeLinks()			 { return mLinks.nodeLinks; }
		DSImotorInterface* getMotorController() const;
	private:
		bool parseXml(const QDomElement &element);
		bool matchingLinks();

		friend class MachineIKinematics;
};

}
#endif // SMKINEMATICS_H
