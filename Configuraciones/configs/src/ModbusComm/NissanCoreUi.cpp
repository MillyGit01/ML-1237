#include "NissanCoreUi.h"
#include "ui_NissanCoreUi.h"
#include "NissanCore.h"
#include "ModbusComm.h"
#include "math.h"
#include <QDebug>

NissanCoreUi::NissanCoreUi(NissanCore* core, QWidget *parent) :
    QWidget(parent), ui(new Ui::NissanCoreUi), mCore(core)
{
    ui->setupUi(this);
    connect(mCore->mComm,SIGNAL(sg_registerChanged(QModbusDataUnit)),this,SLOT(onRegisterChanged(QModbusDataUnit)));
    on_station_1_clicked(true);
}

NissanCoreUi::~NissanCoreUi()
{
    delete ui;
}


void NissanCoreUi::onRegisterChanged(QModbusDataUnit reg)
{
    Q_UNUSED(reg)

    if(reg.registerType() == QModbusDataUnit::HoldingRegisters)
    {
        if(reg.startAddress() == mCore->mAddressWriteBase)
        {
            quint16 value = reg.value(0);
            ui->alarm_4->setChecked((value >> getFirstSetBitPos(NissanCore::PC_2_PLC_ALARM_BIT)) & 1);
            ui->posiconar_2->setChecked((value >> getFirstSetBitPos(NissanCore::PC_2_PLC_POSITION_BIT)) & 1);
            ui->girar_2->setChecked((value >> getFirstSetBitPos(NissanCore::PC_2_PLC_GIRO_BIT)) & 1);
            ui->finalizado_2->setChecked((value >> getFirstSetBitPos(NissanCore::PC_2_PLC_FINISHED_BIT)) & 1);
            ui->midiendo_2->setChecked((value >> getFirstSetBitPos(NissanCore::PC_2_PLC_MEASURING_BIT)) & 1);
            ui->calculado_2->setChecked((value >> getFirstSetBitPos(NissanCore::PC_2_PLC_CALCULATED_BIT)) & 1);
        }
    }
    if(reg.registerType() == QModbusDataUnit::InputRegisters)
    {
        if(reg.startAddress() == mCore->mAddressReadBase)
        {
            ui->plcAlarma->setChecked(mCore->plc2pc(PLC_2_PC_ALARM));
            ui->plcInicio->setChecked(mCore->plc2pc(PLC_2_PC_GO));
            ui->plcPositionado->setChecked(mCore->plc2pc(PLC_2_PC_IS_POS));
            ui->plcPatron->setChecked(mCore->plc2pc(PLC_2_PC_IS_PAT));
            ui->plcRepetido->setChecked(mCore->plc2pc(PLC_2_PC_IS_REP));
            ui->plcAck->setChecked(mCore->plc2pc(PLC_2_PC_ACK));
        }
    }
}

quint32 NissanCoreUi::getFirstSetBitPos(qint32 n)
{
    quint32 value = log2(n & -n);
    return value;
}


