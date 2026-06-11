#ifndef IDMMAINWINDOW_H
#define IDMMAINWINDOW_H

#include <QMainWindow>

class IdmCore;
class QMenu;

namespace Ui { class IdmMainWindow; }

class IdmMainWindow : public QMainWindow
{
        Q_OBJECT
        IdmCore* mIdm = nullptr;


    public:
        explicit IdmMainWindow(IdmCore* idm, QWidget *parent = nullptr);
        ~IdmMainWindow();

    private:
        void setupCommandCommDocker();
        void setupModbusCommDocker();
        void setupTcpCommDocker();
        void setupLogsCommDocker();

    private:
        Ui::IdmMainWindow *ui;
        QMenu* mCommunicationMenu = nullptr;
        QMenu* mInfoMenu = nullptr;
		QMenu* mControlMenu = nullptr;
};

#endif // IDMMAINWINDOW_H
