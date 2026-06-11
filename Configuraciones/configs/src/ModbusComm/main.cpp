#include "ModbusCommUI.h"
#include "ModbusComm.h"
#include <QApplication>
#include <04-Xml/procesaconfiguracionxml.h>
#include "NissanCore.h"
#include "NissanCoreUi.h"
#include <QDebug>
#include <QMessageBox>
#include <QString>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    if(argc < 2)
    {
        QMessageBox::warning(NULL, "Config file not found", "Configuration file was not passed as param, please pass it as a param of the application");
        exit(0);
    }
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->LoadFile(argv[1]);

    QString path;
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("ModbusFile#Configuration",&path);

    ModbusComm comm(path);

    NissanCore core(&comm);
    NissanCoreUi ui(&core);
    ui.show();
    return a.exec();
}
