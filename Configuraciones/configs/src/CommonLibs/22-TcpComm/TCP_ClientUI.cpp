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
*  @file    TCP_ClientUI.cpp
*  @author  Daniel Pérez García
*  @date    16/06/2018
*  @version 1.2
*/

#include "TCP_ClientUI.h"
#include "TCP_MonitorUI.h"
#include <QApplication>
#include <QTimer>
#include <QThread>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <QVBoxLayout>

TCP_ClientUI::TCP_ClientUI(TCP_Client* core, QWidget *parent) : QWidget(parent),  m_clientCore(core)
{
	if(!core)
	{
		Q_ASSERT(core);
		return;
	}
	setupUI();
	connect(m_clientCore,SIGNAL(sg_StateChanged(TcpClientStatus)),this,SLOT(onClientStateChanged(TcpClientStatus)));
	connect(m_clientCore,SIGNAL(sg_sendRequest(QByteArray)),this,SLOT(onRequestSend(QByteArray)));
	connect(m_clientCore,SIGNAL(sg_answerReady(QByteArray)),this,SLOT(onAnswerReceived(QByteArray)));
	onClientStateChanged(m_clientCore->m_clientState);
}

TCP_ClientUI::~TCP_ClientUI()
{
}

void TCP_ClientUI::setupUI()
{
	this->setWindowTitle(tr("- TCP Client -"));
	this->resize(260, 300);
	this->setMaximumHeight(300);
	auto verticalLayout = new QVBoxLayout(this);
	auto horizontalLayout = new QHBoxLayout();

	setupTreeWidget();
	setupButtons();

	auto label = new QLabel(this);
	label->setTextFormat(Qt::PlainText);
	label->setAlignment(Qt::AlignCenter);
	label->setText(tr("TCP Client"));

	horizontalLayout->addWidget(m_connectButton);
	horizontalLayout->addWidget(m_monitorButton);
	verticalLayout->addWidget(label);
	verticalLayout->addWidget(m_treeWidget);
	verticalLayout->addLayout(horizontalLayout);

}

void TCP_ClientUI::setupTreeWidget()
{

	// Create tree widget and items
	m_treeWidget = new QTreeWidget(this);
	auto client_treeItem = new QTreeWidgetItem(m_treeWidget);
	m_treeItem_localIP = new QTreeWidgetItem(client_treeItem);
	m_treeItem_localPort = new QTreeWidgetItem(client_treeItem);
	auto remote_treeItem =   new QTreeWidgetItem(m_treeWidget);
	m_treeItem_remoteIP = new QTreeWidgetItem(remote_treeItem);
	m_treeItem_remotePort = new QTreeWidgetItem(remote_treeItem);
	m_treeItem_reconnect = new QTreeWidgetItem(m_treeWidget);
	m_treeItem_state = new QTreeWidgetItem(m_treeWidget);
	m_treeItem_request = new QTreeWidgetItem(m_treeWidget);
	m_treeItem_answer = new QTreeWidgetItem(m_treeWidget);


	// Items text
	auto header = m_treeWidget->headerItem();
	header->setText(1, tr("Value"));
	header->setText(0, tr("Property"));
	client_treeItem->setText(0, tr("Local"));
	m_treeItem_localIP->setText(0, tr("IP"));
	m_treeItem_localPort->setText(0, tr("Port"));
	remote_treeItem->setText(0, tr("Remote"));
	m_treeItem_remoteIP->setText(0, tr("IP"));
	m_treeItem_remotePort->setText(0, tr("Port"));
	m_treeItem_state->setText(0, tr("Status"));
	m_treeItem_reconnect->setText(0, tr("Reconnect"));
	m_treeItem_request->setText(0, tr("Request send"));
	m_treeItem_answer->setText(0, tr("Answer received"));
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
	m_treeItem_reconnect->setCheckState(1,m_clientCore->isActivateReconnect() ? Qt::Checked : Qt::Unchecked);

	connect(m_treeWidget,SIGNAL(itemClicked(QTreeWidgetItem*,int)),this,SLOT(onTreeWidgetItemClicked(QTreeWidgetItem*,int)));
	connect(m_treeWidget,SIGNAL(itemDoubleClicked(QTreeWidgetItem*,int)),this,SLOT(onTreeWidgetItemDoubleClicked(QTreeWidgetItem*,int)));
	connect(m_treeWidget,SIGNAL(itemChanged(QTreeWidgetItem*,int)),this,SLOT(onTreeWidgetItemChanged(QTreeWidgetItem*,int)));
}

void TCP_ClientUI::setupButtons()
{
	m_connectButton = new QPushButton(this);
	m_monitorButton = new QPushButton(this);
	m_connectButton->setText(tr("CONNECT"));
	m_monitorButton->setText(tr("MONITOR"));
	connect(m_connectButton,SIGNAL(pressed()),this,SLOT(onConnectButtonPressed()));
	connect(m_monitorButton,SIGNAL(pressed()),this,SLOT(onMonitorButtonPressed()));
}


void TCP_ClientUI::updateRemoteInfo(bool editable)
{
	m_treeItem_remoteIP->setText(1,m_clientCore->getServerInfo().getIP().toString());
	m_treeItem_remotePort->setText(1,QString::number(m_clientCore->getServerInfo().getPort()));
	m_treeItem_remoteIP->setDisabled(!editable);
	m_treeItem_remotePort->setDisabled(!editable);
}

