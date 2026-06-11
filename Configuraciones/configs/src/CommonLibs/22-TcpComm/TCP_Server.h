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
 ****************************************************************************/
/**
 *  @file    TCP_Server.h
 *  @author  Daniel Pérez García
 *  @date    15/06/2018
 *  @version 1.2
 *
 *  @brief Clase para comunicacion TCP desde servidor en base a librerias QT
 *
 *  @section DESCRIPTION
 *
 *  Esta clase gestiona una comunicacion cliente-servidor desde el lado servidor.
 *  Los métodos de interaccion pueden ser usados desde otro hilo ya que la gestion se hace mediante señales
 */

#ifndef TCP_SERVER_H
#define TCP_SERVER_H


#include "TCP_Support.h"
#include <memory>

class TCP_ServerUI;
class TCP_Server : public QObject
{
		Q_OBJECT
	protected:
		std::unique_ptr<QTcpServer> m_server;
		TcpServerStatus m_serverState = TcpServerStatus::SERVER_CLOSED;
		QMutex m_mutex;
		HostInfo m_host = HostInfo(QHostAddress::Any,8050);
		MessageLimit m_answerTrigger = MessageLimit::NONE;
		QByteArray m_endString = QByteArray("\n");

	protected:
		QMap<int,QTcpSocket*> m_clients;

	public:
		explicit TCP_Server(QHostAddress ip = QHostAddress((quint32)0), uint port=8050, QObject *parent = nullptr);
		~ TCP_Server();

		void openServer();
		void openServer(QHostAddress ip, uint port);
		void closeServer();
		void closeRemoteClient(int id);
		void send(const QByteArray& message , int id);
		void activateServerAccepting();
		void deactivateServerAccepting();
		void pauseAccepting(bool pause);
		void activatePayloadString();
		void deactivatePayloadString();
		void setAnswerTriggerType(MessageLimit type);
		MessageLimit answerTriggerType();
		void setEndString(const QByteArray ba) {this->m_endString = ba;}

		QList<int> getIdClients() const											{ return m_clients.keys(); }
		int getIdClient(HostInfo host) const;
		bool isServerListening() const											{ if(!m_server) return 0; return m_server->isListening(); }
		bool isOpened() const													{ return bool(m_server); }
		HostInfo getServerInfo() const;
		HostInfo getClientInfo(int id) const;
		TcpServerStatus getTcpState() const										{ return m_serverState; }
		TCP_ServerUI *getUI(QWidget* parent);

	private:
		void updateState(TcpServerStatus state)									{ m_serverState = state; emit sg_StateChanged(m_serverState); }
		void reportEvent(TcpServerEvent event, HostInfo remote = HostInfo())	{ emit sg_EventSocket(event,remote); }

	protected slots:
		virtual void requestReady(QByteArray answer,int clientID) { Q_UNUSED(answer); Q_UNUSED(clientID); }

	private slots:
		void onOpen(QHostAddress ip, uint port);
		void onClosed();
		void onSend(QByteArray mssg,int id);
		void onCloseClient(int id);
		void onDisconnected();
		void onDataReceived();
		void onNewConnectionRequested();
		void onErrorOcurred(QAbstractSocket::SocketError error);
		void onEventSocket(TcpServerEvent event,HostInfo remoteInfo);

	signals:
		void sg_openServer(QHostAddress, uint);
		void sg_closeServer();
		void sg_closeClient(int id);
		void sg_sendAnswer(QByteArray mssg, int id);
		void sg_requestReady(QByteArray,int);
		void sg_EventSocket(TcpServerEvent event,HostInfo remoteInfo = HostInfo());
		void sg_StateChanged(TcpServerStatus status);

		friend  class TCP_ServerUI;
};



#endif // TCP_SERVER_H

