#include "NissanMotorControl.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <30-DSImotorInterface/Errors.h>

#include <QElapsedTimer>
#include <ModbusComm/ModbusComm.h>
#include <QThread>

#define degrees2Radians(__DEGREES__) (__DEGREES__ * M_PI / 180.0)
#define radians2Degrees(__RADIANS__) (__RADIANS__ * 180.0 / M_PI)

static bool NissanMotorControlFirstLoad = true;
void* NewMotor(const char* init_xml_filename)
{
    if(NissanMotorControlFirstLoad)
    {
        LogManager::factoryLogManager()->EscribirTexto(string("NissanMotorPlugin Compiled: ")+ string(__DATE__) + string(" on ") + string(__TIME__), LogManager::log_log1, true);
        NissanMotorControlFirstLoad = false;
    }
    NissanMotorControl* motor = new NissanMotorControl(init_xml_filename);
	DSI_LOG_1(TR("Nissan motor controlled created from file ") << init_xml_filename);
    return (void*) motor;
}


NissanMotorControl::NissanMotorControl(const char* config) : DSImotorInterface(config)
{
    QString path(config);
    if(!config)
    {
        CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("MotorsConfig#General#Configuration", &path);
    }

    DSI_LOG_1(TR("%1 - Configuration loading from %2").arg(this->metaObject()->className()).arg(path));
    readXmlFile(path);
}

int NissanMotorControl::InitController()
{
    mComm = ModbusComm::factory();
    if(!mComm)
    {
        DSI_LOG_WARNING(TR("%1 - Impossible create Modbuscomm"));
        return MOTOR_ERR_INIT;
    }
    if(!mComm->isConnected())
    {
        mComm->connectDevice();
    }
    return MOTOR_NO_ERROR;
}

int NissanMotorControl::SearchLimits(const char *idMotor)
{
    (void) idMotor;
    return MOTOR_NO_ERROR;
}


int NissanMotorControl::MoveTo(float new_pos, bool wait, const char *idMotor, bool sync)
{
    if(!mMotors.contains(idMotor))
    {
        DSI_LOG_WARNING(TR("Motor with id %1 has not been found").arg(idMotor));
        return MOTOR_PARAM_INVALID;
    }

    quint16 reg = mComm->holdingRegister(mOrderRegister);
    ModbusComm::deactiveBit(reg, mGoBit);
    mComm->writeHoldingRegisters(mOrderRegister,reg);

    NissanMotor& m = mMotors[idMotor];

    FLOATB posFixed;
    posFixed.val = new_pos + m.zeroPosition;
    if(m.invertPosition)
        posFixed.val = -posFixed.val;

    if(posFixed.val < m.minPosition || posFixed.val > m.maxPosition)
    {
        DSI_LOG_WARNING(TR("Motor %1 target position(%2) out of ranges [%3 - %4]").arg(m.name).arg(posFixed.val).arg(m.minPosition).arg(m.maxPosition));
        return MOTOR_PARAM_INVALID;
    }

    m.position.val = new_pos;

//    qDebug() << m.position_register << posFixed.valShort[1] << posFixed.valShort[0];
//    qDebug() << m.speed_register << m.speed.valShort[1] << m.speed.valShort[0];
//    qDebug() << m.accel_register << m.accel.valShort[1] << m.accel.valShort[0];
//    qDebug() << "...";

    mComm->writeHoldingRegisters(m.position_register, posFixed.valShort[1] <<  posFixed.valShort[0]);
    mComm->writeHoldingRegisters(m.speed_register, m.speed.valShort[1] << m.speed.valShort[0]);
    mComm->writeHoldingRegisters(m.accel_register, m.accel.valShort[1] << m.accel.valShort[0]);

    if(sync)
        return MOTOR_NO_ERROR;



    if(wait)
        return WaitFinish(-1);

    return MOTOR_NO_ERROR;
}

