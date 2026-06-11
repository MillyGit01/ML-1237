#include "MachineIKinematics.h"
#include "MachineKinematics.h"
#include <QLibrary>
#include <QDir>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include "MachineKinematicsDefinitions.h"

namespace Sm {

MachineIKinematics::MachineIKinematics(MachineKinematics* kinematics)
	: QObject(), mKinematics(kinematics)
{

}

typedef MachineIKinematics* (*CreateMachineIKinematics)(Sm::MachineKinematics*);
MachineIKinematics* MachineIKinematics::LoadPlugin(const QString& pluginType, const QString& pluginPath, MachineKinematics* kinematics)
{
	QLibrary* plugin = new QLibrary(pluginPath + QDir::separator() + pluginType);
	if(!plugin->load())
	{
		DSI_LOG_WARNING(TR("%Impossible load plugin %1. Error: %2").arg(pluginType).arg(plugin->errorString()));
		return nullptr;
	}
	CreateMachineIKinematics nc = (CreateMachineIKinematics)(plugin->resolve("NewIK"));
	if(!nc)
	{
		DSI_LOG_WARNING(TR("MachineIKinematics was't loaded. NewIK() method found"));
		return nullptr;
	}
	MachineIKinematics* ik = nc(kinematics);
	if(!ik)
	{
		DSI_LOG_WARNING(TR("MachineIKinematics was't created. Error unknowed"));
		return nullptr;
	}
	return ik;
}

MachineIKinematics* MachineIKinematics::LoadPlugin(QDomElement& element, MachineKinematics* kinematics)
{
	MachineIKinematics* ik = nullptr;
	if(element.tagName().compare(TAG_MACHINE_IK_KINEMATICS) != 0)
	{
		DSI_LOG_WARNING(TR("MachineIKinematics -  Tag name mismatch with  %2").arg(TAG_MACHINE_IK_KINEMATICS));
		return nullptr;
	}

	QString path, type;
	QDomNode n = element.firstChild();
	while(!n.isNull())
	{
		QDomElement e = n.toElement();
		if(e.tagName().compare(TAG_MACHINE_IK_KINEMATICS_TYPE) == 0)
			type = e.text();
		if(e.tagName().compare(TAG_MACHINE_IK_KINEMATICS_PATH) == 0)
			path = e.text();
		n = n.nextSibling();
	}

	ik =  MachineIKinematics::LoadPlugin(type,path,kinematics);
	if(!ik)
	{
		DSI_LOG_WARNING(TR("MachineIKinematics - Inverse kinematics load failed."));
		return nullptr;
	}
	return ik;
}

};


