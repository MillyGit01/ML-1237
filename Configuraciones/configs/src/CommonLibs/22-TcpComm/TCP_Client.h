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
*  @file    TCP_Client.h
*  @author  Daniel Pérez García
*  @date    15/06/2018
*  @version 1.2
*
*  @brief Clase para comunicación TCP desde cliente en base a librerias QT
*
*  @section DESCRIPTION
*
*  Esta clase gestiona una comunicacion cliente-servidor desde el lado cliente.
*  Los métodos de interaccion pueden ser usados desde otro hilo ya que la gestion se hace mediante señales
*/

#ifndef TCP_CLIENT_H
#define TCP_CLIENT_H

#include "TCP_Support.h"
#include <memory>

class TCP_ClientUI;

class TCP_Client : public QObject
{
		Q_OBJECT
		std::unique_ptr<QTcpSocket> m_client;
		TcpClientStatus m_clientState = TcpClientStatus::CLIENT_DISCONNECTED;
		QMutex m_mutex;
		HostInfo m_remoteHost = HostInfo(QHostAddress::Any,8000);
		bool f_Reconnect = true;
		MessageLimit m_answerTrigger = MessageLimit::NONE;
		QByteArray m_endString = QByteArray("\n");

	public:
		explicit TCP_Client(QHostAddress remoteIp = QHostAddress((quint32)0), uint remotePort = 8000, QObject *parent = nullptr);
		~TCP_Client();

		// Client interaction -  La interaccion con el usuario se hace mediante señales para facilitar el trabajo desde otro hilo
		void openClient();
		void openClient(QHostAddress remoteIp, uint remotePort);
		void closeClient();
		void sendToServer(QByteArray message);
		void activateReconnect();
		void deactivateReconnect();
		void setAnswerTriggerType(MessageLimit type);
		MessageLimit answerTriggerType();
		void setEndString(const QByteArray ba) {this->m_endString = ba;}
		QByteArray getEndString() const {return this->m_endString;}


		// Getters
		bool isActivateReconnect()                                      { return f_Reconnect; }
		bool isOpened() const;
		bool isConnected() const;
		TcpClientStatus getTcpState()									{ return m_clientState; }
		HostInfo getClientInfo();
		HostInfo getServerInfo();
		TCP_ClientUI *getUI(QWidget* parent = nullptr);

	private:
		void updateState(TcpClientStatus state);
		void reportEvent(TcpClientEvent event);

	protected slots:
		virtual void answerReady(QByteArray answer) {Q_UNUSED(answer)}

	private slots:
		void onOpen(QHostAddress ip, uint port);
		void onClose();
		void onSend(QByteArray request);
		void connectToServer();
		void OnConnected();
		void onDisconnected();
		void onDataReceived();
		void onErrorOcurred(QAbstractSocket::SocketError error);
		void onEventSocket(TcpClientEvent event);

	signals:
		void sg_openClient(QHostAddress ip, uint port);
		void sg_closeClient();
		void sg_sendRequest(QByteArray);
		void sg_answerReady(QByteArray);
		void sg_EventSocket(TcpClientEvent event);
		void sg_StateChanged(TcpClientStatus status);

		friend  class TCP_ClientUI;
};





#endif // TCP_CLIENT_H

