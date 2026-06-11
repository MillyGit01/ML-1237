#ifndef MODBUSCOMMSETTINGS_H
#define MODBUSCOMMSETTINGS_H

#include <QtSerialPort/QSerialPort>

union FLOATB
{
    float val;
    short valShort[2];
    char valByte[4];
};

enum ModbusType{ TCP, SERIAL };

struct ModbusCommSettings
{
    ModbusType type = TCP;

    QString xmlConfigPath;

    QString ip = "127.0.0.1";
    int port = 502;


    QString portName;
    int parity = QSerialPort::EvenParity;
    int baud = QSerialPort::Baud19200;
    int dataBits = QSerialPort::Data8;
    int stopBits = QSerialPort::OneStop;
    int responseTime = 1000;
    int numberOfRetries = 3;
    int serverAddress = 0;

    bool scanEnable = false;
    int timeoutScan_ms = 100;

    int coilsInitAddress = 0;
    int coilsCount = 0;

    int discreteInputsAddress = 0;
    int discreInputsCount= 0;

    int inputRegistersAddress= 0;
    int inputRegistersCount= 0;

    int outputRegistersAddress = 0;
    int outputRegistersCount = 0;

};

#endif // MODBUSCOMMSETTINGS_H
