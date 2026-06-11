#include "ModbusCommUI.h"
#include "ModbusComm.h"
#include "ui_ModbusCommUI.h"
#include <QRegularExpressionValidator>
#include <QRegularExpression>
#include <QSpinBox>
#include <QModbusDataUnitMap>
#include <QModbusDataUnit>
#include <limits>
#include <QDebug>
#include <QStringList>
#include <QString>

ModbusCommUI::ModbusCommUI(ModbusComm* comm, QWidget *parent)
    : QWidget(parent), mComm(comm), ui(new Ui::ModbusCommUI)
{
    ui->setupUi(this);
    connect(mComm,SIGNAL(sg_connected(bool)),this,SLOT(onConnected(bool)));
    connect(mComm,SIGNAL(sg_registerChanged(const QModbusDataUnit)),this,SLOT(onRegisterChanged(const QModbusDataUnit)));

    loadConfiguration();
    onConnected(mComm->isConnected());
    ui->ipLineEdit->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("(\\d{1,3}\\.\\d{1,3}\\.\\d{1,3}\\.\\d{1,3})")),this));
}

ModbusCommUI::~ModbusCommUI()
{
    delete ui;
}

void ModbusCommUI::setupTable()
{
    QModbusDataUnitMap& map =   *mComm->getRegistersMap();
    int coilsCount = map[QModbusDataUnit::Coils].startAddress() + map[QModbusDataUnit::Coils].valueCount();
    int discreteInputsCount = map[QModbusDataUnit::DiscreteInputs].startAddress() + map[QModbusDataUnit::DiscreteInputs].valueCount();
    int holdingRegCount = map[QModbusDataUnit::HoldingRegisters].startAddress() + map[QModbusDataUnit::HoldingRegisters].valueCount();
    int inputRegCount = map[QModbusDataUnit::InputRegisters].startAddress() + map[QModbusDataUnit::InputRegisters].valueCount();

    int max = qMax(qMax(qMax(coilsCount,discreteInputsCount),holdingRegCount),inputRegCount);
    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(max);
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->horizontalHeader()->setFixedHeight(30);
    ui->tableWidget->verticalHeader()->setFixedWidth(30);
    ui->tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    ui->tableWidget->verticalHeader()->setDefaultAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    ui->tableWidget->setHorizontalHeaderItem(0, new QTableWidgetItem("Discrete Inputs"));
    ui->tableWidget->setHorizontalHeaderItem(1, new QTableWidgetItem("Coils"));
    ui->tableWidget->setHorizontalHeaderItem(2, new QTableWidgetItem("Input Registers"));
    ui->tableWidget->setHorizontalHeaderItem(3, new QTableWidgetItem("Holding Registers"));

    ui->tableWidget->setColumnWidth(0,100);
    ui->tableWidget->setColumnWidth(1,100);
    ui->tableWidget->setColumnWidth(2,150);
    ui->tableWidget->setColumnWidth(3,150);
    ui->tableWidget->setMinimumWidth(550);

    for(int i = 0; i < max; i ++)
    {
        ui->tableWidget->setVerticalHeaderItem(i,new QTableWidgetItem(QString::number(i)));
    }

    for(int t = 1; t < 5; t++)
    {
        int count = map[QModbusDataUnit::RegisterType(t)].valueCount();
        int startAddress = map[QModbusDataUnit::RegisterType(t)].startAddress();
        int endAddress = startAddress + count - 1;
        for(int i = startAddress; i <= endAddress; i++)
        {
            quint16 value = map[QModbusDataUnit::RegisterType(t)].value(i);

            auto line = new QLineEdit();
            line->setObjectName(QString("register_%1_%2").arg(t).arg(i));
            line->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            connect(line,SIGNAL(textEdited(QString)),this,SLOT(onLineChanged(QString)));
            setValidator(line,QModbusDataUnit::RegisterType(t));
            setValue(line,QModbusDataUnit::RegisterType(t),value);
            if(t == QModbusDataUnit::DiscreteInputs || t == QModbusDataUnit::InputRegisters)
                line->setDisabled(true);
            ui->tableWidget->setCellWidget(i, t - 1, line);
        }
    }
}

