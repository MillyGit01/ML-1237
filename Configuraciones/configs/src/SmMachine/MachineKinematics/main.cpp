
#include <QApplication>
#include <04-Xml/procesaconfiguracionxml.h>
#include <QMessageBox>
#include "MachineKinematics.h"
#include <QDebug>

#define degrees2Radians(angleDegrees) (angleDegrees * M_PI / 180.0)
#define radians2Degrees(angleRadians) (angleRadians * 180.0 / M_PI)


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

	if(argc < 2)
    {
        QMessageBox::warning(NULL, "Config file not found", "Configuration file was not passed as param, please pass it as a param of the application");
        std::cout << "No se ha indicado el archivo de configuración" << std::endl;
        exit(0);
    }

	if(CProcesaConfiguracionXml::factoryProcesaConfiguracion()->LoadFile(QString(argv[1])))
		return 0;
    QVector3D p,o;

    Sm::SmKinematicsPtr k = Sm::SmKinematicsPtr::create();
	k->readXmlFromFile(argv[2]);


	qreal x = 240;
	qreal z = 67;
	qreal s = 51;

    QMap<int,qreal> positions;
	positions.insert(1,x);
	positions.insert(2,z);
	positions.insert(3,s);

	k->setMotorPositions(positions,true);
	k->getSensorPosition(1,p,QVector3D(0,0,-106));
	k->getSensorOrientation(1,o);

    return a.exec();
}
