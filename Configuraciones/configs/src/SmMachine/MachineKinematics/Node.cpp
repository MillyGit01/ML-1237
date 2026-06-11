#include "Node.h"
#include <QDomDocument>
#include <QFile>
#include <QDebug>
#include <03-DSIplusUtil/LogCompose.h>

#define TAG_NODE "SmNode"

namespace Sm {

Node::Node(QString name, Node* parent)
	: mNodeName(name), mParent(parent)
{
	if(parent)
		parent->addChild(name,this);
	rotMatrix[X] = arma::Mat<double>(4,4);
	rotMatrix[Y] = arma::Mat<double>(4,4);
	rotMatrix[Z] = arma::Mat<double>(4,4);
	rotMatrix[X].eye();
	rotMatrix[Y].eye();
	rotMatrix[Z].eye();
	mTransformMatrix = arma::Mat<double>(4,4);
	mTransformMatrix.eye();
}

Node::~Node()
{
	qDeleteAll(mChildren);
	mChildren.clear();
}

bool Node::readXmlfromFile(const QString path)
{
	QFile file(path);
	if (file.open(QIODevice::ReadOnly))
	{
		QDomDocument doc;
		doc.setContent(file.readAll());
		QDomElement docElem = doc.documentElement();
		bool ok = readXmlfromQDomElement(docElem);
		file.close();
		if(ok)
		{
			mPath = path;
			return true;
		}
	}
	return false;
}

bool Node::readXmlfromQDomElement(const QDomElement& element)
{
	if(element.tagName().compare(TAG_NODE) != 0)
	{
		DSI_LOG_WARNING(TR("%1: Impossible read Node from xml. first tag is not SmNode").arg(Q_FUNC_INFO));
		return false;
	}
	if(!this->mNodeName.isEmpty())
	{
		if(element.attribute(ATTR_NAME).compare(this->mNodeName,Qt::CaseSensitive) != 0)
		{
			DSI_LOG_WARNING(TR("%1: Impossible read Node from xml. Tag name is different from expected").arg(Q_FUNC_INFO));
			return false;
		}
	}
	else
	{
		this->mNodeName = element.attribute(ATTR_NAME);
	}

	bool ok = this->parseTag(element);
	return ok;
}

bool Node::parseTag(const QDomElement &element)
{
	QDomNode n = element.firstChild();
	while(!n.isNull())
	{
		QDomElement e = n.toElement();
		if(!e.isNull())
		{
			if(e.tagName().compare(TAG_NODE) == 0)
			{
				if(!e.hasAttribute(ATTR_NAME))
				{
					DSI_LOG_WARNING(TR("%1: SmNode haven't got name attributte. Parse aborted.").arg(Q_FUNC_INFO));
					return false;
				}
				QString nodeName = e.attribute(ATTR_NAME);

				if(mChildren.contains(nodeName))
				{
					DSI_LOG_WARNING(TR("%1: Two or more nodes with the same name.").arg(Q_FUNC_INFO));
					return false;
				}
				Node* child = new Node(nodeName,this);

				if(!parseValues(child,e))
					return false;

				if(e.hasChildNodes() && !child->parseTag(e))
					return false;

				mChildren.insert(nodeName,child);
			}
		}
		n = n.nextSibling();
	}
	return true;
}

bool Node::parseValues(Node* node, const QDomElement &element)
{
	if(!element.hasChildNodes())
		return true;

	QDomNode n = element.firstChild();
	bool ok;
	while(!n.isNull())
	{
		QDomElement e = n.toElement();
		if(!e.isNull())
		{
			if(e.tagName().compare(TAG_TX) == 0)
				ok = addAxis(e,&node->mTx);
			else if(e.tagName().compare(TAG_TY) == 0)
				ok = addAxis(e,&node->mTy);
			else if(e.tagName().compare(TAG_TZ) == 0)
				ok = addAxis(e,&node->mTz);
			else if(e.tagName().compare(TAG_RX) == 0)
				ok =addAxis(e,&node->mRx);
			else if(e.tagName().compare(TAG_RY) == 0)
				ok = addAxis(e,&node->mRy);
			else if(e.tagName().compare(TAG_RZ) == 0)
				ok = addAxis(e,&node->mRz);
			if(!ok)
				return false;
		}
		n = n.nextSibling();
	}
	return true;
}

bool Node::addAxis(const QDomElement& element,Transform* transform)
{
	Transform t;
	if(t.parseXml(element))
	{
		*transform = t;
		return true;
	}
	return false;
}

void Node::addChild(QString name, Node *child)
{
	if(!child)
		return;
	this->mChildren.insert(name,child);
}

arma::Mat<double> Node::generateTransformMatrix()
{
	rotMatrix[X].at(1,1) = cos(mRx.getTotalValue());
	rotMatrix[X].at(1,2) = -sin(mRx.getTotalValue());
	rotMatrix[X].at(2,1) = sin(mRx.getTotalValue());
	rotMatrix[X].at(2,2) = cos(mRx.getTotalValue());

	rotMatrix[Y].at(0,0) = cos(mRy.getTotalValue());
	rotMatrix[Y].at(0,2) = sin(mRy.getTotalValue());
	rotMatrix[Y].at(2,0) = -sin(mRy.getTotalValue());
	rotMatrix[Y].at(2,2) = cos(mRy.getTotalValue());

	rotMatrix[Z].at(0,0) = cos(mRz.getTotalValue());
	rotMatrix[Z].at(0,1) = -sin(mRz.getTotalValue());
	rotMatrix[Z].at(1,0) = sin(mRz.getTotalValue());
	rotMatrix[Z].at(1,1) = cos(mRz.getTotalValue());

	mTransformMatrix.zeros();
	mTransformMatrix = rotMatrix[X] * rotMatrix[Y] * rotMatrix[Z];
	mTransformMatrix.at(0,3) = mTx.getTotalValue();
	mTransformMatrix.at(1,3) = mTy.getTotalValue();
	mTransformMatrix.at(2,3) = mTz.getTotalValue();
	mTransformMatrix.at(3,3) = 1;
	return mTransformMatrix;
}

arma::Mat<double> Node::getTransform()
{
	this->generateTransformMatrix();
	return mTransformMatrix;
}

arma::Mat<double> Node::getAbsoluteTransform()
{
	arma::Mat<double> matrix(4,4);
	matrix.eye();

	if(mParent)
		matrix = mParent->getAbsoluteTransform();

	this->generateTransformMatrix();

	matrix *= this->mTransformMatrix;

	return matrix;
}

QVector3D Node::getPosition(QVector3D pos)
{
	arma::colvec point(4);
	point.at(0) = double(pos.x());
	point.at(1) = double(pos.y());
	point.at(2) = double(pos.z());
	point.at(3) = 1.0;
	arma::colvec res = getTransform() * point;
	QVector3D result(float(res.at(0)), float(res.at(1)), float(res.at(2)));
	return result;
}

QVector3D Node::getAbsolutePosition(QVector3D pos)
{
	arma::colvec point(4);
	point.at(0) = double(pos.x());
	point.at(1) = double(pos.y());
	point.at(2) = double(pos.z());
	point.at(3) = 1.0;
	arma::Mat<double> absTransform = getAbsoluteTransform();
	arma::colvec res = absTransform * point;
	QVector3D result(float(res.at(0)), float(res.at(1)), float(res.at(2)));
	return result;
}

QVector3D Node::getOrientation()
{
	return getEulerAngleXYZ(mTransformMatrix);
}

QVector3D Node::getAbsoluteOrientation()
{
	return getEulerAngleXYZ(getAbsoluteTransform());
}

QVector3D Node::getEulerAngleXYZ(arma::Mat<double> transform)
{
	// Euler angles from matrix tranform (ZYX) -> see matlab function rotm2eul()
	qreal eulx, euly, eulz;

	if(qFuzzyCompare(transform.at(2,0),1))
	{
		eulz = atan2(-transform.at(1,2), transform.at(1,1));
		euly = -M_PI/2;
		eulx = 0;
	}
	else if(qFuzzyCompare(transform.at(2,0),-1))
	{
		eulz = -atan2(-transform.at(1,2), transform.at(1,1));
		euly = M_PI/2;
		eulx = 0;
	}
	else
	{
		eulz= atan2(transform.at(1,0), transform.at(0,0));
		euly = asin(-transform.at(2,0));
		eulx = atan2(transform.at(2,1), transform.at(2,2));
	}
	QVector3D out(eulx,euly,eulz);
	return out;
}

void Node::setRotation(qreal value, Axes axis)
{
	switch (axis)
	{
		case X:
			mRx.setValue(value);
			break;
		case Y:
			mRy.setValue(value);
			break;
		case Z:
			mRz.setValue(value);
			break;
	}
}

void Node::setRotation(qreal rx, qreal ry, qreal rz)
{
	setRotation(rx,X);
	setRotation(ry,Y);
	setRotation(rz,Z);
}

bool Node::setTranslation(qreal value, Axes axis)
{
	switch (axis)
	{
		case X:
			mRx.mValue = value;
			break;
		case Y:
			mRy.mValue = value;
			break;
		case Z:
			mRz.mValue = value;
			break;
	}
	return true;
}

bool Node::setTranslation(qreal tx, qreal ty, qreal tz)
{
	setTranslation(tx,X);
	setTranslation(ty,Y);
	setTranslation(tz,Z);
	return true;
}


void Node::setTranslationIncrement(qreal value, Axes axis)
{
	switch (axis)
	{
		case X:
			mRx.mValue = value;
			break;
		case Y:
			mRy.mValue = value;
			break;
		case Z:
			mRz.mValue = value;
			break;
	}
}

void Node::setTranslationIncrement(qreal tx, qreal ty, qreal tz)
{
	setTranslationIncrement(tx,X);
	setTranslationIncrement(ty,Y);
	setTranslationIncrement(tz,Z);
}

void Node::setRotationIncrement(qreal value, Axes axis)
{
	switch (axis)
	{
		case X:
			mRx.mIncrement = value;
			break;
		case Y:
			mRy.mIncrement = value;
			break;
		case Z:
			mRz.mIncrement = value;
			break;
	}
}


void Node::setRotationIncrement(qreal rx, qreal ry, qreal rz)
{
	setRotationIncrement(rx,X);
	setRotationIncrement(ry,Y);
	setRotationIncrement(rz,Z);
}


Transform* Node::findTransformByName(QString name, bool  recursive)
{
	if(mTx.mName.compare(name,Qt::CaseSensitive) == 0)
		return &mTx;
	if(mTy.mName.compare(name,Qt::CaseSensitive) == 0)
		return &mTy;
	if(mTz.mName.compare(name,Qt::CaseSensitive) == 0)
		return &mTz;
	if(mRx.mName.compare(name,Qt::CaseSensitive) == 0)
		return &mRx;
	if(mRy.mName.compare(name,Qt::CaseSensitive) == 0)
		return &mRy;
	if(mRz.mName.compare(name,Qt::CaseSensitive) == 0)
		return &mRz;

	Transform* transform = nullptr;
	if(recursive)
	{
		for(int i = 0; i < mChildren.count(); i++)
		{
			transform = mChildren.values()[i]->findTransformByName(name,recursive);
			if(transform)
				break;
		}
	}
	return transform;
}

Node* Node::findSmNodeByName(QString name, bool recursive)
{
	if(this->mNodeName.compare(name,Qt::CaseSensitive) == 0)
		return this;
	Node* node = nullptr;
	if(recursive)
	{
		for(int i = 0; i < mChildren.count(); i++)
		{
			node = mChildren.values()[i]->findSmNodeByName(name,recursive);
			if(node)
				break;
		}
	}

	return node;
}

}

