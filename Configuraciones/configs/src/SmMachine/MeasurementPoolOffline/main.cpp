
#include <QApplication>
#include <QMessageBox>
#include <04-Xml/procesaconfiguracionxml.h>
#include "MeasurementPoolOffline.h"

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

    Sm::MeasurementPoolOffline m;
    m.show();
    return a.exec();
}
