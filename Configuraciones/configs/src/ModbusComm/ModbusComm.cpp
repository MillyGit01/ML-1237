#include "ModbusComm.h"
#include "ModbusCommUI.h"

#include <QModbusTcpClient>
#include <QModbusRtuSerialMaster>
#include <QMutexLocker>
#include <QTimer>

#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>


#define XML_TAG_MODBUS "#ModbusMasterClient"
#define XML_TAG_GATEWAY "#Gateway"
#define XML_TAG_REGISTERS "#Registers"


ModbusComm* ModbusComm::sSingleton = nullptr;

ModbusComm *ModbusComm::factory()
{
    if(!sSingleton)
    {
        QString path;
        CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("ModbusFile#General#Configuration",&path);
        if(path.isEmpty())
        {
            DSI_LOG_WARNING("General configuration file has not ModbusFile parameter");
            return nullptr;
        }
        DSI_LOG_1(TR("Creating Modbus communication from %1").arg(path));
        sSingleton = new ModbusComm(path);
    }
    return sSingleton;
}

ModbusComm::ModbusComm(QString xmlPath, QObject *parent) : QObject(parent)
{
    if(!xmlPath.isEmpty())
        loadFromXml(xmlPath);
    connect(this,SIGNAL(sg_readRegister(QModbusDataUnit)),this,SLOT(onReadRegister(QModbusDataUnit)));
    connect(this,SIGNAL(sg_writeRegister(QModbusDataUnit)),this,SLOT(onWriteRegister(QModbusDataUnit)));
    connect(this,SIGNAL(sg_readWriteRegister(QModbusDataUnit,QModbusDataUnit)),this,SLOT(onReadWriteRegister(QModbusDataUnit,QModbusDataUnit)));
    connect(this,SIGNAL(sg_connectDevice()),this,SLOT(onConnect()));
    connect(this,SIGNAL(sg_disconnectDevice()),this,SLOT(onDisconnect()));
    qRegisterMetaType<QModbusDataUnit>("QModbusDataUnit");
	qRegisterMetaType<QModbusDataUnit::RegisterType>("QModbusDataUnit::RegisterType");
	setupConnection();

}

bool ModbusComm::setupConnection()
{
        if (mModbusDevice)
        {
            DSI_LOG_1("New Modbus setup request. Current modbus connection aborted" );
            mModbusDevice->disconnectDevice();
            delete mModbusDevice;
            mModbusDevice = nullptr;
        }
        if(mSettings.type == TCP)
            mModbusDevice = new QModbusTcpClient(this);
        else
            mModbusDevice = new QModbusRtuSerialMaster(this);

        if (!mModbusDevice)
        {
            DSI_LOG_WARNING(tr("Could not create Modbus device."));
            return false;
        }

        QObject::connect(mModbusDevice, SIGNAL(stateChanged(QModbusDevice::State)),this,SLOT(onStateChanged(QModbusDevice::State)),Qt::DirectConnection);
        QObject::connect(mModbusDevice, SIGNAL(errorOccurred(QModbusDevice::Error)),this,SLOT(onErrorOccurred(QModbusDevice::Error)),Qt::DirectConnection);

        mReadRegs.insert(QModbusDataUnit::Coils,QModbusDataUnit(QModbusDataUnit::Coils, mSettings.coilsInitAddress, mSettings.coilsCount ));
        mReadRegs.insert(QModbusDataUnit::DiscreteInputs,QModbusDataUnit(QModbusDataUnit::DiscreteInputs, mSettings.discreteInputsAddress, mSettings.discreInputsCount));
        mReadRegs.insert(QModbusDataUnit::InputRegisters, QModbusDataUnit(QModbusDataUnit::InputRegisters, mSettings.inputRegistersAddress, mSettings.inputRegistersCount));
        mReadRegs.insert(QModbusDataUnit::HoldingRegisters, QModbusDataUnit(QModbusDataUnit::HoldingRegisters, mSettings.outputRegistersAddress, mSettings.outputRegistersCount ));

        return true;
}

void ModbusComm::onStateChanged(QModbusDevice::State state)
{
    switch (state)
    {
        case QModbusDevice::UnconnectedState:
            DSI_LOG_2("Modbus communication: The device is disconnected.");
            this->disableScan();
            emit sg_connected(false);
            break;
        case QModbusDevice::ConnectingState:
            DSI_LOG_2("Modbus communication: The device is being connected.");
            break;
        case QModbusDevice::ConnectedState:
            emit sg_connected(true);
            if(mSettings.scanEnable)
                this->enableScan(mSettings.timeoutScan_ms);
            DSI_LOG_2("Modbus communication: The device is connected to the Modbus network.");
            break;
        case QModbusDevice::ClosingState:
            DSI_LOG_2("Modbus communication: The device is being closed.");
            break;
    }
}

