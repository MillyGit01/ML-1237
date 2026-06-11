#include "MachineAction.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <QDir>
#include <QLibrary>

#define ATTR_NAME "name"

typedef Sm::MachineAction* (*CreateAction)(Sm::MachineSequence*,Sm::MachineEntity*);

Sm::MachineAction *Sm::MachineAction::LoadPlugin(const QString& pluginType, const QString& pluginPath, Sm::MachineSequence *machine, Sm::MachineEntity *entity)
{
	QLibrary* plugin = new QLibrary(pluginPath + QDir::separator() + pluginType);
	if(!plugin->load())
	{
		DSI_LOG_WARNING(TR("Impossible load plugin %1. Error: %2").arg(pluginType).arg(plugin->errorString()));
		return nullptr;
	}
	CreateAction nc = (CreateAction)(plugin->resolve("NewAction"));
	if(!nc)
	{
		DSI_LOG_WARNING(TR("Measurement was't loaded. NewAction() method found"));
		return nullptr;
	}
	MachineAction* m = nc(machine,entity);

	if(!m)
	{
		DSI_LOG_WARNING(TR("Action was't created. Error unknowed"));
		return nullptr;
	}
	return m;
}

Sm::MachineAction *Sm::MachineAction::LoadPlugin(QDomElement &e, QString pluginsPath, Sm::MachineSequence* machine, Sm::MachineEntity *entity)
{
	if(!e.hasAttribute(ATTR_NAME))
	{
		DSI_LOG_WARNING(TR("%1: Action tag hasn't got name attributte.").arg(Q_FUNC_INFO));
		return nullptr;
	}

	MachineAction* m = MachineAction::LoadPlugin(e.attribute(ATTR_NAME),pluginsPath,machine,entity);

	return m;
}
