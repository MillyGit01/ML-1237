
#include <QApplication>
#include <QMessageBox>
#include <04-Xml/procesaconfiguracionxml.h>
#ifdef _IDM_CORE_OLD_
#include "IdmCoreOld.h"
#else
#include "IdmCore.h"
#endif
#include <ModbusComm/ModbusComm.h>
#include <QWidget>
#include <SmMachine/Machine/MeasurementPool.h>

#include <17-AtSensor/SpinAtScan/SpinAtScan.h>

int main(int argc, char *argv[])
{
  QApplication a(argc, argv);

     if(argc < 2)
    {
        QMessageBox::warning(nullptr, "Config file not found", "Configuration file was not passed as param, please pass it as a param of the application");
        exit(0);
    }

    if(CProcesaConfiguracionXml::factoryProcesaConfiguracion()->LoadFile(argv[1]))
    {
        QMessageBox::warning(nullptr, "Impossible load general configuration xml", "Configuration file was not passed as param, please pass it as a param of the application");
        exit(0);
    }

    ModbusComm::factory()->connectDevice();
    QThread commThread;
    commThread.start(QThread::LowPriority);
    ModbusComm::factory()->moveToThread(&commThread);
    QThread::msleep(1000);
    QString machineFile;
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("MachineConfig#General#Configuration",&machineFile);
    IdmCore m(machineFile.toStdString().c_str());
    m.getUI(nullptr)->show();
	QThread::msleep(1000);
	QMap<int,QString> scripts = m.getAvailableScripts();
	if(!scripts.count())
		return 1;
    m.setScript(1);
    m.initialize();
	m.startMachine();
    return a.exec();
}