void ModbusComm::onErrorOccurred(QModbusDevice::Error error)
{

        switch (error)
        {
        case QModbusDevice::ReadError:
            DSI_LOG_ERROR("Modbus communication: An error occurred during a read operation.");
            break;
        case QModbusDevice::WriteError:
            DSI_LOG_ERROR("Modbus communication: An error occurred during a write operation.");
            break;
        case QModbusDevice::ConnectionError:
            DSI_LOG_ERROR("Modbus communication: An error occurred when attempting to open the backend.");
            break;
        case QModbusDevice::ConfigurationError:
            DSI_LOG_ERROR("Modbus communication: An error occurred when attempting to set a configuration parameter.");
            break;
        case QModbusDevice::TimeoutError:
            DSI_LOG_ERROR("Modbus communication: A timeout occurred during I/O. An I/O operation did not finish within a given time frame.");
            break;
        case QModbusDevice::ProtocolError:
            DSI_LOG_ERROR("Modbus communication: A Modbus specific protocol error occurred.");
            break;
        case QModbusDevice::ReplyAbortedError:
            DSI_LOG_ERROR("Modbus communication: The reply was aborted due to a disconnection of the device.");
            break;
        case QModbusDevice::UnknownError:
            DSI_LOG_ERROR("Modbus communication: An unknown error occurred.");
            break;

        default:
            break;
        }
}

void ModbusComm::connectDevice()
{
    emit sg_connectDevice();
}

bool ModbusComm::loadFromXml(QString xmlFilename)
{
    CProcesaConfiguracionXml config;
    if(config.LoadFile(xmlFilename))
    {
        DSI_LOG_WARNING(Q_FUNC_INFO << "Imposible to load Modbus Communication config from " << xmlFilename);
        return false;
    }

    QString loadk;

    mSettings.xmlConfigPath = xmlFilename;

    config.GetParameter(QString("Type")+XML_TAG_GATEWAY+XML_TAG_MODBUS,&loadk);
    mSettings.type = loadk.compare("SERIAL",Qt::CaseInsensitive) != 0 ? ModbusType::TCP : ModbusType::SERIAL;
    if(mSettings.type == TCP)
    {
        config.GetParameter(QString("TcpIp") + XML_TAG_GATEWAY + XML_TAG_MODBUS,&mSettings.ip);
        if(mSettings.ip.isEmpty())
            mSettings.ip = "127.0.0.1";
        config.GetParameter(QString("TcpPort") + XML_TAG_GATEWAY + XML_TAG_MODBUS,&mSettings.port,502);
        DSI_LOG_1("Load modbus TCP configuration. Remote IP = " << mSettings.ip << " - Remote port: " << mSettings.port << ").");
    }
    else
    {
        config.GetParameter(QString("SerialPort") + XML_TAG_GATEWAY + XML_TAG_MODBUS,&mSettings.portName);
        config.GetParameter(QString("SerialBaudRate") + XML_TAG_GATEWAY + XML_TAG_MODBUS,&mSettings.baud,115200);
        config.GetParameter(QString("SerialDataBits") + XML_TAG_GATEWAY + XML_TAG_MODBUS,&mSettings.dataBits,8);
        config.GetParameter(QString("SerialStopBits") + XML_TAG_GATEWAY + XML_TAG_MODBUS,&mSettings.stopBits,1);
        DSI_LOG_1("Load modbus Serial configuration.");
    }
    config.GetAttribute(QString("ReadScan")  + XML_TAG_MODBUS, "enable",&loadk);
    mSettings.scanEnable =  loadk.compare("true",Qt::CaseInsensitive) == 0;
    config.GetAttribute(QString("ReadScan")  + XML_TAG_MODBUS, "ms",&mSettings.timeoutScan_ms,100);


    config.GetAttribute(QString("Coils") + XML_TAG_REGISTERS + XML_TAG_MODBUS,"start_address",&mSettings.coilsInitAddress,0);
    config.GetAttribute(QString("Coils") + XML_TAG_REGISTERS + XML_TAG_MODBUS,"registers_count",&mSettings.coilsCount,10);
    config.GetAttribute(QString("DiscreteInputs") + XML_TAG_REGISTERS + XML_TAG_MODBUS,"start_address",&mSettings.discreteInputsAddress,0);
    config.GetAttribute(QString("DiscreteInputs") + XML_TAG_REGISTERS + XML_TAG_MODBUS,"registers_count",&mSettings.discreInputsCount,10);
    config.GetAttribute(QString("InputRegisters") + XML_TAG_REGISTERS + XML_TAG_MODBUS,"start_address",&mSettings.inputRegistersAddress,0);
    config.GetAttribute(QString("InputRegisters") + XML_TAG_REGISTERS + XML_TAG_MODBUS,"registers_count",&mSettings.inputRegistersCount,10);
    config.GetAttribute(QString("HoldingRegisters") + XML_TAG_REGISTERS + XML_TAG_MODBUS,"start_address",&mSettings.outputRegistersAddress,0);
    config.GetAttribute(QString("HoldingRegisters") + XML_TAG_REGISTERS + XML_TAG_MODBUS,"registers_count",&mSettings.outputRegistersCount,10);

    config.GetParameter(QString("ServerAddress")  + XML_TAG_MODBUS,&mSettings.serverAddress,0);
    config.GetParameter(QString("ResponseTimeout_ms")  + XML_TAG_MODBUS,&mSettings.responseTime,100);
    config.GetParameter(QString("NumberOfRetries")  + XML_TAG_MODBUS,&mSettings.numberOfRetries,3);
    DSI_LOG_1(QString("Modbus configured with %1 ms of response time and %2 number of retries").arg(mSettings.responseTime).arg(mSettings.numberOfRetries));

    return true;
}

