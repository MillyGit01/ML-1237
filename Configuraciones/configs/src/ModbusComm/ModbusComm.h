#ifndef MODBUSCOMM_H
#define MODBUSCOMM_H

#include <QObject>
#include <QModbusDevice>
#include <QModbusDataUnit>
#include <QtSerialPort/QSerialPort>
#include "ModbusCommSettings.h"
#include <QMutex>


class QTimer;
class QModbusClient;


class ModbusComm : public QObject
{
        Q_OBJECT
        static ModbusComm* sSingleton;
        QModbusClient *mModbusDevice = nullptr;
        ModbusCommSettings mSettings;
        QModbusDataUnitMap mReadRegs;
        QModbusDataUnitMap toWrite;
        QTimer* mTimer = nullptr;
        QMutex mMutex;
		bool SMCinPosInternalSignal = true;

    public:
        static ModbusComm*  factory();
        explicit ModbusComm(QString xmlPath = QString(), QObject *parent = nullptr);
        void connectDevice();
        void disconnectDevice();
        
        bool loadFromXml(QString xmlFilename);

        quint16 inputRegister(int address);
        quint16 holdingRegister(int address);
        quint16 coilRegister(int address);
        quint16 discreteInput(int address);

        void readCoils(int address, int numberOfRegisters = 1);
        void readDiscreteInputs(int address, int numberOfRegisters = 1);
        void readInputRegisters(int address, int numberOfRegisters = 1);
        void readHoldingRegisters(int address, int numberOfRegisters = 1);
        void readRegisters(QModbusDataUnit::RegisterType type, int address, int numberOfRegisters = 1);
        void readAllRegisters();

        void writeCoils(int address, quint16 value);
        void writeCoils(int address,  QVector<quint16> values);
        void writeHoldingRegisters(int address, quint16 value);
        void writeHoldingRegisters(int address, QVector<quint16> values);
        void writeRegisters(QModbusDataUnit::RegisterType type, int address, QVector<quint16> values);


		bool getSMCcorrectInPos ()		{return SMCinPosInternalSignal;}

        QModbusDataUnitMap* getRegistersMap() { return &mReadRegs; }
        bool isConnected();
        bool isConnecting();

        void enableScan(int ms);
        void disableScan();
        bool isScanning() { return mTimer != nullptr; }

        QWidget* getUI(QWidget* parent = nullptr);

        quint16 coil(int address);

        static quint16 activeBit(quint16 reg, quint16 bit);
        static quint16 deactiveBit(quint16 reg, quint16 bit);
        static bool readBit(quint16 reg, quint16 bit);




    private:
        bool setupConnection();
        bool loadReadRegister(const QModbusDataUnit reg);

    private slots:
        void onConnect();
        void onDisconnect();
        void onReadRegister(QModbusDataUnit reg);
        void onReadWriteRegister(QModbusDataUnit writeReg, QModbusDataUnit readReg);
        void onWriteRegister(QModbusDataUnit reg);
        void onStateChanged(QModbusDevice::State state);
        void onErrorOccurred(QModbusDevice::Error error);
        void onReadReady();
        void onScann();

    signals:
        void sg_readRegister(QModbusDataUnit);
        void sg_writeRegister(QModbusDataUnit);
        void sg_readWriteRegister(QModbusDataUnit, QModbusDataUnit);
        void sg_connectDevice();
        void sg_disconnectDevice();
        void sg_connected(bool);
        void sg_registerChanged(const QModbusDataUnit);

        friend class ModbusCommUI;


};

#endif // MODBUSCOMM_H
