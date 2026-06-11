#include "NissanCore.h"
# include "ModbusComm.h"
#include <QDebug>



void NissanCore::initSequence()
{
    if(!mComm->isConnected())
    {
        qDebug() << "There is not communication";
        return;
    }

    Pc2PlcStates states;
    pc2plc(0,Pc2PlcState::PC_2_PLC_POSITION_BIT
           | Pc2PlcState::PC_2_PLC_FINISHED_BIT
           | Pc2PlcState::PC_2_PLC_MEASURING_BIT
           | Pc2PlcState::PC_2_PLC_GIRO_BIT
           | Pc2PlcState::PC_2_PLC_ALARM_BIT
           | Pc2PlcState::PC_2_PLC_CALCULATED_BIT
           );

    if(this->isRunning())
    {
        qDebug() << "Se detiene modo auto";
        mRunning = false;
        return;
    }

    qDebug() << "Se incicia modo auto";
    mCurrentState = STATE_INIT;
    mCurrentIt = 0;
    mRunning = true;
    this->start();
}

NissanCore::NissanCore(ModbusComm* comm, QObject *parent)
    : QThread(parent), mComm(comm)
{

}

void NissanCore::run()
{

    bool lastAck = false;
    while(mRunning)
    {
        QThread::msleep(50);
        if(!mComm->isConnected())
        {
            qDebug() << "Comunicación perdida";
            return;
        }

        int numberOfsequences = positions.size();
        if(numberOfsequences < 1)
        {
            qDebug() << "No hay movimientos en la secuencia.";
            return;
        }
        if(plc2pc(PLC_2_PC_ALARM) && mCurrentState != STATE_INIT)
        {
            mCurrentIt = 0;
            mCurrentState = STATE_INIT;

            pc2plc(PC_2_PLC_MEASURING_BIT,PC_2_PLC_FINISHED_BIT);
            qDebug() << "Alarma desde PLC. Se reinicia sencuencia.";
            continue;
        }

        if(mCurrentIt >= numberOfsequences)
        {
            // Esta condición comprueba que la secuencia se terminó. Si terminó se baja el flag de midiendo y el de finalizado.
            pc2plc(PC_2_PLC_FINISHED_BIT, PC_2_PLC_MEASURING_BIT);
            qDebug() << "Resultado de medición enviado";
            mCurrentState = STATE_INIT;
            mCurrentIt = 0;
            continue;
        }
        switch (mCurrentState)
        {
            case STATE_INIT:
            {
                // ESTADO 0: En este caso se inicia la medición sólo se entra la primera vez de cada secuencia
                bool  ordendeinicio = plc2pc(PLC_2_PC_GO);
                if(ordendeinicio)
                {
                    pc2plc(PC_2_PLC_MEASURING_BIT,PC_2_PLC_FINISHED_BIT);
                    mCurrentState = STATE_LOAD_POSITIONS;
                    mElapsed2.start();
                    qDebug() << "Nuevo disco";
                }
                continue;
            }
            case STATE_LOAD_POSITIONS:
            {
                // ESTADO 2: SE CARGAN LAS POSICIONES
                FLOATB z, y , r;
                 z.val = float(positions.at(mCurrentIt).at(0));
                 y.val = float(positions.at(mCurrentIt).at(1));
                 r.val = float(positions.at(mCurrentIt).at(2));
                 float t = float(positions.at(mCurrentIt).at(3));
                mComm->writeHoldingRegisters(mAddressWriteBase + 1, z.valShort[1] << z.valShort[0]);
                mComm->writeHoldingRegisters(mAddressWriteBase + 7, y.valShort[1] << y.valShort[0]);
                mComm->writeHoldingRegisters(mAddressWriteBase + 13,r.valShort[1] << r.valShort[0]);
                mComm->writeHoldingRegisters(mStation  == 1 ? 42 : 43, quint16(t));
                qDebug() << "Posiciones cargadas  - " << mElapsed2.elapsed();
                mCurrentState = STATE_GO;
                continue;
            }
            case STATE_GO:
            {
                pc2plc(PC_2_PLC_POSITION_BIT,PC_2_PLC_GIRO_BIT);
              //  pc2plc(nullptr,PC_2_PLC_GIRO_BIT); //Rosana 03/02/2020
                mCurrentState = STATE_WAITING ;
                mElapsed.start();
                qDebug() << "Esperando ACK - " << mElapsed2.elapsed();
                lastAck = false;
                continue;
            }
            case STATE_WAITING:
            {
//                if(mElapsed.elapsed() > 30000)
//                {
//                    qDebug() << ("Tiempo de espera para posicionado sobrepasado");
//                    return;
//                }

                bool  isAck = plc2pc(PLC_2_PC_ACK); // Se compruba el bit de ACK
                if(!isAck)
                {
                    // Si la orden no llegó no comprobamos posición por si acaso la orden coincide con la posición actual de los motores
                    continue;
                }

                if(!lastAck)
                {
                    qDebug() << "Ack recibido  -  " << mElapsed2.elapsed();
                    lastAck = true;
                }

                bool  isPos = plc2pc(PLC_2_PC_IS_POS);

                //qDebug() << "Posicionado" << isPos << " -  " << mElapsed2.elapsed();
                if(isPos)
                {
                    qDebug() << "Posiciones alcanzadas - " << mElapsed2.elapsed();
                    pc2plc(PC_2_PLC_GIRO_BIT, PC_2_PLC_POSITION_BIT);
                    mCurrentState = STATE_ROT;
                    qDebug() << "Orden de giro enviada - " << mElapsed2.elapsed();
                    mElapsed.start();
                }


                continue;
            }
            case STATE_ROT:
            {
                if(mElapsed.elapsed() > 10000)
                {
                    qDebug() << "Espera de giro terminada - " << mElapsed2.elapsed();
                    pc2plc(nullptr,PC_2_PLC_GIRO_BIT);
                    mCurrentIt++;
                    mCurrentState = STATE_LOAD_POSITIONS;
                }
                continue;
            }
            default:
                break;
        }
    }
}

void NissanCore::pc2plc(NissanCore::Pc2PlcStates toEnable, NissanCore::Pc2PlcStates toDisable)
{
    quint16 reg = mComm->holdingRegister(mAddressWriteBase + 0);
    reg |=  toEnable;
    reg &= ~(toDisable);
    mComm->writeHoldingRegisters(mAddressWriteBase + 0,reg);
}

bool NissanCore::plc2pc(Plc2Pc bit)
{
    quint16 init = mComm->inputRegister(mAddressReadBase);
    return (init >> bit) & 1;
}


