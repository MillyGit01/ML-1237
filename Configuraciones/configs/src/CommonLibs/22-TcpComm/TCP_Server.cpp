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

#include "TCP_Server.h"
#include "TCP_ServerUI.h"
#include <QTcpSocket>
#include <QNetworkInterface>
#include <03-DSIplusUtil/LogCompose.h>

TCP_Server::TCP_Server(QHostAddress ip, uint port, QObject *parent) : QObject(parent)
{
	// Register mata types
	qRegisterMetaType<TcpServerEvent>("TcpServerEvent");
	qRegisterMetaType<TcpServerStatus>("TcpServerStatus");
	qRegisterMetaType<QAbstractSocket::SocketError>("SocketError");
	qRegisterMetaType<QHostAddress>("QHostAddress");

	m_host.setIP(ip);
	m_host.setPort(port);

	connect(this,SIGNAL(sg_EventSocket(TcpServerEvent,HostInfo)),this,SLOT(onEventSocket(TcpServerEvent,HostInfo)));
	connect(this,SIGNAL(sg_openServer(QHostAddress,uint)),this,SLOT(onOpen(QHostAddress,uint)));
	connect(this,SIGNAL(sg_closeServer()),this,SLOT(onClosed()));
	connect(this,SIGNAL(sg_closeClient(int)),this,SLOT(onCloseClient(int)));
	connect(this,SIGNAL(sg_sendAnswer(QByteArray,int)),this,SLOT(onSend(QByteArray,int)));
	connect(this,SIGNAL(sg_requestReady(QByteArray,int)),this,SLOT(requestReady(QByteArray,int)));
}

TCP_Server::~TCP_Server()
{
	m_server->close();
}

void TCP_Server::openServer()
{
	emit sg_openServer(m_host.getIP(),m_host.getPort());
}

void TCP_Server::openServer(QHostAddress ip, uint port)
{
	emit sg_openServer(ip,port);
}

void TCP_Server::closeServer()
{
	emit sg_closeServer();
}

void TCP_Server::closeRemoteClient(int id)
{
	emit sg_closeClient(id);
}

void TCP_Server::activateServerAccepting()
{
	this->pauseAccepting(false);
}

void TCP_Server::deactivateServerAccepting()
{
	this->pauseAccepting(true);
}

void TCP_Server::onOpen(QHostAddress ip, uint port)
{
	QMutexLocker locker(&m_mutex);
	if (m_server)
	{
		reportEvent(TcpServerEvent::BUSY);
		return;
	}
	m_host.setIP(ip);
	m_host.setPort(port);
	m_server = std::make_unique<QTcpServer>();
	connect(m_server.get(),SIGNAL(newConnection()),this,SLOT(onNewConnectionRequested()));
	if (m_server->listen(m_host.getIP(),m_host.getPort()))
		reportEvent(TcpServerEvent::LISTEN);
	else
		reportEvent(TcpServerEvent::LISTEN_ERROR);
}

void TCP_Server::onClosed()
{
	if(!m_server)
		return;
	m_server->close();
	m_clients.clear();
	reportEvent(TcpServerEvent::CLOSE);
}

void TCP_Server::onSend(QByteArray mssg, int id)
{
	if(m_clients.contains(id))
	{
		if(m_answerTrigger == MessageLimit::PAYLOAD)
		{
			QString beginTag = QString("<TCP_SERVER_STRING><PAYLOAD>%1</PAYLOAD>").arg(mssg.size());
			QString endTag("</TCP_SERVER_STRING>");
			mssg.prepend(beginTag.toUtf8()).append(endTag.toUtf8());
		}
		else if(m_answerTrigger == MessageLimit::END_STRING)
		{
			if(mssg.endsWith(m_endString))
			{
				mssg.append(m_endString);
			}
		}
		m_clients.value(id)->write(mssg);
	}
}

void TCP_Server::onCloseClient(int id)
{
	if(m_clients.contains(id))
		m_clients[id]->disconnectFromHost();
}

void TCP_Server::send(const QByteArray& message, int id)
{
	if(m_clients.contains(id))
		emit sg_sendAnswer(message,id);
}


void TCP_Server::onNewConnectionRequested()
{
	QMutexLocker locker(&m_mutex);
	QTcpSocket* cSock = m_server->nextPendingConnection();
	if (cSock == nullptr)
		reportEvent(TcpServerEvent::CLIENT_FAILED);
	else
	{
		int id = (!m_clients.count()) ? 0 : m_clients.lastKey() + 1;
		connect(cSock,SIGNAL(error(QAbstractSocket::SocketError)),this,SLOT(onErrorOcurred(QAbstractSocket::SocketError)));
		connect(cSock,SIGNAL(disconnected()),this,SLOT(onDisconnected()));
		connect(cSock,SIGNAL(readyRead()),this,SLOT(onDataReceived()));
		m_clients.insert(id,cSock);
		reportEvent(TcpServerEvent::CLIENT_CONNECTED,HostInfo(cSock->peerAddress(),cSock->peerPort()));
	}
}

void TCP_Server::onDisconnected()
{
	QTcpSocket* cSock = dynamic_cast<QTcpSocket*>(sender());
	if(!cSock)
		return;
	int id = m_clients.key(cSock);
	reportEvent(TcpServerEvent::CLIENT_DISCONNECTED,HostInfo(cSock->peerAddress(),cSock->peerPort()));
	m_clients.remove(id);
	cSock->deleteLater();
	return;
}

void TCP_Server::pauseAccepting(bool pause)
{
	if(!m_server)
		return;
	if(!pause)
	{
		m_server->resumeAccepting();
		reportEvent(TcpServerEvent::LISTEN);
	}
	else
	{
		m_server->pauseAccepting();
		reportEvent(TcpServerEvent::LISTEN_PAUSE);
	}
}

