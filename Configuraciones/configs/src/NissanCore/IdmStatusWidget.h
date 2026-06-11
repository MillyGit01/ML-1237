#ifndef IDMSTATUSWIDGET_H
#define IDMSTATUSWIDGET_H

#include <QWidget>

namespace Ui { class IdmStatusWidget; }

class IdmCore;
class IdmStatusWidget : public QWidget
{
        Q_OBJECT

        IdmCore* mIdm = nullptr;
        QTimer* mTimer = nullptr;

    public:
        explicit IdmStatusWidget(IdmCore* idm, QWidget *parent = nullptr);
        ~IdmStatusWidget();

    private slots:
        void onTimeout();
        void on_writteButton_clicked();
        void on_enableWritteCheckBox_clicked(bool checked);
        void on_refreshTime_valueChanged(int arg1);


    private:
        void updateState();
        void setupTable();
        Ui::IdmStatusWidget *ui;
};

#endif // IDMSTATUSWIDGET_H