quint16 ModbusComm::inputRegister(int address)
{
    return mReadRegs[QModbusDataUnit::InputRegisters].value(address);
}

quint16 ModbusComm::holdingRegister(int address)
{
    return mReadRegs[QModbusDataUnit::HoldingRegisters].value(address);
}

quint16 ModbusComm::coil(int address)
{
    return mReadRegs[QModbusDataUnit::Coils].value(address);
}

quint16 ModbusComm::deactiveBit(quint16 reg, quint16 bit)
{
    reg &= ~(1 << bit);
    return reg;
}

bool ModbusComm::readBit(quint16 reg, quint16 bit)
{
    return (reg >> bit) & 1;
}

quint16 ModbusComm::activeBit(quint16 reg, quint16 bit)
{
    reg |= (1 << bit);
    return reg;
}

quint16 ModbusComm::discreteInput(int address)
{
    return mReadRegs[QModbusDataUnit::DiscreteInputs].value(address);
}

void ModbusComm::readCoils(int address, int numberOfRegisters)
{
    return readRegisters(QModbusDataUnit::Coils,address,numberOfRegisters);
}

void ModbusComm::readDiscreteInputs(int address, int numberOfRegisters)
{
    return readRegisters(QModbusDataUnit::DiscreteInputs,address,numberOfRegisters);
}

void ModbusComm::readInputRegisters(int address, int numberOfRegisters)
{
    return readRegisters(QModbusDataUnit::InputRegisters,address,numberOfRegisters);
}

void ModbusComm::readHoldingRegisters(int address, int numberOfRegisters)
{
    return readRegisters(QModbusDataUnit::HoldingRegisters,address,numberOfRegisters);
}

void ModbusComm::writeCoils(int address, quint16 value)
{
    return writeRegisters(QModbusDataUnit::Coils,address,QVector<quint16>() << value);
}

void ModbusComm::writeCoils(int address, QVector<quint16> values)
{
    return writeRegisters(QModbusDataUnit::Coils,address, values);
}

void ModbusComm::writeHoldingRegisters(int address, quint16 value)
{
    return writeRegisters(QModbusDataUnit::HoldingRegisters,address,QVector<quint16>() << value);
}

void ModbusComm::writeHoldingRegisters(int address, QVector<quint16> values)
{
    return writeRegisters(QModbusDataUnit::HoldingRegisters,address,values);
}

void ModbusComm::readRegisters(QModbusDataUnit::RegisterType type, int address, int numberOfRegisters)
{
    if(numberOfRegisters < 1)
        DSI_LOG_WARNING("Number of registers  to read must be greater than one");
    int startAddress = mReadRegs[type].startAddress();
    int numberOfRegs = mReadRegs[type].valueCount();
    int endAddress = startAddress  + numberOfRegs;
    if(address < startAddress || (address + (numberOfRegisters - 1)) > endAddress)
        return;
    emit sg_readRegister(QModbusDataUnit(type,address,numberOfRegisters));
}

