/****************************************************************************
* Copyright (c) 2018  DSI PLUS                                             *
*                                                                           *
* All rights reserved.                                                      *
*                                                                           *
* Redistribution and use in source and/or binary forms, with or without     *
* modification, are NOT permitted without specific prior written permission.*
*                                                                           *
* Redistributions in binary form must reproduce the above copyright	        *
* notice, this list of conditions and the following disclaimer in the       *
* documentation and/or other materials provided with the distribution.      *
*                                                                           *
* Neither the name of DSI+ nor the names of its contributor                 *
* may be used to endorse or promote products derived from this              *
* software without specific prior written permission.                       *
*                                                                           *
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS       *
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT         *
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR     *
* A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT      *
* OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,     *
* SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT           *
* LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,     *
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON         *
* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR        *
* TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF        *
* THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH      *
* DAMAGE.                                                                   *
 ****************************************************************************
*
*  @file    TCP_ServerUI.h
*  @author  Daniel Pérez García
*  @date    16/06/2018
*  @version 1.2
*
*/
#include "TCP_ServerUI.h"
#include "TCP_Server.h"
#include "TCP_MonitorUI.h"
#include <QApplication>
#include <QThread>
#include <QTimer>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QLabel>
#include <QPushButton>
#include <QHeaderView>
#include <QCheckBox>
#include <QMessageBox>
#include <QVBoxLayout>

TCP_ServerUI::TCP_ServerUI(TCP_Server* core, QWidget *parent) : QWidget(parent),  m_serverCore(core)
{
	if(!core)
	{
		Q_ASSERT(core);
		return;
	}
	setupUI();
	connect(m_serverCore,SIGNAL(sg_StateChanged(TcpServerStatus)),this,SLOT(onServerStateChanged(TcpServerStatus)));
	connect(m_serverCore,SIGNAL(sg_EventSocket(TcpServerEvent,HostInfo)),this,SLOT(onEventSocket(TcpServerEvent,HostInfo)));
	connect(m_serverCore,SIGNAL(sg_requestReady(QByteArray,int)),this,SLOT(onRequestReceived(QByteArray,int)));
	connect(m_serverCore,SIGNAL(sg_sendAnswer(QByteArray,int)),this,SLOT(onAnswerSend(QByteArray,int)));
	onServerStateChanged(m_serverCore->m_serverState);
}

TCP_ServerUI::~TCP_ServerUI()
{
}

void TCP_ServerUI::setupUI()
{
	this->setWindowTitle(tr("- TCP Server -"));
	this->resize(260, 300);
	this->setMaximumHeight(300);
	auto verticalLayout = new QVBoxLayout(this);
	auto horizontalLayout = new QHBoxLayout();

	setupTreeWidget();
	setupButtons();

	auto label = new QLabel(this);
	label->setTextFormat(Qt::PlainText);
	label->setAlignment(Qt::AlignCenter);
	label->setText(tr("- TCP Server -"));

	horizontalLayout->addWidget(m_openButton);
	horizontalLayout->addWidget(m_monitorButton);
	verticalLayout->addWidget(label);
	verticalLayout->addWidget(m_treeWidget);
	verticalLayout->addLayout(horizontalLayout);

}

void TCP_ServerUI::setupTreeWidget()
{

	// Create tree widget and items
	m_treeWidget = new QTreeWidget(this);
	auto local = new QTreeWidgetItem(m_treeWidget);
	m_treeItem_localIP = new QTreeWidgetItem(local);
	m_treeItem_localPort = new QTreeWidgetItem(local);
	m_treeItem_clients =   new QTreeWidgetItem(m_treeWidget);
	m_treeItem_accepting = new QTreeWidgetItem(m_treeWidget);
	m_treeItem_state = new QTreeWidgetItem(m_treeWidget);


	// Items text
	auto header = m_treeWidget->headerItem();
	header->setText(1, tr("Value"));
	header->setText(0, tr("Property"));
	local->setText(0, tr("Local"));
	m_treeItem_localIP->setText(0, tr("IP"));
	m_treeItem_localPort->setText(0, tr("Port"));
	m_treeItem_clients->setText(0, tr("Clients"));
	m_treeItem_state->setText(0, tr("Status"));
	m_treeItem_accepting->setText(0, tr("Listen"));
	m_treeItem_localPort->setDisabled(true);
	m_treeItem_localIP->setDisabled(true);

	// Tree widget configuration
	m_treeWidget->setAutoFillBackground(true);
	m_treeWidget->setTabKeyNavigation(true);
	m_treeWidget->setAlternatingRowColors(true);
	m_treeWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
	m_treeWidget->setIndentation(15);
	m_treeWidget->setRootIsDecorated(true);
	m_treeWidget->setUniformRowHeights(true);
	m_treeWidget->setItemsExpandable(true);
	m_treeWidget->setSortingEnabled(false);
	m_treeWidget->setAnimated(true);
	m_treeWidget->setAllColumnsShowFocus(false);
	m_treeWidget->header()->setVisible(false);
	m_treeWidget->header()->setCascadingSectionResizes(false);
	m_treeWidget->header()->setHighlightSections(true);
	m_treeWidget->header()->setMinimumSectionSize(50);
	m_treeWidget->header()->setProperty("showSortIndicator", QVariant(true));
	m_treeWidget->header()->setStretchLastSection(true);
	m_treeWidget->setColumnWidth(0,150);
	m_treeWidget->expandAll();
	m_treeItem_accepting->setCheckState(1,m_serverCore->isServerListening() ? Qt::Checked : Qt::Unchecked);

	connect(m_treeWidget,SIGNAL(itemClicked(QTreeWidgetItem*,int)),this,SLOT(onTreeWidgetItemClicked(QTreeWidgetItem*,int)));
	connect(m_treeWidget,SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)),this,SLOT(onTreeWidgetItemDoubleClicked(QTreeWidgetItem*,int)));
	connect(m_treeWidget,SIGNAL(itemChanged(QTreeWidgetItem*,int)),this,SLOT(onTreeWidgetItemChanged(QTreeWidgetItem*,int)));
}

