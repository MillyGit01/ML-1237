#include "MachineKinematics.h"
#include "MachineIKinematics.h"
#include "MachineKinematicsDefinitions.h"
#include "Node.h"
#include <QFile>
#include <03-DSIplusUtil/LogCompose.h>
#include <QtMath>

namespace Sm {

DSImotorInterface* MachineKinematics::getMotorController() const
{
    return mMotorController;
}

MachineKinematics::MachineKinematics(DSImotorInterface *controller)
    : mMotorController(controller)
{

}

MachineKinematics::~MachineKinematics()
{

}

bool MachineKinematics::readXmlFromFile(QString path)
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
	DSI_LOG_WARNING(TR("%1 - Impossible load kinematics from %2.").arg(this->metaObject()->className()).arg(mPath));

	return false;
}

bool MachineKinematics::readXmlfromQDomElement(const QDomElement& element)
{
	if(element.tagName().compare(TAG_KINEMATICS) != 0)
	{
		DSI_LOG_WARNING(TR("%1: Impossible read Kinematics from xml. First tag is not a Kinmeatics Tag").arg(Q_FUNC_INFO));
		return false;
	}

	QMap<QString,SmNodeLink> nodeLinks;
	bool ok = this->parseXml(element);

	if(ok)
		ok = matchingLinks();
	return ok;
}


bool MachineKinematics::parseXml(const QDomElement &element)
{
	QDomNode n = element.firstChild();
	while(!n.isNull())
	{
		QDomElement e = n.toElement();
		if(!e.isNull())
		{
			QString tagName = e.tagName();

			if(tagName.compare(TAG_MACHINE_IK_KINEMATICS) == 0)
			{
				MachineIKinematics* ik = MachineIKinematics::LoadPlugin(e,this);
				if(!ik)
				{
					DSI_LOG_WARNING(TR("%1 - Impossible load inverse kinematics.").arg(this->metaObject()->className()));
					mNode = nullptr;
					return  false;
				}
				mInverseKinematics = ik;
			}

			if(tagName.compare(TAG_NODE) == 0)
			{
				if(!e.hasAttribute(ATTR_NAME))
				{
					DSI_LOG_WARNING(TR("%1: SmNode haven't got name attributte. Parse aborted.").arg(Q_FUNC_INFO));
					return false;
				}
				QString nodeName = e.attribute(ATTR_NAME);
				if(nodeName.compare("World") == 0)
				{
					mNode = SmNodePtr::create("World");
					if (!mNode->readXmlfromQDomElement(e))
					{
						mNode = nullptr;
						return false;
					}
				}
			}

			if(tagName.compare(TAG_TRANSFORM_LINK) == 0 || tagName.compare(TAG_NODE_LINK) == 0)
			{
				if(!e.hasAttribute(ATTR_NAME) || !e.hasAttribute(ATTR_SOURCE))
				{
					DSI_LOG_WARNING(TR("%1: link hasn't got source or name attributte.").arg(Q_FUNC_INFO));
				}
				else
				{
					QString source = e.attribute(ATTR_SOURCE);
					QString name = e.attribute(ATTR_NAME);
					if(tagName.compare(TAG_NODE_LINK) == 0)
					{
						SmNodeLinkPtr nodeLink = SmNodeLinkPtr(new SmNodeLink(name,source));
						if(e.hasAttribute(ATTR_ATTACH_SENSOR))
						{
							bool ok  = false;
							int val = e.attribute(ATTR_ATTACH_SENSOR).toInt(&ok);
							nodeLink->sensorId  = ok && val > -1 ? val : -1;
							if(e.hasAttribute(ATTR_OFFSET_ORI))
							{
								QString attr = e.attribute(ATTR_OFFSET_ORI);
								if(attr.startsWith("[") && attr.endsWith("]"))
								{
									attr.remove(0,1);
									attr.remove(attr.count() - 1, attr.count());
									qreal x = qDegreesToRadians(attr.section(",",0,0).toDouble());
									qreal y = qDegreesToRadians(attr.section(",",1,1).toDouble());
									qreal z = qDegreesToRadians(attr.section(",",2,2).toDouble());
									nodeLink->offsetOrientation = QVector3D(x,y,z);
								}

							}
						}
						mLinks.nodeLinks.append(nodeLink);
					}
					else if(tagName.compare(TAG_TRANSFORM_LINK) == 0)
					{
						SmTransformLinkPtr transformLink = SmTransformLinkPtr(new TransformLink(name,source));
						if(e.hasAttribute(ATTR_ATTACH_MOTOR))
						{
							bool ok  = false;
							int val = e.attribute(ATTR_ATTACH_MOTOR).toInt(&ok);
							transformLink->motorId  = ok && val > -1 ? val : -1;
							transformLink->motorPosInvert = e.attribute(ATTR_INVERT_SIGN,"false").compare("true", Qt::CaseInsensitive) == 0;
						}
						mLinks.transformLinks.append(transformLink);
					}
				}
			}

		}
		n = n.nextSibling();
	}
	return true;
}

