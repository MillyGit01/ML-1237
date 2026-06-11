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
*  @file    TCP_ClientUI.h
*  @author  Daniel Pérez García
*  @date    16/06/2018
*  @version 1.2
*  @brief Clase gestion de TCP_Client mediante interfaz de usuario
*
*/
#ifndef TCP_CLIENTUI_H
#define TCP_CLIENTUI_H

#include <QWidget>
#include "TCP_Client.h"

class QTreeWidget;
class QTreeWidgetItem;
class QPushButton;

class TCP_ClientUI : public QWidget
{
		Q_OBJECT
		TCP_Client* m_clientCore;
		QTreeWidget* m_treeWidget;
		QTreeWidgetItem* m_treeItem_localIP;
		QTreeWidgetItem* m_treeItem_localPort;
		QTreeWidgetItem* m_treeItem_remoteIP;
		QTreeWidgetItem* m_treeItem_remotePort;
		QTreeWidgetItem* m_treeItem_reconnect;
		QTreeWidgetItem* m_treeItem_state;
		QTreeWidgetItem* m_treeItem_request;
		QTreeWidgetItem* m_treeItem_answer;
		QPushButton* m_connectButton;
		QPushButton* m_monitorButton;

	public:
		explicit TCP_ClientUI(QWidget *parent = 0) : QWidget(parent){ setupUI();}
		explicit TCP_ClientUI(TCP_Client *core, QWidget *parent = 0);
		~TCP_ClientUI();
	private:
		void setupUI();
		void setupTreeWidget();
		void setupButtons();
		void updateRemoteInfo(bool editable = false);
	private slots:
		void onClientStateChanged(TcpClientStatus state);
		void onTreeWidgetItemClicked(QTreeWidgetItem*item, int column);
		void onTreeWidgetItemDoubleClicked(QTreeWidgetItem * item, int column);
		void onTreeWidgetItemChanged(QTreeWidgetItem * item, int column);
		void onConnectButtonPressed();
		void onMonitorButtonPressed();
		void onAnswerReceived(QByteArray asnwer);
		void onRequestSend(QByteArray request);


};

#endif // TCP_CLIENTUI_H