int NissanMotorControl::WaitFinish(int timeoutMs)
{
    QElapsedTimer el;
    el.start();

    if(timeoutMs == -1)
        timeoutMs = 60000;
    /*
    quint16 read = 0;
    while(el.elapsed() < timeoutMs)
    {
         read = mComm->inputRegister(mStatusRegister);
         bool ack = ModbusComm::readBit(read,mAckBit);
         if(ack)
         {
             bool inpos = ModbusComm::readBit(read,mInPosBit);
             if(inpos)
             {
                 QThread::msleep(100);
                 return  MOTOR_NO_ERROR;
             }
         }
         QThread::msleep(25);
    }
*/

    while(el.elapsed() < timeoutMs)
    {
        bool allInPosition = true;
        for(auto motor : mMotors.values())
        {
            float targetPosition = motor.position.val;

            if(motor.invertPosition)
                targetPosition = -targetPosition;

            float currentPosition;
            GetPosition(&currentPosition,motor.id.toStdString().c_str());

            if(motor.movementType == NissanMotor::ROTATION)
                currentPosition = radians2Degrees(currentPosition);

           // qDebug() << motor.name << "Current position" << currentPosition << targetPosition << fabs(currentPosition-targetPosition);
            allInPosition &= (fabs(double(targetPosition - currentPosition)) <= 0.1);
        }

        if(allInPosition)
            return MOTOR_NO_ERROR;

        QThread::msleep(10);
    }

    return MOTOR_TIMEOUT;
}

int NissanMotorControl::WaitFinish(int timeoutMs, const char *idMotor)
{
    (void) idMotor;

    NissanMotor m = mMotors[idMotor];
    float targetPosition = m.position.val;
    targetPosition = targetPosition - m.zeroPosition;

    if(m.invertPosition)
        targetPosition = -targetPosition;


    QElapsedTimer el;
    el.start();
    while(el.elapsed() < timeoutMs)
    {
        float currentPosition;
        GetPosition(&currentPosition,m.id.toStdString().c_str());

        if(m.movementType == NissanMotor::ROTATION)
            currentPosition = radians2Degrees(currentPosition);

        if(fabs(double(targetPosition - currentPosition)) < 0.5)
            return MOTOR_NO_ERROR;
    }
    return MOTOR_TIMEOUT;
}

int NissanMotorControl::LimitActive(const char *idMotor)
{
    (void) idMotor;
    return MOTOR_ERR_COMMAND;
}

int NissanMotorControl::GetSpeed(float *velocity, const char *idMotor)
{
    if(mMotors.contains(idMotor))
    {
        NissanMotor m = mMotors[idMotor];
        *velocity = m.speed.val;
        return MOTOR_NO_ERROR;
    }
    return  MOTOR_PARAM_INVALID;
}

int NissanMotorControl::SetSpeed(float velocity, const char *idMotor)
{
    if(mMotors.contains(idMotor))
    {
        NissanMotor& m = mMotors[idMotor];
        m.speed.val = velocity;
        return MOTOR_NO_ERROR;
    }
    return  MOTOR_PARAM_INVALID;
}

int NissanMotorControl::GetAcceleration(float *accel, const char *idMotor)
{
    if(mMotors.contains(idMotor))
    {
        NissanMotor m = mMotors[idMotor];
        *accel = m.accel.val;
        return MOTOR_NO_ERROR;
    }
    return  MOTOR_PARAM_INVALID;
}

int NissanMotorControl::SetAcceleration(float accel, const char *idMotor)
{
    if(mMotors.contains(idMotor))
    {
        NissanMotor& m = mMotors[idMotor];
        m.accel.val = accel;
        return MOTOR_NO_ERROR;
    }
    return  MOTOR_PARAM_INVALID;
}

int NissanMotorControl::GetPosition(float *pos, const char *idMotor)
{
    if(mMotors.contains(idMotor))
    {
        NissanMotor m = mMotors[idMotor];

        qint16 newReg;
        quint16 reg = mComm->inputRegister(m.getPositionRegister);
        memcpy(&newReg,&reg,sizeof(quint16));

        *pos = float(newReg) / 100 - m.zeroPosition;
        if(m.invertPosition)
            *pos = -*pos;
       // *pos = m.position.val;

    //    DSI_LOG_1(TR("Motor %1 position = %2").arg(m.name).arg(*pos));

        if(m.movementType == NissanMotor::ROTATION)
            *pos = degrees2Radians(*pos);

        return MOTOR_NO_ERROR;
    }
    return  MOTOR_PARAM_INVALID;
}

