#ifndef NISSANCORE_H
#define NISSANCORE_H

#include <QThread>
#include <QElapsedTimer>



union FLOATB
{
    float val;
    short valShort[2];
    char valByte[4];
};

enum States { STATE_INIT, STATE_LOAD_POSITIONS, STATE_GO, STATE_WAITING, STATE_ROT, STATE_FINISH };

enum Plc2Pc
{
    PLC_2_PC_ALARM = 8,
    PLC_2_PC_GO = 9,
    PLC_2_PC_IS_POS = 10,
    PLC_2_PC_ACK = 11,
    PLC_2_PC_IS_PAT = 12,
    PLC_2_PC_IS_REP = 13,
};

class ModbusComm;

class NissanCore : public QThread
{
    Q_OBJECT
    QList<QList<float>> positions;
    ModbusComm* mComm;
    int mAddressWriteBase = 0;
    int mAddressReadBase = 0;
    int mCurrentIt = 0;
    int mStation = 1;
    States mCurrentState = STATE_INIT;
    QElapsedTimer mElapsed;
    QElapsedTimer mElapsed2;
    bool mRunning = false;

public:
    enum Pc2PlcState
    {
        PC_2_PLC_ALARM_BIT      = 1 << 8,
        PC_2_PLC_POSITION_BIT   = 1 << 9,
        PC_2_PLC_GIRO_BIT       = 1 << 10,
        PC_2_PLC_MEASURING_BIT  = 1 << 11,
        PC_2_PLC_FINISHED_BIT   = 1 << 12,
        PC_2_PLC_CALCULATED_BIT   = 1 << 13
    };
    Q_DECLARE_FLAGS(Pc2PlcStates, Pc2PlcState)


public:
    void initSequence();
    explicit NissanCore(ModbusComm *comm, QObject *parent = nullptr);

private:
    void run() override;
    void pc2plc(NissanCore::Pc2PlcStates toEnable,NissanCore::Pc2PlcStates toDisable);
    bool plc2pc(Plc2Pc bit);

signals:

    friend class NissanCoreUi;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(NissanCore::Pc2PlcStates)

#endif // NISSANCORE_H
