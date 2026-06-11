#ifndef SMNODE_H
#define SMNODE_H

#include <QSharedPointer>
#include <armadillo>

#include "Transform.h"

namespace Sm {

class Node;

typedef QSharedPointer<Node> SmNodePtr;

enum Axes{ X, Y, Z };

struct SmNodeLink
{
		QString linkName;
		QString sourceNodeName;
		QVector3D offsetOrientation = QVector3D(0,0,0);
		Node* node = nullptr;
		int sensorId = -1;
		SmNodeLink(QString name =QString(), QString source = QString()) : linkName(name), sourceNodeName(source) { }
};
typedef QSharedPointer<SmNodeLink> SmNodeLinkPtr;

class Node
{
		Transform mTx = Transform(Transform::Definition::TX);
		Transform mTy = Transform(Transform::TY);
		Transform mTz = Transform(Transform::TZ);
		Transform mRx = Transform(Transform::RX);
		Transform mRy = Transform(Transform::RY);
		Transform mRz = Transform(Transform::RZ);

		QString mNodeName;
		QString mPath;
		Node* mParent = nullptr;
		QMap<QString, Node*> mChildren;

		arma::Mat<double> rotMatrix[3];
		arma::Mat<double> mTransformMatrix;

		//	R = [
		//		   R00 , R01 , R02, R03,
		//		   R10 , R11 , R12, R13,
		//		   R20 , R21 , R22  R23,
		//		]



	public:
		Node(QString name = QString(), Node *parent = nullptr);
		~Node();
		Node(const Node &) = delete;
		Node &operator=(const Node &) = delete;

		bool readXmlfromFile(const QString path);
		bool readXmlfromQDomElement(const QDomElement &element);
		void addChild(QString name, Node *child);

		bool setTranslation(qreal value, Axes axis = X);
		bool setTranslation(qreal tx, qreal ty, qreal tz);

		void setRotation(qreal value, Axes axis = X);
		void setRotation(qreal rx, qreal ry, qreal rz);

		void setTranslationIncrement(qreal value, Axes axis = X);
		void setTranslationIncrement(qreal tx, qreal ty, qreal tz);

		void setRotationIncrement(qreal rx, qreal ry, qreal rz);
		void setRotationIncrement(qreal value, Axes axis = X);

		qreal tx() const { return mTx.getTotalValue(); }
		qreal ty() const { return mTy.getTotalValue(); }
		qreal tz() const { return mTz.getTotalValue(); }
		qreal rx() const { return mRx.getTotalValue(); }
		qreal ry() const { return mRy.getTotalValue(); }
		qreal rz() const { return mRz.getTotalValue(); }

		QVector3D getTranslations() const	{ return QVector3D(tx(),ty(),tz()); }
		QVector3D getRotations() const		{ return QVector3D(rx(),ry(),rz()); }


		QVector3D getPosition(QVector3D pos  = QVector3D());
		QVector3D getAbsolutePosition(QVector3D pos  = QVector3D());
		QVector3D getOrientation();
		QVector3D getAbsoluteOrientation();
		QVector3D getEulerAngleXYZ(arma::Mat<double> transform);

		Transform* findTransformByName(QString name, bool  recursive = false);
		Node* findSmNodeByName(QString name, bool recursive);

	private:
		arma::Mat<double> getAbsoluteTransform();
		arma::Mat<double> getTransform();
		arma::Mat<double> generateTransformMatrix();

		bool parseTag(const QDomElement &element);
		bool parseValues(Node* node, const QDomElement& element);
		bool addAxis(const QDomElement &element, Transform *axis);

};

}




#endif // SMNODE_H