void ModbusComm::readAllRegisters()
{
    for(int t = 1; t < 5; t ++)
    {
        int startAddress = mReadRegs[QModbusDataUnit::RegisterType(t)].startAddress();
        int count  = mReadRegs[QModbusDataUnit::RegisterType(t)].valueCount();
            switch (t)
            {
            case QModbusDataUnit::DiscreteInputs:
                readDiscreteInputs(startAddress,count);
                break;
            case QModbusDataUnit::Coils:
                readCoils(startAddress,count);
                break;
            case QModbusDataUnit::InputRegisters:
                readInputRegisters(startAddress,count);
                break;
            case QModbusDataUnit::HoldingRegisters:
                readHoldingRegisters(startAddress,count);
                break;
            default:
                break;

        }
    }
}

void ModbusComm::writeRegisters(QModbusDataUnit::RegisterType type, int address, QVector<quint16> values)
{
    int numberOfRegisters = values.count();
    if(numberOfRegisters < 1)
        DSI_LOG_WARNING("Number of registers  to read must be greater than one");
    int startAddress = mReadRegs[type].startAddress();
    int numberOfRegs = mReadRegs[type].valueCount();
    int endAddress = startAddress  + numberOfRegs;
    if(address < startAddress || (address + (numberOfRegisters - 1)) > endAddress)
        return;

    QModbusDataUnit reg(type,address,values);
    if(type == QModbusDataUnit::Coils)
        emit sg_writeRegister(reg);
    else if(type == QModbusDataUnit::HoldingRegisters)
        emit sg_readWriteRegister(reg,reg);
    else
        return;

    return;
}

bool ModbusComm::isConnected()
{
    if(!mModbusDevice)
        return false;
    QModbusDevice::State state = mModbusDevice->state();
    return state ==  QModbusDevice::ConnectedState;
}

bool ModbusComm::isConnecting()
{
    if(!mModbusDevice)
        return false;
    QModbusDevice::State state = mModbusDevice->state();
    return state ==  QModbusDevice::ConnectingState;
}

void ModbusComm::enableScan(int ms)
{
    if(!mTimer)
    {
        mTimer = new QTimer(this);
        connect(mTimer,SIGNAL(timeout()),this,SLOT(onScann()));
    }
    mTimer->start(ms);
}

void ModbusComm::disableScan()
{
    if(mTimer)
    {
        mTimer->stop();
        delete mTimer;
        mTimer = nullptr;
    }
}

QWidget *ModbusComm::getUI(QWidget *parent)
{
    QWidget* ui = new ModbusCommUI(this,parent);
    ui->setAttribute(Qt::WA_DeleteOnClose);
    return ui;
}


bool ModbusComm::loadReadRegister(const QModbusDataUnit reg)
{
    int regCount = reg.valueCount();
    int startAddress = reg.startAddress();
    int endAddress = startAddress + regCount - 1;

    QMutexLocker locker(&mMutex);

    int starAddressMemRegs = mReadRegs[reg.registerType()].startAddress();
    int regMemCount = mReadRegs[reg.registerType()].valueCount();
    int endAddressMemRegs = starAddressMemRegs + regMemCount - 1;

    if(endAddress > endAddressMemRegs || startAddress < starAddressMemRegs)
    {
        DSI_LOG_WARNING("Registers readed are out of memory range");
        return false;
    }

    bool changed = false;
    for (uint i = 0; i < regCount; i++)
    {
        if(mReadRegs[reg.registerType()].value(startAddress + i) == reg.value(i))
            continue;
        mReadRegs[reg.registerType()].setValue(startAddress + i,reg.value(i));
        changed = true;
    }
    if(changed)
        emit sg_registerChanged(reg);
    return true;
}