void TCP_ServerUI::setupButtons()
{
	m_openButton= new QPushButton(this);
	m_monitorButton = new QPushButton(this);
	m_openButton->setText("OPEN");
	m_monitorButton->setText(tr("MONITOR"));
	connect(m_openButton,SIGNAL(pressed()),this,SLOT(onOpenButtonPressed()));
	connect(m_monitorButton,SIGNAL(pressed()),this,SLOT(onMonitorButtonPressed()));
}

void TCP_ServerUI::addNewClient(HostInfo client)
{
	auto clientTreeItem = new QTreeWidgetItem(m_treeItem_clients);
	clientTreeItem->setText(0,client.toString());
	auto received = new QTreeWidgetItem(clientTreeItem);
	auto send = new QTreeWidgetItem(clientTreeItem);
	received->setText(0,"Request received");
	send->setText(0,"Answer send");
	m_clients.insert(m_serverCore->getIdClient(client),clientTreeItem);
}

void TCP_ServerUI::releaseClient(HostInfo client)
{
	(void)client;
	QList<int> lastKeys = m_clients.keys();
	QList<int> newKeys = m_serverCore->m_clients.keys();
	for(int lastKey : lastKeys)
	{
		bool keyExist = false;
		for(int newKey :newKeys )
		{
			if(lastKey == newKey)
				keyExist = true;
		}
		if(!keyExist)
		{
			auto clientTree = m_clients[lastKey];
			m_clients.remove(lastKey);
			delete clientTree;

		}
	}
}

void TCP_ServerUI::onServerStateChanged(TcpServerStatus state)
{
	switch (state)
	{
		case TcpServerStatus::SERVER_CLOSED:
			m_treeItem_state->setText(1,tr("CLOSED"));
			m_openButton->setText("LISTEN");
			m_monitorButton->setDisabled(true);
			m_treeItem_localIP->setDisabled(false);
			m_treeItem_localPort->setDisabled(false);
			m_treeItem_localIP->setText(1, m_serverCore->getServerInfo().getIP().toString());
			m_treeItem_localPort->setText(1, QString::number(m_serverCore->getServerInfo().getPort()));
			m_treeItem_accepting->setDisabled(true);

			break;
		case TcpServerStatus::SERVER_LISTENING:
			m_treeItem_state->setText(1,tr("LISTENING"));
			m_openButton->setText("CLOSE");
			m_monitorButton->setDisabled(false);
			m_treeItem_localIP->setDisabled(true);
			m_treeItem_localPort->setDisabled(true);
			m_treeItem_localIP->setText(1, m_serverCore->getServerInfo().getIP().toString());
			m_treeItem_localPort->setText(1, QString::number(m_serverCore->getServerInfo().getPort()));
			m_treeItem_accepting->setDisabled(false);
			m_treeItem_accepting->setCheckState(1,Qt::Checked);

			break;
		case TcpServerStatus::SERVER_PAUSED:
			m_treeItem_state->setText(1,tr("ACCEPTING PAUSED"));
			m_openButton->setText("CLOSE");
			m_monitorButton->setDisabled(false);
			m_treeItem_localIP->setDisabled(true);
			m_treeItem_localPort->setDisabled(true);
			m_treeItem_localIP->setText(1, m_serverCore->getServerInfo().getIP().toString());
			m_treeItem_localPort->setText(1, QString::number(m_serverCore->getServerInfo().getPort()));
			m_treeItem_accepting->setDisabled(false);
			m_treeItem_accepting->setCheckState(1,Qt::Unchecked);
			break;
	};
}

