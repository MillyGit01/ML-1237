#include <QApplication>
#include <QMessageBox>
#include <04-Xml/procesaconfiguracionxml.h>
#include "DpiSlotsDetectorUI.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    if(argc < 2)
    {
        QMessageBox::warning(NULL, "Config file not found", "Configuration file was not passed as param, please pass it as a param of the application");
        exit(0);
    }
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->LoadFile(argv[1]);

	DpiSlotsDetectorUI detector;
	detector.show();

    return a.exec();
}
