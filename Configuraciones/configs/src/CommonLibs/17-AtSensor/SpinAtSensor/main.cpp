#include <QApplication>
#include <QMessageBox>
#include <04-Xml/procesaconfiguracionxml.h>
#include "SpinAtSensor.h"
#include <17-AtSensor/AtSensorBase/AtSensorParameters.h>
#include <QDebug>
#include<QWidget>

int main(int argc, char *argv[])
{
    qRegisterMetaType<QVector<int>>("QVector<int>"); //saltaba un error al poner un log

    QApplication a(argc, argv);

    if(argc < 2)
    {
        QMessageBox::warning(NULL, "Config file not found", "Configuration file was not passed as param, please pass it as a param of the application");
        exit(0);
    }
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->LoadFile(argv[1]);

	QVector3D p, o(90,15,0);
    QString sensorPath;
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Sensor#General#Configuration",&sensorPath);
    SpinAtSensor at(sensorPath.toStdString().c_str());
	at.setScanName("PruebasCtt_1500,02_270");
    at.initialize();
    at.setOutputRawFilePath("/home/developer/tmp/Pruebas/");

	at.setParam("Cust::AoiHeight","100");
	at.setParam("Cust::AoiOffsetY","490");
	at.setParam("Std::LightBrightness","100");
	at.setParam("Std::ExposureTime","300");

	//at.setParam("Cust::FramePeriod","0");

    at.startAcquisition(p,o);
   // QThread::msleep(5000);

    at.getUI(nullptr)->show();
    return a.exec();
}
