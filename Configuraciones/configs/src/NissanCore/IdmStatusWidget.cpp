#include "IdmStatusWidget.h"
#include "ui_IdmStatusWidget.h"
#include <03-DSIplusUtil/LogCompose.h>
#include "IdmCore.h"
#include <QCheckBox>
#include <QTimer>
#include <ModbusComm/ModbusComm.h>

#define TOPLC   "PC --> PLC"
#define FROMPLC "PC <-- PLC"


IdmStatusWidget::IdmStatusWidget(IdmCore *idm, QWidget *parent)
    : QWidget(parent),mIdm(idm), ui(new Ui::IdmStatusWidget)
{
    ui->setupUi(this);
    setupTable();
    mTimer = new QTimer;
    connect(mTimer,&QTimer::timeout,this,&IdmStatusWidget::onTimeout);
    mTimer->start(ui->refreshTime->value());
}

IdmStatusWidget::~IdmStatusWidget()
{
    delete  mTimer;
    delete ui;
}

void IdmStatusWidget::setupTable()
{
    auto loadTable = [&](QMap<QString,ModbusBit>& regs, int& r, QString type)
    {
        int rows = regs.count();
        for(int i = 0; i < rows; i++, r++)
        {
            ui->tableWidget->insertRow(r);
            ui->tableWidget->setItem(r,0,new QTableWidgetItem(regs.keys().at(i)));
            ui->tableWidget->setItem(r,1,new QTableWidgetItem(type));
            auto checkbox = new QCheckBox();
            checkbox->setEnabled(false);
            checkbox->setObjectName(QString().append(regs.keys().at(i)).append("_").append(type));
            checkbox->setChecked(regs.values().at(i).value);
            ui->tableWidget->setCellWidget(r,2,checkbox);
        }
    };

    ui->tableWidget->setColumnCount(3);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << tr("Name") << tr("Type") << "" << tr("Value"));

    int r = 0;
    loadTable(mIdm->mToPlcBit,r,TOPLC);
    loadTable(mIdm->mFromPlcBit,r,FROMPLC);

    ui->tableWidget->setColumnWidth(0,100);
    ui->tableWidget->setColumnWidth(1,100);
    ui->tableWidget->setColumnWidth(2,100);
}



void IdmStatusWidget::on_writteButton_clicked()
{

    int rows = mIdm->mToPlcBit.count();
    QStringList enable;
    QStringList disable;
    for(int i = 0; i < rows; i++)
    {
        QString name = ui->tableWidget->item(i,0)->text();
        QCheckBox* checkbox = qobject_cast<QCheckBox*>(ui->tableWidget->cellWidget(i,2));
        QStringList* list = checkbox->isChecked() ? &enable : &disable;
        *list << name;
    }
    mIdm->sendToPLC(enable,disable);
}

void IdmStatusWidget::onTimeout()
{
    updateState();
    int rowCount = ui->tableWidget->rowCount();

    for(int r = 0; r < rowCount; r++)
    {
        QCheckBox* checkbox = qobject_cast<QCheckBox*>(ui->tableWidget->cellWidget(r,2));
        if(!checkbox)
        {
            DSI_LOG_WARNING(TR("%1 - Cast cell to QCheckBox failed").arg(this->metaObject()->className()));
            continue;
        }
        QString regnName = checkbox->objectName();
        if(regnName.endsWith(TOPLC))
        {
            int bytesToremove = QString(TOPLC).count() + 1;
            regnName.remove(regnName.count() - bytesToremove, regnName.count());
            if(ui->writteButton->isEnabled())
            {
                checkbox->setEnabled(true);
                continue;
            }
            checkbox->setEnabled(false);
            bool isChecked = mIdm->readToPlc(regnName);
            checkbox->setChecked(isChecked);
        }
        else
        {
            int bytesToremove = QString(FROMPLC).count() + 1;
            regnName.remove(regnName.count() - bytesToremove, regnName.count());
            bool isChecked = mIdm->readFromPlc(regnName);
            checkbox->setChecked(isChecked);
        }
    }

}

void IdmStatusWidget::on_enableWritteCheckBox_clicked(bool checked)
{
    ui->writteButton->setEnabled(checked);
}

void IdmStatusWidget::on_refreshTime_valueChanged(int arg1)
{
    mTimer->start(arg1);
}

void IdmStatusWidget::updateState()
{
    if(!mIdm->mComm->isConnected())
    {
        ui->stateLabel->setText("DISCONNECTED");
        ui->writteButton->setEnabled(false);
        ui->enableWritteCheckBox->setDisabled(true);
        return;
    }
    if(mIdm->isRunning())
    {
        ui->stateLabel->setText("RUNNING");
        ui->enableWritteCheckBox->setEnabled(true);
    }
    else
    {
        ui->stateLabel->setText("STOPPED");
        ui->enableWritteCheckBox->setEnabled(false);
    }
}