void TCP_ClientUI::onClientStateChanged(TcpClientStatus state)
{
	switch (state)
	{
		case TcpClientStatus::CLIENT_DISCONNECTED:
			m_treeItem_state->setText(1,tr("CLOSED"));
			m_connectButton->setText("CONNECT");
			m_monitorButton->setDisabled(true);
			m_treeItem_localIP->setText(1, tr("--"));
			m_treeItem_localPort->setText(1, tr("--"));
			m_clientCore->closeClient();
			updateRemoteInfo(true);
			break;

		case TcpClientStatus::CLIENT_CONNECTED:
			m_treeItem_state->setText(1,tr("CONNECTED"));
			m_connectButton->setText("DISCONNECT");
			m_monitorButton->setDisabled(false);
			m_treeItem_localIP->setText(1, m_clientCore->getClientInfo().getIP().toString());
			m_treeItem_localPort->setText(1, QString::number(m_clientCore->getClientInfo().getPort()));
			updateRemoteInfo(false);
			break;

		case TcpClientStatus::CLIENT_TRYING:
			m_treeItem_state->setText(1,tr("TRYING CONNECT"));
			m_connectButton->setText("DISCONNECT");
			m_monitorButton->setDisabled(true);
			m_treeItem_localIP->setText(1, tr("--"));
			m_treeItem_localPort->setText(1, tr("--"));
			updateRemoteInfo(false);
			break;
	};

}

void TCP_ClientUI::onTreeWidgetItemClicked(QTreeWidgetItem* item, int column)
{
	if( item == m_treeItem_reconnect && column == 1)
	{
		if(item->checkState(1))
			m_clientCore->activateReconnect();
		else
			m_clientCore->deactivateReconnect();
	}
}

void TCP_ClientUI::onTreeWidgetItemDoubleClicked(QTreeWidgetItem* item, int column)
{
	bool i1 = (item == m_treeItem_remoteIP && column == 1);
	bool i2 = (item == m_treeItem_remotePort && column == 1);
	bool s1 = (m_clientCore->m_clientState != TcpClientStatus::CLIENT_CONNECTED);
	bool s2 = (m_clientCore->m_clientState != TcpClientStatus::CLIENT_TRYING);

	if((s1 && s2) && (i1 || i2))
	{
		item->setFlags(Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable );
		m_treeWidget->editItem(item,column);
		item->setFlags( Qt::ItemIsEnabled );
	}
}

void TCP_ClientUI::onTreeWidgetItemChanged(QTreeWidgetItem* item, int column)
{
	QRegularExpression ipRegularExpression("^(([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])\\.){3}([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])$");

	if( ((item == m_treeItem_remoteIP)&& column == 1) )
	{
		QString contents = item->data(column,Qt::EditRole).toString();
		if(!contents.contains(ipRegularExpression))
			item->setBackgroundColor(1,Qt::red);
		else
			item->setBackgroundColor(1,Qt::transparent);
	}
	if( ((item == m_treeItem_remotePort)&& column == 1) )
	{
		bool ok;
		item->data(column,Qt::EditRole).toInt(&ok);
		if(!ok)
			item->setBackgroundColor(1,Qt::red);
		else
			item->setBackgroundColor(1,Qt::transparent);
	}
}



void TCP_ClientUI::onConnectButtonPressed()
{
	if(m_clientCore->m_clientState == TcpClientStatus::CLIENT_DISCONNECTED)
	{
		QString ip = m_treeItem_remoteIP->data(1,Qt::DisplayRole).toString();
		uint port = m_treeItem_remotePort->data(1,Qt::DisplayRole).toInt();
		m_clientCore->openClient(QHostAddress(ip),port);
	}
	else
		m_clientCore->closeClient();
}

void TCP_ClientUI::onMonitorButtonPressed()
{
	auto monitor = new TCP_MonitorUI(TcpType::CLIENT);
	connect(m_clientCore,SIGNAL(sg_EventSocket(TcpClientEvent)),monitor,SLOT(onClientEvent(TcpClientEvent)));
	connect(m_clientCore,SIGNAL(sg_StateChanged(TcpClientStatus)),monitor,SLOT(onClientStateChanged(TcpClientStatus)));
	connect(m_clientCore,SIGNAL(sg_answerReady(QByteArray)),monitor,SLOT(onReceived(QByteArray)));
	connect(m_clientCore,SIGNAL(sg_sendRequest(QByteArray)),monitor,SLOT(onSend(QByteArray)));
	connect(monitor,SIGNAL(send(QByteArray)),m_clientCore,SIGNAL(sg_sendRequest(QByteArray)));
	monitor->setCurrentState(m_clientCore->m_clientState);
	monitor->setLocalHost(m_clientCore->getClientInfo());
	monitor->setRemoteHost(m_clientCore->getServerInfo());
	monitor->show();
	QThread::msleep(50);
}

void TCP_ClientUI::onAnswerReceived(QByteArray answer)
{
	Q_UNUSED(answer)
	m_treeItem_answer->setBackgroundColor(1,Qt::green);
	QTimer::singleShot(50,[this]() { m_treeItem_answer->setBackgroundColor(1,Qt::transparent); });
}

void TCP_ClientUI::onRequestSend(QByteArray request)
{
	Q_UNUSED(request)
	m_treeItem_request->setBackgroundColor(1,Qt::red);
	QTimer::singleShot(50,[this]() { m_treeItem_request->setBackgroundColor(1,Qt::transparent); });
}





























