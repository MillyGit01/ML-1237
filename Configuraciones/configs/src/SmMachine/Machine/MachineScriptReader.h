#ifndef MACHINESCRIPTREADER_H
#define MACHINESCRIPTREADER_H

#include <QStringList>
#include "MachineSequence.h"
#include "MeasurementPool.h"
namespace Sm
{
class MachineScriptReader
{
	public:
		static QMap<int, QString> getAvailableScripts(QString path);
		static bool loadScript(int id, QString scriptsFolder,Machine* parent, MachineSequencePtr& seq, MeasurementPoolPtr& meas);
		static bool loadScript(QString scriptName,  QString scriptsFolder,Machine* parent, MachineSequencePtr& seq, MeasurementPoolPtr& meas);
		static bool checkscript(QString scriptName,  QString scriptsFolder,Machine* parent);
		static bool checkscript(int id,  QString scriptsFolder,Machine* parent);
		static bool generateMeas(MeasurementPool* pool, QString path = QString());
};
}
#endif // MACHINESCRIPTREADER_H