void TCP_ServerUI::onEventSocket(TcpServerEvent event, HostInfo client)
{
	switch (event)
	{
		case TcpServerEvent::CLIENT_CONNECTED:
			addNewClient(client);
			break;
		case TcpServerEvent::CLIENT_DISCONNECTED:
			releaseClient(client);
			break;

		default:
			break;
	}
}

void TCP_ServerUI::onTreeWidgetItemClicked(QTreeWidgetItem* item, int column)
{
	if( item == m_treeItem_accepting && column == 1)
	{
		if(item->checkState(1))
			m_serverCore->activateServerAccepting();
		else
			m_serverCore->deactivateServerAccepting();
	}
}

void TCP_ServerUI::onTreeWidgetItemDoubleClicked(QTreeWidgetItem* item, int column)
{
	bool i1 = (item == m_treeItem_localIP && column == 1);
	bool i2 = (item == m_treeItem_localPort && column == 1);


	if((i1 || i2) && (m_serverCore->m_serverState == TcpServerStatus::SERVER_CLOSED))
	{
		item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable );
		m_treeWidget->editItem(item,column);
		item->setFlags( Qt::ItemIsEnabled );
	}
}

void TCP_ServerUI::onTreeWidgetItemChanged(QTreeWidgetItem* item, int column)
{
	QRegularExpression ipRegularExpression("^(([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])\\.){3}([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])$");

	if( ((item == m_treeItem_localIP)&& column == 1) )
	{
		QString contents = item->data(column,Qt::EditRole).toString();
		if(!contents.contains(ipRegularExpression))
			item->setBackgroundColor(1,Qt::red);
		else
			item->setBackgroundColor(1,Qt::transparent);
	}
	if( ((item == m_treeItem_localPort) && column == 1) )
	{
		bool ok;
		item->data(column,Qt::EditRole).toInt(&ok);
		if(!ok)
			item->setBackgroundColor(1,Qt::red);
		else
			item->setBackgroundColor(1,Qt::transparent);
	}
}

void TCP_ServerUI::onOpenButtonPressed()
{
	if(!m_serverCore->isOpened())
	{
		QString ip = m_treeItem_localIP->data(1,Qt::DisplayRole).toString();
		uint port = m_treeItem_localPort->data(1,Qt::DisplayRole).toInt();
		m_serverCore->openServer(QHostAddress(ip),port);
	}
	else
	{
		m_serverCore->closeServer();
		for(auto client : m_clients.values())
		{
			delete client;
		}
		m_clients.clear();
	}
}


void TCP_ServerUI::onMonitorButtonPressed()
{
	int id = -1;
	if(m_clients.count() == 1)
		id =m_clients.firstKey();
	else
		foreach (QTreeWidgetItem* item, m_clients.values())
			if(item->isSelected())
				id = m_clients.key(item);
	if(id == -1)
	{
		QMessageBox::information(NULL,"Information","Select one client");
		return;
	}

	auto monitor = new TCP_MonitorUI(TcpType::SERVER);
	connect(m_serverCore,SIGNAL(sg_EventSocket(TcpServerEvent,HostInfo)),monitor,SLOT(onServerEvent(TcpServerEvent,HostInfo)));
	connect(m_serverCore,SIGNAL(sg_StateChanged(TcpServerStatus)),monitor,SLOT(onServerStateChanged(TcpServerStatus)));
	connect(m_serverCore, &TCP_Server::sg_requestReady, [=](QByteArray mssg, int clientId)
	{
		if(clientId == id)
			monitor->onReceived(mssg);
	});
	connect(m_serverCore, &TCP_Server::sg_sendAnswer, [=](QByteArray mssg, int clientId)
	{
		if(clientId == id)
			monitor->onSend(mssg);
	});
	connect(monitor, &TCP_MonitorUI::send, [=](QByteArray mssg)
	{
		emit m_serverCore->sg_sendAnswer(mssg,id);
	});
	monitor->setLocalHost(m_serverCore->getServerInfo());
	monitor->setRemoteHost(m_serverCore->getClientInfo(id));
	monitor->setCurrentState(m_serverCore->m_serverState);
	monitor->show();
	QThread::msleep(50);
}


void TCP_ServerUI::onRequestReceived(QByteArray answer, int id)
{
	Q_UNUSED(answer)
	m_clients[id]->child(0)->setBackgroundColor(1,Qt::green);
	QTimer::singleShot(100,[=]() { m_clients[id]->child(0)->setBackgroundColor(1,Qt::transparent); });
}

void TCP_ServerUI::onAnswerSend(QByteArray request,int id)
{
	Q_UNUSED(request)
	m_clients[id]->child(1)->setBackgroundColor(1,Qt::red);
	QTimer::singleShot(100,[=]() { m_clients[id]->child(1)->setBackgroundColor(1,Qt::transparent); });
}


