void ModbusComm::onConnect()
{
	if(isConnected() || isConnecting())
        return;

    if(!mModbusDevice)
    {
        DSI_LOG_WARNING("Impossible to connect. Modbus devices is not created.");
        return;
    }

    if(mSettings.type == TCP)
    {
        mModbusDevice->setConnectionParameter(QModbusDevice::NetworkPortParameter, mSettings.port);
        mModbusDevice->setConnectionParameter(QModbusDevice::NetworkAddressParameter, mSettings.ip);
    }
    else
    {
        mModbusDevice->setConnectionParameter(QModbusDevice::SerialPortNameParameter,mSettings.portName);
        mModbusDevice->setConnectionParameter(QModbusDevice::SerialParityParameter,mSettings.parity);
        mModbusDevice->setConnectionParameter(QModbusDevice::SerialBaudRateParameter,mSettings.baud);
        mModbusDevice->setConnectionParameter(QModbusDevice::SerialDataBitsParameter,mSettings.dataBits);
        mModbusDevice->setConnectionParameter(QModbusDevice::SerialStopBitsParameter,mSettings.stopBits);
    }
    mModbusDevice->setTimeout(mSettings.responseTime);
    mModbusDevice->setNumberOfRetries(mSettings.numberOfRetries);

    if(mModbusDevice->connectDevice())
    {
        DSI_LOG_1("Mosbus client connectting to: " << mSettings.ip << " - " << mSettings.port );
        return;
    }
    DSI_LOG_WARNING("Something failed when trying to connect to server");
    return;
}

void ModbusComm::onDisconnect()
{
    if(mModbusDevice)
        mModbusDevice->disconnectDevice();
}

void ModbusComm::disconnectDevice()
{
    emit sg_disconnectDevice();
}

void ModbusComm::onReadRegister(QModbusDataUnit reg)
{
    if (!mModbusDevice)
        return;

    if (QModbusReply* reply = mModbusDevice->sendReadRequest(reg, mSettings.serverAddress))
    {
        if (!reply->isFinished())
            connect(reply, &QModbusReply::finished, this, &ModbusComm::onReadReady);
        else
            delete reply;
    }
    else
    {
        DSI_LOG_ERROR(Q_FUNC_INFO << ": Problem with modbus reply");
    }
}

void ModbusComm::onWriteRegister(QModbusDataUnit reg)
{
    if (!mModbusDevice)
        return;

    if (QModbusReply* reply = mModbusDevice->sendWriteRequest(reg, mSettings.serverAddress))
    {
        if (!reply->isFinished())
        {
            connect(reply, &QModbusReply::finished, this, [this, reply]()
            {
                if (reply->error() == QModbusDevice::ProtocolError)
                {
                    DSI_LOG_WARNING(tr("Write response error: %1 (Mobus exception: 0x%2)").arg(reply->errorString()).arg(reply->rawResult().exceptionCode(), -1, 16));
                }
                else if (reply->error() != QModbusDevice::NoError)
                {
                    DSI_LOG_WARNING(tr("Write response error: %1 (code: 0x%2)").arg(reply->errorString()).arg(reply->error(), -1, 16));
                }
               reply->deleteLater();;
            });
        }
        else
        {
            reply->deleteLater();
        }
    }
    else
    {
        DSI_LOG_ERROR(tr("Write error: ") + mModbusDevice->errorString());
    }
}


void ModbusComm::onReadWriteRegister(QModbusDataUnit writeReg, QModbusDataUnit readReg)
{
    if (!mModbusDevice)
        return;
    if (auto *reply = mModbusDevice->sendReadWriteRequest(readReg, writeReg, mSettings.serverAddress))
    {
        if (!reply->isFinished())
            connect(reply, &QModbusReply::finished, this, &ModbusComm::onReadReady);
        else
            delete reply;  // broadcast replies return immediately
    }
    else
    {
        DSI_LOG_ERROR(tr("Read error: ") + mModbusDevice->errorString());
    }
}

void ModbusComm::onReadReady()
{
    auto reply = qobject_cast<QModbusReply *>(sender());

    if (!reply || !reply->result().isValid())
        return;

    const QModbusDataUnit unit = reply->result();

    if (reply->error() == QModbusDevice::NoError)
        loadReadRegister(unit);

    else if (reply->error() == QModbusDevice::ProtocolError)
    {
        DSI_LOG_WARNING(tr("Read response error: %1 (Mobus exception: 0x%2)").arg(reply->errorString()).arg(reply->rawResult().exceptionCode(), -1, 16));
    }
    else
    {
        DSI_LOG_WARNING(tr("Read response error: %1 (code: 0x%2)").arg(reply->errorString().arg(reply->error(), -1, 16)));
    }
    //reply->deleteLater();
    delete reply;
}

void ModbusComm::onScann()
{
    if(isConnected())
        this->readAllRegisters();
}





