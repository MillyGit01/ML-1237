#ifndef MACHINEIKINEMATICS_H
#define MACHINEIKINEMATICS_H
#include <QMap>
#include <QObject>
#include <QVector3D>
#include <QDomElement>


namespace Sm {

class MachineKinematics;
class MachineIKinematics : public QObject
{
		Q_OBJECT
	protected:
		MachineKinematics* mKinematics = nullptr;

	public:
		MachineIKinematics(MachineKinematics* kinematics);
		void setKinematics(MachineKinematics*  kinematics) { mKinematics = kinematics; }

		virtual bool getIK(const int& sensorId, const QVector3D&  targetPos , const QVector3D&  targetOri, const QVector3D&  standOff, QMap<int,qreal>& motorsPosition) = 0;
		static MachineIKinematics* LoadPlugin(const QString&  pluginType, const QString&  pluginPath, MachineKinematics* kinematics);
		static MachineIKinematics* LoadPlugin(QDomElement& element, MachineKinematics* kinematics);

};
}

#endif // MACHINEIKINEMATICS_H