void ModbusCommUI::setValue(QLineEdit *line, QModbusDataUnit::RegisterType t, quint16 value)
{
    if(t == QModbusDataUnit::InputRegisters || t == QModbusDataUnit::HoldingRegisters)
    {
        line->clear();
        switch(mMode)
        {
        case BIN:
        {
            QString bin = QString::number(value,2).rightJustified(16,'0',true);;
            line->setText(bin);
        }
            break;

        case DEC:
        {
            QString dec = QString::number(value);
            line->setText(dec);
        }
            break;

        case HEX:
        {
            QString hex =QString::number(value,16).rightJustified(4,'0',true);
            line->setText(hex);
        }
            break;
        default:
            break;
        }
    }
    else
    {
        line->setText(QString::number(value == 1));
    }
}

void ModbusCommUI::setValidator(QLineEdit *line, QModbusDataUnit::RegisterType t)
{
    if(t == QModbusDataUnit::InputRegisters || t == QModbusDataUnit::HoldingRegisters)
    {
        line->clear();
        switch(mMode)
        {
        case BIN:
        {
            line->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("[0-1]{0,16}"),QRegularExpression::CaseInsensitiveOption), this));
        }
            break;

        case DEC:
        {
            line->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral(" [0-9]{1,12}"), QRegularExpression::CaseInsensitiveOption), this));
        }
            break;

        case HEX:
        {
            line->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("^[0-9A-F]{0,8}$"),QRegularExpression::CaseInsensitiveOption), this));
        }
            break;
        default:
            break;
        }
    }
    else
    {
        line->setValidator(new QRegularExpressionValidator(QRegularExpression(QStringLiteral("[0-1]{1}"),QRegularExpression::CaseInsensitiveOption), this));
    }
}

void ModbusCommUI::loadConfiguration()
{
    ui->tcpGroupBox->setChecked(mComm->mSettings.type == TCP);
    ui->formatComboBox->setCurrentIndex(mMode);
    ui->fileConfiguration->setText(mComm->mSettings.xmlConfigPath);
    ui->portlineEdit_2->setText(QString::number(mComm->mSettings.port));
    ui->ipLineEdit->setText(mComm->mSettings.ip);
    ui->scanningCheckBox->setChecked(mComm->mSettings.scanEnable);
    ui->scanningSpinBox->setValue(mComm->mSettings.timeoutScan_ms);
    ui->timeoutSpinBox->setValue(mComm->mSettings.timeoutScan_ms);
    ui->serverSpinBox->setValue(mComm->mSettings.serverAddress);
    ui->retreiesSpinBox->setValue(mComm->mSettings.numberOfRetries);
    ui->readButton->setEnabled(!mComm->mSettings.scanEnable);
}


void ModbusCommUI::on_connectButton_clicked()
{
    if(!mComm->isConnected())
        mComm->connectDevice();
    else
        mComm->disconnectDevice();

}

void ModbusCommUI::onConnected(bool connected)
{
    if(connected)
    {
        ui->connectButton->setText("DISCONNECT");
        setupTable();
    }
    else
    {
        ui->connectButton->setText("CONNECT");
        ui->tableWidget->clear();
    }

    ui->fileConfiguration->setDisabled(connected);
    ui->browseButton->setDisabled(connected);
    ui->loadButton->setDisabled(connected);
    ui->tcpGroupBox->setDisabled(connected);
    ui->serialGroupBox->setDisabled(connected);
    ui->scanningCheckBox->setDisabled(connected);
    ui->scanningSpinBox->setDisabled(connected);
    ui->timeoutSpinBox->setDisabled(connected);
    ui->retreiesSpinBox->setDisabled(connected);
    ui->serverSpinBox->setDisabled(connected);
}

void ModbusCommUI::onLineChanged(QString arg)
{
    Q_UNUSED(arg)

    QObject* s = sender();

    QLineEdit* line = qobject_cast<QLineEdit*>(s);

    QStringList r = s->objectName().split("_");
    QString type = r.at(1);
    QString address = r.at(2);
    QPair<int,int> reg = QPair<int,int>(type.toUInt(),address.toUInt());
    if(mToWrite.contains(reg))
        return;
    mToWrite.append(reg);
    line->setStyleSheet("background-color:rgb(199,255,195)");
}