float NissanMotorControl::GetPositionCarrera(float position, const char *idMotor)
{
    (void) position;
    (void) idMotor;
    return 0;
}

int NissanMotorControl::Stop(const char *idMotor)
{
    (void) idMotor;
    return MOTOR_NO_ERROR;
}

float NissanMotorControl::GetLongitudCarrera(const char *idMotor)
{
    (void) idMotor;
    return 0;
}

int NissanMotorControl::SetScanStep(float step)
{
    (void) step;
    return  MOTOR_NO_ERROR;
}

int NissanMotorControl::MoveSync()
{
    quint16 reg = mComm->holdingRegister(mOrderRegister);
	reg = ModbusComm::deactiveBit(reg,quint16(mTurnBit));
    reg = ModbusComm::activeBit(reg,quint16(mGoBit));
    mComm->writeHoldingRegisters(mOrderRegister,reg);
    reg = mComm->holdingRegister(mOrderRegister);
    return  MOTOR_NO_ERROR;
}

void NissanMotorControl::ShowConfigDialog()
{
    return;
}

int NissanMotorControl::disable(const char *idMotor)
{
    (void) idMotor;
    return MOTOR_NO_ERROR;
}

int NissanMotorControl::enable(const char *idMotor)
{
    (void) idMotor;
    return MOTOR_NO_ERROR;
}

QStringList NissanMotorControl::GetIdMotors()
{
    QStringList list;
    for(auto m : mMotors.keys())
    {
        list.append(m);
    }
    return list;
}

int NissanMotorControl::Reset(const char *idMotor)
{
    (void) idMotor;
    return MOTOR_NO_ERROR;
}

bool NissanMotorControl::readXmlFile(QString path)
{
    if(path.isEmpty())
    {
        DSI_LOG_WARNING(TR("Impossible to load motor controller xml configuration. Path to file is empty.").arg(path));
        return MOTOR_ERR_INIT;
    }
    CProcesaConfiguracionXml configuracion;
    if(configuracion.LoadFile(path))
    {
        DSI_LOG_WARNING(TR("Impossible to load motor controller xml configuration from %1").arg(path));
        return MOTOR_ERR_INIT;
    }

    //QMap<QString, QString> attrs;
    QString motorsConfigPath;
    configuracion.GetParameter("MotorsConfigPath#Motor",&motorsConfigPath);

    QStringList values;
    configuracion.GetParameter("Motor#Motor",&values);
    for(auto name : values)
    {
        NissanMotor config(motorsConfigPath + "/" + name + ".xml");
        if(config.isConfigured())
        {
            this->mMotors.insert(config.id, config);
        }
        else
        {
            DSI_LOG_WARNING(TR("Imposible to load motor configuration from %1").arg(name));
            this->mMotors.clear();
            return MOTOR_PARAM_INVALID;
        }
    }

    bool ok = true;
    ok &= configuracion.GetParameter("StatusRegister#Motor",&mStatusRegister,0);
    ok &= configuracion.GetParameter("OrderRegister#Motor",&mOrderRegister,0);
    ok &= configuracion.GetParameter("StatusBit_InPosition#Motor",&mInPosBit,0);
    ok &= configuracion.GetParameter("StatusBit_Ack#Motor",&mAckBit,0);
    ok &= configuracion.GetParameter("OrderBit_Goto#Motor",&mGoBit,0);
    ok &= configuracion.GetParameter("OrderBit_Turn#Motor",&mTurnBit,0);
    if(!ok)
    {
        DSI_LOG_WARNING(TR("%1 - Some parameters was not loaded correctly from %2").arg(this->metaObject()->className()).arg(path));
        return MOTOR_PARAM_INVALID;
    }
    DSI_LOG_1(TR("%1 - Configuration loaded!.").arg(this->metaObject()->className()));
    return MOTOR_NO_ERROR;
}

int NissanMotorControl::DisableManualControl(bool disable)
{
    (void) disable;
	return MOTOR_NO_ERROR;
}

qreal NissanMotorControl::GetMeasurementSpeed(const char *idMotor)
{
	return MOTOR_NO_ERROR;
}
