#ifndef MODBUSCOMMUI_H
#define MODBUSCOMMUI_H

#include <QWidget>
#include <QModbusDataUnit>

namespace Ui { class ModbusCommUI; }

class QLineEdit;
class ModbusComm;
class ModbusCommUI : public QWidget
{
        Q_OBJECT
        ModbusComm* mComm = nullptr;
        QList<QPair<int,int>> mToWrite;
        enum Mode { BIN, DEC, HEX, _MODE_TAM_ } mMode = DEC;

    public:
        explicit ModbusCommUI(ModbusComm *comm, QWidget *parent = nullptr);
        ~ModbusCommUI();
private:
        void setupTable();
        void setValue(QLineEdit* line, QModbusDataUnit::RegisterType t, quint16 value);
        void setValidator(QLineEdit *line, QModbusDataUnit::RegisterType t);
        void loadConfiguration();

    private slots:
        void on_connectButton_clicked();

        void onConnected(bool connected);
        void onLineChanged(QString arg);
        void onRegisterChanged(const QModbusDataUnit reg);
        void on_writeButton_clicked();
        void on_formatComboBox_activated(int index);
        void on_loadButton_clicked();
        void on_tcpGroupBox_clicked(bool checked);
        void on_serialGroupBox_clicked(bool checked);
        void on_scanningCheckBox_clicked(bool checked);
        void on_scanningSpinBox_valueChanged(int arg1);
        void on_timeoutSpinBox_valueChanged(int arg1);
        void on_portlineEdit_2_textChanged(const QString &arg1);
        void on_ipLineEdit_textChanged(const QString &arg1);
        void on_serverSpinBox_valueChanged(int arg1);
        void on_retreiesSpinBox_valueChanged(int arg1);
        void on_readButton_clicked();

private:
        Ui::ModbusCommUI *ui;
};

#endif // MODBUSCOMMUI_H
