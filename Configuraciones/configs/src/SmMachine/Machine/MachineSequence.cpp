#include "MachineSequence.h"
#include "MachineEntity.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <QFile>
#define TAG_ENTITIES "Entities"
#define TAG_ENTITY  "Entity"
#define TAG_DATA_FOLDER "DataFolder"

#define ATTR_NAME "name"
#define ATTR_ORDER "order"
#define ATTR_TYPE "type"

using namespace  Sm;

MachineSequence::MachineSequence(Machine* machine, QString sequenceFile)
	: mParentMachine(machine)
{
	if(!sequenceFile.isEmpty())
		readFile(sequenceFile);
}

bool MachineSequence::readFile(QString path)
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
				DSI_LOG_1(TR("Sequence loaded succesful!"));
				return true;
			}
		}

		return false;
	}

bool MachineSequence::readXmlfromQDomElement(const QDomElement& element)
	{
		if(element.tagName().compare(TAG_ENTITIES) != 0)
		{
			DSI_LOG_WARNING(TR("%1: Impossible read entities from xml. First tag is not a Entities Tag").arg(Q_FUNC_INFO));
			return false;
		}

		if(!element.hasAttribute(ATTR_NAME))
		{
			DSI_LOG_WARNING(TR("%1: Impossible read entities from xml. Entity tag doesnt have name attribute.").arg(Q_FUNC_INFO));
			return false;
		}
		bool ok = this->parseXml(element);

		return ok;
}

bool MachineSequence::parseXml(const QDomElement &element)
{
	QDomNode n = element.firstChild();
	while(!n.isNull())
	{
		QDomElement e = n.toElement();
		if(!e.isNull())
		{
			QString tagName = e.tagName();
			if(tagName.compare(TAG_DATA_FOLDER) == 0)
			{
				mDataFolder = e.text();
			}
			else if(tagName.compare(TAG_ENTITY) == 0)
			{
				if(!e.hasAttribute(ATTR_NAME) || !e.hasAttribute(ATTR_TYPE)|| !e.hasAttribute(ATTR_ORDER))
				{
					DSI_LOG_WARNING(TR("%1: Entity tag hasn't got name, type or order attributte. Parse aborted.").arg(Q_FUNC_INFO));
					releaseEntities();
					return false;
				}
				MachineEntityPtr entity = MachineEntityPtr(new MachineEntity(GENERIC_ENTITY_TYPE,this));		// TODO Aquí cargar como plugin más adelante
				if(!entity->parseXml(e))
				{
					releaseEntities();
					return false;
				}

				if(mEntities.contains(entity->order()))
				{
					DSI_LOG_WARNING(TR("%1: Two entities with the same order attribute. Parse aborted.").arg(Q_FUNC_INFO));
					releaseEntities();
					return false;
				}
				mEntities.insert(entity->order(),entity);
			}
		}
		n = n.nextSibling();
	}

	int count = mEntities.count();
	for(int i = 0; i < count; i++)
	{
		if(!mEntities.keys().contains(i))
		{
			DSI_LOG_WARNING(TR("%1: Attributes \"order\"  must to start ar zero and be consecutive numbers. Parse aborted.").arg(Q_FUNC_INFO));
			releaseEntities();
			return false;
		}
	}

	mLoaded = true;
	return true;
}

MachineEntityPtr MachineSequence::entity(int it)
{
	if(!mEntities.contains(it))
		return nullptr;
	return mEntities[it];
}

void MachineSequence::releaseEntities()
{
	mEntities.clear();
}



