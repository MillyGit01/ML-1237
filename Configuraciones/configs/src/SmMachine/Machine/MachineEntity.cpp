#include "MachineEntity.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include "MachineAction.h"

#define ATTR_NAME "name"
#define ATTR_TYPE "type"
#define ATTR_ORDER "order"
#define ATTR_FILTER_ZEROS "filter_zeros"
#define ATTR_SAVE "save"

using namespace Sm;

MachineEntity::MachineEntity(MachineEntityType type, MachineSequence* seq)
	:   mType(type), mSeqParent(seq)
{
	CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("PluginActionsPath#General#Configuration",&mActionsPluginsPath); //TODO: Cargar de otra manera, no me gusta
}


bool MachineEntity::parseXml(const QDomElement &element)
{
	if(!element.hasAttribute(ATTR_NAME) || !element.hasAttribute(ATTR_TYPE))
	{
		DSI_LOG_WARNING(TR("%1 - Impossible load entity. Missing attribute %2 or %3")
						.arg(this->metaObject()->className(),ATTR_NAME,ATTR_TYPE));
		return false;
	}

	mName = element.attribute(ATTR_NAME);
	mType = element.attribute(ATTR_TYPE);
	mOrder= element.attribute(ATTR_ORDER,"-1").toInt();
	mSave= element.attribute(ATTR_SAVE,"false").compare("true",Qt::CaseInsensitive) == 0;

	QDomNode n = element.firstChild();
	bool ok = true;

	while(!n.isNull() && ok)
	{
		QDomElement e = n.toElement();

		if(!e.isNull() && ok && e.tagName().compare("Action") == 0)
		{
			MachineActionPtr action = parseAction(e);
			if(action.isNull())
			{
				ok = false;
				break;
			}
			bool lock = !(e.attribute("lock","true").compare("false",Qt::CaseInsensitive) == 0);
			int timeout = e.attribute("timeout","5000").toInt();
			action->configure(lock,timeout);
			mActions.append(action);
		}
		n = n.nextSibling();
	}

	if(!ok)
	{
		DSI_LOG_WARNING(TR("Entity %1 parse failed.").arg(mName));
		return false;
	}
	mLoaded = true;
	return true;
}

void MachineEntity::calculate()
{
	mEntityCalculating = true;
	QElapsedTimer el;
	el.start();
	bool ok = true;

	// Se espera a que los escaneos terminen sus cálculos
	while(!scansReady())
	{
		if(el.elapsed() > 60000)
		{
			ok = false;
			break;
		}
		QThread::msleep(10);
	}

	if(!ok)
	{
		DSI_LOG_WARNING(TR("Entity %1 calculates failed. Scan calculations are not finished. ").arg(mName));
		mEntityCalculating = false;
		mEntityReady = false;
		return;
	}
	// Aquí despues llamar a la derivada


	mEntityCalculating = false;
	mEntityReady = true;
}

void MachineEntity::abort()
{
	if(isCalculating())
	{
		//TODO: aqui gestionar la parada del hilo de calculos
	}

	int scansCount = mScans.count();
	for(int i = 0; i < scansCount; i++ )
		mScans[i]->abort();
}

bool MachineEntity::scansReady()
{
	int scansCount = mScans.count();
	bool ok = true;
	for(int i = 0; i < scansCount; i++ )
		ok &= mScans[i]->isReady();
	return ok;
}


MachineActionPtr MachineEntity::parseAction(QDomElement &e)
{
	MachineActionPtr action;
	action = MachineActionPtr(MachineAction::LoadPlugin(e,mActionsPluginsPath,mSeqParent,this));

	if(action.isNull())
		return nullptr;

	if(!action->loadFromXml(&e))
	{
		DSI_LOG_WARNING(TR("%1 - Failed load action %2 from xml").arg(this->metaObject()->className()).arg(action->name()));
		return nullptr;
	}

	return action;
}