void NissanCoreUi::on_UPDATE_2_clicked()
{
    FLOATB b;
    b.val = float(ui->zpos_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 1, QVector<quint16>() << b.valShort[1] << b.valShort[0]);
    b.val = float(ui->zspeedpos_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 3,QVector<quint16>() << b.valShort[1] << b.valShort[0]);
    b.val = float(ui->zaccelpos_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 5, QVector<quint16>() << b.valShort[1] << b.valShort[0]);
    b.val = float(ui->ypos_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 7, QVector<quint16>() << b.valShort[1] << b.valShort[0]);
    b.val = float(ui->yspeed_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 9, QVector<quint16>() << b.valShort[1] << b.valShort[0]);
    b.val = float(ui->yaccel_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 11, QVector<quint16>() << b.valShort[1] << b.valShort[0]);
    b.val = float(ui->rpos_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 13, QVector<quint16>() << b.valShort[1] << b.valShort[0]);
    b.val = float(ui->rspeed_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 15, QVector<quint16>() << b.valShort[1] << b.valShort[0]);
    b.val = float(ui->raccel_2->value());
    mCore->mComm->writeHoldingRegisters(mCore->mAddressWriteBase + 17, QVector<quint16>() << b.valShort[1] << b.valShort[0]);

    short speed = short(ui->tspeed_2->value());
    if(mCore->mStation == 1)
        mCore->mComm->writeHoldingRegisters(42,QVector<quint16>() << speed);
    else
        mCore->mComm->writeHoldingRegisters(43,QVector<quint16>() << speed);

    NissanCore::Pc2PlcStates toEnable;
    NissanCore::Pc2PlcStates toDisable;

    ui->alarm_4->isChecked() ? (toEnable |= NissanCore::PC_2_PLC_ALARM_BIT) :  (toDisable |= NissanCore::PC_2_PLC_ALARM_BIT);
    ui->posiconar_2->isChecked() ? (toEnable |=NissanCore::PC_2_PLC_POSITION_BIT) :  (toDisable |= NissanCore::PC_2_PLC_POSITION_BIT);
    ui->girar_2->isChecked() ? (toEnable |= NissanCore::PC_2_PLC_GIRO_BIT) :  (toDisable |= NissanCore::PC_2_PLC_GIRO_BIT);
    ui->midiendo_2->isChecked() ? (toEnable |=NissanCore::PC_2_PLC_MEASURING_BIT) :  (toDisable|= NissanCore::PC_2_PLC_MEASURING_BIT);
    ui->finalizado_2->isChecked() ? (toEnable |= NissanCore::PC_2_PLC_FINISHED_BIT) :  (toDisable |= NissanCore::PC_2_PLC_FINISHED_BIT);
    ui->calculado_2->isChecked() ? (toEnable |= NissanCore::PC_2_PLC_CALCULATED_BIT) :  (toDisable |= NissanCore::PC_2_PLC_CALCULATED_BIT);

    //NUEVO BIT DE CALCULADO
    mCore->pc2plc(toEnable,toDisable);

}

void NissanCoreUi::on_station_1_clicked(bool checked)
{
    ui->station_2->setChecked(!checked);
    mCore->mStation = checked ? 1 : 2;
    mCore->mAddressReadBase = checked ? 0 : 1;
    mCore->mAddressWriteBase = checked ? 0 : 19;
}

void NissanCoreUi::on_station_2_clicked(bool checked)
{
    ui->station_1->setChecked(!checked);
    mCore->mStation = !checked ? 1 : 2;
    mCore->mAddressReadBase = !checked ? 0 : 1;
    mCore->mAddressWriteBase = !checked ? 0 : 19 ;
}

void NissanCoreUi::on_add_2_clicked()
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 0,new QTableWidgetItem(QString::number(ui->tableWidget->rowCount())));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 1,new QTableWidgetItem(QString::number(ui->ypos_2->value())));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 2,new QTableWidgetItem(QString::number(ui->zpos_2->value())));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 3,new QTableWidgetItem(QString::number(ui->rpos_2->value())));
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1, 4,new QTableWidgetItem(QString::number(ui->tspeed_2->value())));
}

void NissanCoreUi::on_borrarsequence_2_clicked()
{
    ui->tableWidget->model()->removeRows(0, ui->tableWidget->rowCount());
}

void NissanCoreUi::on_initsequence_2_clicked()
{
    int count = ui->tableWidget->rowCount();
    if(count < 1)
    {
        qDebug() << "Tabla vacía";
        return;
    }
    if(mCore->isRunning())
    {
        qDebug() << "First stop auto mode";
        return;
    }
    QList<QList<float>> positions;
    for (int i = 0; i < count; i ++)
    {
        positions.insert(i,QList<float>());
        positions[i].insert(0,ui->tableWidget->item(i,1)->text().toFloat());
        positions[i].insert(1,ui->tableWidget->item(i,2)->text().toFloat());
        positions[i].insert(2,ui->tableWidget->item(i,3)->text().toFloat());
        positions[i].insert(3,ui->tableWidget->item(i,4)->text().toFloat());
    }
    mCore->positions = positions;
    mCore->initSequence();

}



void NissanCoreUi::on_modbusui_clicked()
{
    mCore->mComm->getUI()->show();
}