void ModbusCommUI::onRegisterChanged(const QModbusDataUnit reg)
{
    int count = reg.valueCount();
    int starAddress = reg.startAddress();
    int col = reg.registerType() - 1;

    for(int i = 0; i < count; i++)
    {
        QWidget* w =  ui->tableWidget->cellWidget(starAddress + i,col);

        QLineEdit* line = dynamic_cast<QLineEdit*>(w);
        if(line)
        {
            setValue(line,reg.registerType(),reg.value(i));
            line->setStyleSheet("");
        }
        else
            Q_ASSERT("QLineEdit cast failed");

    }
}

void ModbusCommUI::on_readButton_clicked()
{
    mComm->readAllRegisters();
}

void ModbusCommUI::on_writeButton_clicked()
{
    while(!mToWrite.isEmpty())
    {
        QPair<int,int> reg = mToWrite.takeFirst();
        QWidget* w = ui->tableWidget->cellWidget(reg.second, reg.first -1);
        quint16 value;
        QLineEdit* line = dynamic_cast<QLineEdit*>(w);
        if(line)
        {
            bool ok;
            switch (mMode)
            {
            case BIN:
                value =line->text().toUInt(&ok,2);
                break;
            case DEC:
                value = line->text().toUInt();
                break;
            case HEX:
                value = line->text().toUInt(&ok,16);
                break;
            default:
                break;
            }
        }
        else
            Q_ASSERT("QLineEdit cast failed");
        mComm->writeRegisters(QModbusDataUnit::RegisterType(reg.first),reg.second,QVector<quint16>() << value);
    }
}

void ModbusCommUI::on_formatComboBox_activated(int index)
{
    if(index < 0 || index >= _MODE_TAM_)
        return;
    mMode = ModbusCommUI::Mode(index);
    setupTable();
}

void ModbusCommUI::on_loadButton_clicked()
{
    if(!mComm->loadFromXml(ui->fileConfiguration->text()))
        ui->fileConfiguration->setStyleSheet("background-color:red");
    else
    {
        mComm->mSettings.xmlConfigPath = ui->fileConfiguration->text();
        ui->fileConfiguration->setStyleSheet("");
        loadConfiguration();
    }
}

void ModbusCommUI::on_tcpGroupBox_clicked(bool checked)
{
    ui->serialGroupBox->setChecked(!checked);
}

void ModbusCommUI::on_serialGroupBox_clicked(bool checked)
{
    ui->tcpGroupBox->setChecked(!checked);
}

void ModbusCommUI::on_scanningCheckBox_clicked(bool checked)
{
    mComm->mSettings.scanEnable = checked;
    ui->readButton->setEnabled(!checked);
}

void ModbusCommUI::on_scanningSpinBox_valueChanged(int arg1)
{
    mComm->mSettings.timeoutScan_ms = arg1;
}

void ModbusCommUI::on_timeoutSpinBox_valueChanged(int arg1)
{
    mComm->mSettings.timeoutScan_ms = arg1;
}

void ModbusCommUI::on_portlineEdit_2_textChanged(const QString &arg1)
{
    bool ok;
    int port = arg1.toUInt(&ok);
    if(!ok)
    {
        ui->portlineEdit_2->setStyleSheet("background-color:red");
    }
    else
    {
        ui->portlineEdit_2->setStyleSheet("");
        mComm->mSettings.port = port;
    }
}

void ModbusCommUI::on_ipLineEdit_textChanged(const QString &arg1)
{
    mComm->mSettings.ip = arg1;
}

void ModbusCommUI::on_serverSpinBox_valueChanged(int arg1)
{
    mComm->mSettings.serverAddress = arg1;
}

void ModbusCommUI::on_retreiesSpinBox_valueChanged(int arg1)
{
    mComm->mSettings.numberOfRetries = arg1;
}

