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
*  @file    TCP_MonitorUI.cpp
*  @author  Daniel Pérez García
*  @date    19/06/2018
*  @version 1.0
*/

#ifndef TCP_MONITORUI_H
#define TCP_MONITORUI_H

#include <QWidget>
#include "TCP_Support.h"

namespace Ui { class TCP_MonitorUI;}

class TCP_MonitorUI : public QWidget
{
		Q_OBJECT
		TcpType m_type;
		HostInfo m_local;
		HostInfo m_remote;
		bool m_printTime = true;


	public:
		explicit TCP_MonitorUI(TcpType type, QWidget *parent = 0);
		~TCP_MonitorUI();
		void setCurrentState(TcpServerStatus state);
		void setCurrentState(TcpClientStatus state);
		void setLocalHost(HostInfo local);
		void setRemoteHost(HostInfo remote);


	public slots:
		void onServerStateChanged(TcpServerStatus state);
		void onServerEvent(TcpServerEvent event,  HostInfo client);
		void onClientStateChanged(TcpClientStatus state);
		void onClientEvent(TcpClientEvent event);
		void onReceived(QByteArray received);
		void onSend(QByteArray mssg);
	signals:
		void send(QByteArray);

	private slots:
		void on_toSendButton_clicked();

	private:
		Ui::TCP_MonitorUI *ui = NULL;
};

#endif // TCP_MONITORUI_H
