#ifndef INTERACTIVETABLE_H
#define INTERACTIVETABLE_H

#include <QObject>

/**
 * @brief The InteractiveTable class
 * Maneja las tablas interactivas. Si se clica una fila en una tabla de este tipo, el cliente mandará un comando al servidor.
 */
class InteractiveTable : public QObject
{
    Q_OBJECT

public:
    InteractiveTable(QString id, QString comando, QObject *parent = nullptr);
    ~InteractiveTable(){}

    QString GetId() const {return this->id;}
    QString GetCommand() const {return this->command;}

private:
    QString id;
    QString command;
};

#endif // INTERACTIVETABLE_H
