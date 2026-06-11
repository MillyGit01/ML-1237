#include <QApplication>
#include <QMessageBox>
#include <04-Xml/procesaconfiguracionxml.h>
#include <15-DSIsensorConcurrentInterface/DSIsensorConcurrentInterface.h>
#include <QDebug>
#include "DpiEccentricityCalculator.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    if(argc < 2)
    {
        QMessageBox::warning(NULL, "Config file not found", "Configuration file was not passed as param, please pass it as a param of the application");
        exit(0);
    }
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->LoadFile(argv[1]);

    auto scan = DSIscanConcurrent::NewScanFromFile("/home/developer/tmp/disco_29031_CAB_pegote/e2_pista.scan");

	DpiEccentricityCalculator plane("Pista");
    QMap<QString,QString> options;
    options.insert("rmin","100");
    options.insert("rmax","142");
    options.insert("zmin","40");
    options.insert("zmax","48");
    plane.setOptions(options);
    plane.setDebugPath("/home/developer/tmp/debug");
    plane.enableDebug();
    plane.setRequiredScans(QStringList() << "e2_pista");
    plane.startCalculate(QList<SensorScanPtr>() << SensorScanPtr(scan));
    return a.exec();
}
