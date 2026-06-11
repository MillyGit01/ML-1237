#ifndef NISSANCOREUI_H
#define NISSANCOREUI_H

#include <QWidget>
#include <QModbusDataUnit>

namespace Ui { class NissanCoreUi; }

class NissanCore;
class NissanCoreUi : public QWidget
{
        Q_OBJECT
        NissanCore* mCore = nullptr;
    public:
        explicit NissanCoreUi(NissanCore *core, QWidget *parent = nullptr);
        ~NissanCoreUi();

    private:
        Ui::NissanCoreUi *ui;
        quint32 getFirstSetBitPos(qint32 n);

private slots:
        void onRegisterChanged(QModbusDataUnit reg);
        void on_UPDATE_2_clicked();
        void on_station_1_clicked(bool checked);
        void on_station_2_clicked(bool checked);
        void on_add_2_clicked();
        void on_borrarsequence_2_clicked();
        void on_initsequence_2_clicked();


        void on_modbusui_clicked();
};

#endif // NISSANCOREUI_H