bool MachineKinematics::matchingLinks()
{
	for(int i = 0; i < mLinks.nodeLinks.count(); i++)
	{

		SmNodeLinkPtr currentLink = mLinks.nodeLinks[i];
		Node* node = mNode->findSmNodeByName(currentLink->sourceNodeName,true);
		if(node)
		{
			if(currentLink->sensorId != -1)
			{
				mLinks.sensorLinks.insert(currentLink->sensorId,currentLink);
				currentLink->node = node;
			}
		}
		else
		{
			DSI_LOG_WARNING(TR("%1: Impossible attach sensor to %2.").arg(Q_FUNC_INFO).arg(currentLink->sourceNodeName));
			continue;
		}
	}

	for(int i = 0; i < mLinks.transformLinks.count(); i++)
	{
		SmTransformLinkPtr currentLink = mLinks.transformLinks[i];
		Transform* transform = mNode->findTransformByName(currentLink->sourceTransformName,true);
		if(transform)
		{
			if(currentLink->motorId != -1)
			{
				mLinks.motorLinks.insert(currentLink->motorId,currentLink);
				transform->setInvertIncrement(currentLink->motorPosInvert);
				transform->SetOffset(currentLink->motorPosOffset);
				currentLink->transform = transform;
			}
		}
		else
		{
			DSI_LOG_WARNING(TR("%1: Impossible attach motor to %2.").arg(Q_FUNC_INFO).arg(currentLink->sourceTransformName));
			return false;
		}
	}

	return true;
}

bool MachineKinematics::getSensorPosition(int id, QVector3D &position, QVector3D point)
{
	int keys = mLinks.sensorLinks.count(id);
	if(keys != 1)
	{
		QString str =  ((keys < 1) ? QString("%1: Sensor key doesnt find") : QString("%1: Various keys with the same id"));
		DSI_LOG_WARNING(TR(str.toStdString().c_str()).arg(Q_FUNC_INFO));
		return false;
	}
	position = mLinks.sensorLinks[id]->node->getAbsolutePosition(point);
	return true;
}


bool MachineKinematics::getSensorOrientation(int id, QVector3D &orientation, bool degrees)
{
	int keys = mLinks.sensorLinks.count(id);
	if(keys != 1)
	{
		QString str = ((keys < 1) ? QString("%1: Sensor key doesnt find") : QString("%1: Various sensor keys with the same id"));
		DSI_LOG_WARNING(TR(str.toStdString().c_str()).arg(Q_FUNC_INFO));
		return false;
	}
	orientation = mLinks.sensorLinks[id]->node->getAbsoluteOrientation();
	orientation += mLinks.sensorLinks[id]->offsetOrientation;

	if(degrees)
	{
		orientation.setX(qRadiansToDegrees(orientation.x()));
		orientation.setY(qRadiansToDegrees(orientation.y()));
		orientation.setZ(qRadiansToDegrees(orientation.z()));
	}
	return true;
}

bool MachineKinematics::getIK(int sensorId, QVector3D pos, QVector3D ori, QVector3D standOff, QMap<int, qreal>& motorsPosition)
{
	if(!mInverseKinematics)
	{
		DSI_LOG_WARNING(TR("%1 - Inverse kinematics has not been implemented!").arg(this->metaObject()->className()));
		return false;
	}

	return mInverseKinematics->getIK(sensorId,pos,ori,standOff,motorsPosition);
}


bool MachineKinematics::setMotorPositions(QMap<int, qreal> positions,bool toRadians)
{
	bool ok = true;
	QList<int> keys = positions.keys();
	QList<double> values = positions.values();
	for(int i = 0; i < positions.count(); i++)
	{
		int toFind = keys.at(i);
		qreal toSet = values.at(i);
		int foundkeys = mLinks.motorLinks.contains(toFind);
		if(foundkeys != 1)
		{
			QString str =  ((foundkeys < 1) ? QString("%1: Motor key doesnt find") : QString("%1: Various motor keys with the same id"));
			DSI_LOG_WARNING(TR(str.toStdString().c_str()).arg(Q_FUNC_INFO));
			return false;
		}
		if(mLinks.motorLinks[toFind]->transform->type() == Transform::ROTATION && toRadians)
			toSet = qDegreesToRadians(toSet);

		ok &= mLinks.motorLinks[toFind]->transform->setIncrement(toSet);
	}
	return ok;
}

bool MachineKinematics::attachMotorController(DSImotorInterface *controller)
{
	if(mMotorController)
		DSI_LOG_WARNING(TR("%1: Attached another motor controller").arg(Q_FUNC_INFO));
	mMotorController = controller;
	return true;
}


}














