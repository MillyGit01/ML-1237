#include "InteractiveTable.h"

InteractiveTable::InteractiveTable(QString id, QString command, QObject *parent) :
    QObject(parent), id(id), command(command)
{

}