void TCP_Server::activatePayloadString()
{
	m_answerTrigger = MessageLimit::PAYLOAD;
}

void TCP_Server::deactivatePayloadString()
{
	m_answerTrigger = MessageLimit::NONE;
}

void TCP_Server::setAnswerTriggerType(MessageLimit type)
{
	m_answerTrigger = type;
}

MessageLimit TCP_Server::answerTriggerType()
{
	return m_answerTrigger;
}

int TCP_Server::getIdClient(HostInfo host) const
{
	foreach (QTcpSocket* socket, m_clients.values())
	{
		HostInfo socketAddress(socket->peerAddress(),socket->peerPort());
		if(host == socketAddress)
		{
			return m_clients.key(socket);
		}
	}
	return -1;
}


void TCP_Server::onDataReceived()
{
	QTcpSocket* cSock = dynamic_cast<QTcpSocket*>(sender());
	if(!cSock)
		return;
	QByteArray buffer =  cSock->readAll();

	if(m_answerTrigger == MessageLimit::PAYLOAD)
	{
		QString beginTag("<TCP_CLIENT_STRING>");
		QString endtag("</TCP_CLIENT_STRING>");
		QString beginPay("<PAYLOAD>");
		QString endPay("</PAYLOAD>");

		if(buffer.contains(beginTag.toUtf8()) && buffer.contains(beginPay.toUtf8()) && buffer.contains(endPay.toUtf8()))
		{
			buffer.remove(0,buffer.indexOf(beginTag));
			if(buffer.indexOf(beginTag) + beginTag.size() ==  buffer.indexOf(beginPay))
			{
				qint64 beginPayload =  buffer.indexOf(beginPay) + beginPay.size();
				int payloadOut = buffer.mid(beginPayload, buffer.indexOf(endPay) - beginPayload).toInt();
				payloadOut += endtag.size();
				buffer.remove(0, buffer.indexOf(endPay) + endPay.size());
				while(buffer.size() < payloadOut)
				{
					cSock->waitForReadyRead();             // TODO Hacer caso a timeout
					buffer.append(cSock->read(payloadOut - buffer.size()));
				}
				qint64 data = buffer.size();
				if(data != payloadOut)
					qWarning() << "TCP SERVER >> Payload string mismatch regarding server!";
				buffer.remove(buffer.indexOf(endtag),endtag.size());
			}
		}
		else
			return;
	}
	else if(m_answerTrigger == MessageLimit::END_STRING)
	{
		while(!buffer.contains(m_endString))
		{
			cSock->waitForReadyRead();
			buffer.append(cSock->readAll());
		}
		const QList<QByteArray> bufferList = buffer.split(m_endString.constData()[0]);
		for (const QByteArray &sub_buffer : bufferList)
		{
			if (sub_buffer.size() > 0) {
				emit sg_requestReady(sub_buffer, m_clients.key(cSock));
			}
		}
		return;
	}
	emit sg_requestReady(buffer, m_clients.key(cSock));

	
}


void TCP_Server::onErrorOcurred(QAbstractSocket::SocketError error)
{
	QTcpSocket* cSock = dynamic_cast<QTcpSocket*>(sender());
	(void) cSock;
	switch (error)
	{
		default:
			Q_ASSERT_X(1,"TCP_Sockets::OnErrorOcurred","error unknown");
			break;
	}
}

HostInfo TCP_Server::getServerInfo() const
{
	return m_host;
}

HostInfo TCP_Server::getClientInfo(int id) const
{
	QTcpSocket* client = m_clients.value(id,nullptr);
	if(!client)
		return HostInfo();
	return HostInfo(client->peerAddress(),client->peerPort());

}

TCP_ServerUI *TCP_Server::getUI(QWidget *parent)
{
	return new TCP_ServerUI(this,parent);
}


void TCP_Server::onEventSocket(TcpServerEvent event, HostInfo remoteInfo)
{
	switch (event)
	{
		case TcpServerEvent::LISTEN:
			DSI_LOG_1(TR("SERVER: listening in")<<m_host.toString());
			updateState(TcpServerStatus::SERVER_LISTENING);
			break;
		case TcpServerEvent::LISTEN_PAUSE:
			DSI_LOG_1(TR("SERVER: listening paused"));
			updateState(TcpServerStatus::SERVER_PAUSED);
			break;
		case TcpServerEvent::CLOSE:
			DSI_LOG_1(TR("SERVER: closed"));
			updateState(TcpServerStatus::SERVER_CLOSED);
			break;
		case TcpServerEvent::LISTEN_ERROR:
			DSI_LOG_1(TR("SERVER: can't listen in: ")<<m_host.toString());
			break;
		case TcpServerEvent::ERROR:
			DSI_LOG_1(TR("SERVER: Error found in server."));
			break;
		case TcpServerEvent::BUSY:
			DSI_LOG_1(TR("SERVER: It already exists a server opened: ")<<m_host.toString());
			break;
		case TcpServerEvent::CLIENT_CONNECTED:
			DSI_LOG_1(TR("SERVER: New connection established with client: ")<<remoteInfo.toString());
			break;
		case TcpServerEvent::CLIENT_DISCONNECTED:
			DSI_LOG_1(TR("SERVER: Client ")<<remoteInfo.toString()<<" disconnected.");
			break;
		case TcpServerEvent::CLIENT_FAILED:
			DSI_LOG_WARNING(TR("SERVER: New client connection failed"));
			break;
		default:
			break;
	}
}
