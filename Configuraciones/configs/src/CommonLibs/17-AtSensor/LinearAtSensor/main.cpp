#include "LinearAtSensor.h"
#include <04-Xml/procesaconfiguracionxml.h>
#include <17-AtSensor/AtSensorBase/AtSensorParameters.h>
#include "03-DSIplusUtil/LogCompose.h"
#include <QApplication>
#include <QMessageBox>
#include <QDebug>
#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QObject>
#include <QDateTime>
#include "LinearAtSensorGui.h"
#include <15-DSIsensorConcurrentInterface/DSIscanConcurrent.h>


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

	LinearAtSensor at(argv[2]);
	at.initialize();
	at.setParam("scan::0::CropWidth","300");
	at.setParam("scan::0::CropOffset","500");
	at.setParam("scan::1::CropWidth","333");
	at.setParam("scan::1::CropOffset","800");

	LinearAtSensorGui gui(&at);

	//at.getUI(nullptr)->show();
	gui.show();
	return a.exec();
}
