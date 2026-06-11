#include "IdmMainWindow.h"
#include "ui_IdmMainWindow.h"
#include <QDockWidget>
#include "IdmStatusWidget.h"
#include <QMenuBar>
#include <ModbusComm/ModbusComm.h>
#include "IdmCore.h"
#include <22-TcpComm/TCP_Client.h>
#include <22-TcpComm/TCP_ClientUI.h>
#include <15-DSIsensorConcurrentInterface/DSIsensorConcurrentInterface.h>
#include <03-DSIplusUtil/LogManagerWidget.h>

IdmMainWindow::IdmMainWindow(IdmCore *idm, QWidget *parent)
    : QMainWindow(parent), mIdm(idm), ui(new Ui::IdmMainWindow)
{
    ui->setupUi(this);
    mCommunicationMenu = this->menuBar()->addMenu(tr("&Communication"));
    mInfoMenu = this->menuBar()->addMenu(tr("&Info"));
	mControlMenu = this->menuBar()->addMenu(tr("&Control"));
	QAction* greenMeadow = mControlMenu->addAction("Green Meadow");
	greenMeadow->setCheckable(true);
	greenMeadow->setChecked(false);
	connect(greenMeadow,&QAction::toggled,[&](bool toggle)
	{
		mIdm->mGreenMeadow = toggle;
		DSI_LOG_1(TR("Green meadow ") << (toggle ? "activated." : " deactivated"));
	});
	this->setWindowTitle(mIdm->getName());
    setupCommandCommDocker();
    setupModbusCommDocker();
    setupTcpCommDocker();
	setupLogsCommDocker();


    if(mIdm->isInitialized())
		ui->tabWidget->insertTab(ui->tabWidget->count(),mIdm->getSensor(1)->getUI(),"Sensor");
	else
    {
	connect(mIdm,&Sm::Machine::sgInitialize, [=]() {
			auto sensor = mIdm->getSensor(1);
            ui->tabWidget->insertTab(ui->tabWidget->count(),sensor->getUI(),"Sensor");
        });
    }

}

IdmMainWindow::~IdmMainWindow()
{
    delete ui;
}

void IdmMainWindow::setupCommandCommDocker()
{
    QDockWidget* dock = new QDockWidget(tr("Commands monitor"),this);
    dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    IdmStatusWidget* w = new IdmStatusWidget(mIdm,dock);
    dock->setWidget(w);
    addDockWidget(Qt::RightDockWidgetArea,dock);
    dock->toggleViewAction()->setChecked(false);
    mCommunicationMenu->addAction(dock->toggleViewAction());
}

void IdmMainWindow::setupModbusCommDocker()
{
    QDockWidget* dock = new QDockWidget(tr("Modbus monitor"),this);
    dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    QWidget* w = ModbusComm::factory()->getUI(dock);
    dock->setWidget(w);
    addDockWidget(Qt::RightDockWidgetArea,dock);
    dock->toggleViewAction()->setChecked(false);
    dock->hide();
    mCommunicationMenu->addAction(dock->toggleViewAction());
}

void IdmMainWindow::setupTcpCommDocker()
{
    QDockWidget* dock = new QDockWidget(tr("Tcp Comm monitor"),this);
    dock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    QWidget* w = mIdm->mTcpRemoteInteface->getUI(dock);
    dock->setWidget(w);
    addDockWidget(Qt::RightDockWidgetArea,dock);
    dock->toggleViewAction()->setChecked(false);
    dock->hide();
    mCommunicationMenu->addAction(dock->toggleViewAction());
}

void IdmMainWindow::setupLogsCommDocker()
{
	QDockWidget* dock = new QDockWidget(tr("Logs"),this);
	dock->setAllowedAreas(Qt::BottomDockWidgetArea | Qt::RightDockWidgetArea | Qt::LeftDockWidgetArea);
	QWidget* w =  new LogManagerWidget(dock);
	dock->setWidget(w);
	addDockWidget(Qt::BottomDockWidgetArea,dock);
	dock->toggleViewAction()->setChecked(false);
	mInfoMenu->addAction(dock->toggleViewAction());
}
