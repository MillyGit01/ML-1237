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
*/
#include "TCP_Client.h"
#include "TCP_ClientUI.h"
#include <QTcpSocket>
#include <QTimer>
#include <QThread>
#include <QDateTime>
#include <QDebug>
#include <03-DSIplusUtil/LogCompose.h>

TCP_Client::TCP_Client(QHostAddress remoteIp, uint remotePort, QObject *parent) : QObject(parent)
{
	// Register metatypes
	qRegisterMetaType<TcpClientEvent>("TcpClientEvent");
	qRegisterMetaType<TcpClientStatus>("TcpClientStatus");
	qRegisterMetaType<QAbstractSocket::SocketError>("SocketError");
	qRegisterMetaType<QHostAddress>("QHostAddress");

	m_remoteHost.setIP(remoteIp);
	m_remoteHost.setPort(remotePort);

	connect(this,SIGNAL(sg_EventSocket(TcpClientEvent)),this,SLOT(onEventSocket(TcpClientEvent)));
	connect(this,SIGNAL(sg_openClient(QHostAddress,uint)),this,SLOT(onOpen(QHostAddress,uint)));
	connect(this,SIGNAL(sg_closeClient()),this,SLOT(onClose()));
	connect(this,SIGNAL(sg_sendRequest(QByteArray)),this,SLOT(onSend(QByteArray)));
	connect(this,SIGNAL(sg_answerReady(QByteArray)),this,SLOT(answerReady(QByteArray)));
}

TCP_Client::~TCP_Client()
{
}

void TCP_Client::openClient()
{
	openClient(m_remoteHost.getIP(),m_remoteHost.getPort());
}

void TCP_Client::openClient(QHostAddress remoteIp, uint remotePort)
{
	emit sg_openClient(remoteIp,remotePort);
}

void TCP_Client::closeClient()
{
	emit sg_closeClient();
}

void TCP_Client::sendToServer(QByteArray message)
{
	emit sg_sendRequest(message);
}

void TCP_Client::activateReconnect()
{
	if(f_Reconnect)
		return;
	f_Reconnect = true;
	reportEvent(TcpClientEvent::RECONNECT_ACTIVATE);
}

void TCP_Client::deactivateReconnect()
{
	if(!f_Reconnect)
		return;
	f_Reconnect = false;
	reportEvent(TcpClientEvent::RECONNECT_DEACTIVATE);

	if(m_clientState == TcpClientStatus::CLIENT_TRYING)
		updateState(TcpClientStatus::CLIENT_DISCONNECTED);
}

void TCP_Client::setAnswerTriggerType(MessageLimit type)
{
	m_answerTrigger = type;
}

MessageLimit TCP_Client::answerTriggerType()
{
	return m_answerTrigger;
}

bool TCP_Client::isOpened() const
{
    if (m_client) {
        return m_client->isOpen();
    } else {
        return false;
    }
}

void TCP_Client::onOpen(QHostAddress ip, uint port)
{
	QMutexLocker locker(&m_mutex);
	if(m_client)
	{
		reportEvent(TcpClientEvent::BUSY);
		return;
	}
	m_client= std::make_unique<QTcpSocket>();
	connect(m_client.get(),SIGNAL(error(QAbstractSocket::SocketError)),this,SLOT(onErrorOcurred(QAbstractSocket::SocketError)));
	connect(m_client.get(),SIGNAL(connected()),this,SLOT(OnConnected()));
	connect(m_client.get(),SIGNAL(disconnected()),this,SLOT(onDisconnected()));
	connect(m_client.get(),SIGNAL(readyRead()),this,SLOT(onDataReceived()));
	m_remoteHost = HostInfo(ip,port);
	locker.unlock();
	updateState(TcpClientStatus::CLIENT_TRYING);
	connectToServer();
}

void TCP_Client::onClose()
{
	QMutexLocker locker(&m_mutex);
	if(!m_client)
		return;
	reportEvent(TcpClientEvent::DISCONNECT_BY_USER);
	m_client->disconnectFromHost();
	m_client.reset();
}

void TCP_Client::onSend(QByteArray request)
{
	if(m_clientState != TcpClientStatus::CLIENT_CONNECTED)
		return;
	if(m_answerTrigger == MessageLimit::PAYLOAD)
	{
		QString begin = QString(TCP_CLIENT_BEG_TAG + TCP_PAYLOAD_BEG_TAG + "%1" + TCP_PAYLOAD_END_TAG).arg(request.size());
		request.prepend(begin.toUtf8()).append(TCP_CLIENT_END_TAG);
	}
	else if(m_answerTrigger == MessageLimit::END_STRING)
	{
		if(!request.endsWith(m_endString))
		{
			request.append(m_endString);
		}
	}
	m_client->write(request);
	m_client->waitForBytesWritten(500);
}

void TCP_Client::connectToServer()
{
	QMutexLocker locker(&m_mutex);
	if(!m_client)
		return;
	m_client->connectToHost(m_remoteHost.getIP(),m_remoteHost.getPort());
}

void TCP_Client::OnConnected()
{
	reportEvent(TcpClientEvent::CONNECT);
}

void TCP_Client::onDisconnected()
{
	if(m_clientState == TcpClientStatus::CLIENT_DISCONNECTED)
		return;
	if(f_Reconnect)
	{
		reportEvent(TcpClientEvent::TRY_CONNECT);
		connectToServer();
	}
	else
		reportEvent(TcpClientEvent::DISCONNECT);
}

void TCP_Client::onDataReceived()
{
	QByteArray buffer = m_client->readAll();

	if(m_answerTrigger == MessageLimit::PAYLOAD)
	{
		QString beginTag(TCP_SERVER_BEG_TAG);
		QString endtag(TCP_SERVER_END_TAG);
		QString beginPay(TCP_PAYLOAD_BEG_TAG);
		QString endPay(TCP_PAYLOAD_END_TAG);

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
					m_client->waitForReadyRead();
					buffer.append(m_client->read(payloadOut - buffer.size()));
				}
				qint64 data = buffer.size();
				if(data != payloadOut)
					qWarning() << "TCP_CLIENT >> Payload string mismatch regarding server!";
				buffer.remove(buffer.indexOf(endtag),endtag.size());
			}
		}
		else
			return;
	}
	else if(m_answerTrigger == MessageLimit::END_STRING)
	{
		while(!buffer.contains(m_endString.constData()[0]))
		{
			m_client->waitForReadyRead();
			buffer.append(m_client->readAll());
		}
		const QList<QByteArray> bufferList = buffer.split(m_endString.constData()[0]);
		for (const QByteArray &sub_buffer : bufferList) {
			if (sub_buffer.size() > 0) {
				emit sg_answerReady(sub_buffer);
			}
		}
		return;
	}
	//    qDebug() << "RESPUESTA " << bin << buffer << endl;
	emit sg_answerReady(buffer);


}

void TCP_Client::onEventSocket(TcpClientEvent event)
{
	switch (event)
	{

		case TcpClientEvent::TRY_CONNECT:
			DSI_LOG_1(TR("%1: Trying connection to %2").arg(this->metaObject()->className(), m_remoteHost.toString()));
			updateState(TcpClientStatus::CLIENT_TRYING);
			break;
		case TcpClientEvent::CONNECT:
			DSI_LOG_1(TR("%1: Connected to %2 from %3").arg(this->metaObject()->className(),m_remoteHost.toString(),getClientInfo().toString()));
			updateState(TcpClientStatus::CLIENT_CONNECTED);
			break;
		case TcpClientEvent::DISCONNECT:
			DSI_LOG_1(TR("%1: Disconnected.").arg(this->metaObject()->className()));
			updateState(TcpClientStatus::CLIENT_TRYING);
			break;
		case TcpClientEvent::DISCONNECT_BY_USER:
			DSI_LOG_1(TR("%1: Disconnected.").arg(this->metaObject()->className()));
			updateState(TcpClientStatus::CLIENT_DISCONNECTED);
			break;
		case TcpClientEvent::BUSY:
			DSI_LOG_1(TR("%1: %2 busy").arg(this->metaObject()->className(),getClientInfo().toString()));
			break;
		case TcpClientEvent::RECONNECT_ACTIVATE:
			DSI_LOG_1(TR("%1: Reconnect activate.").arg(this->metaObject()->className()));
			break;
		case TcpClientEvent::RECONNECT_DEACTIVATE:
			DSI_LOG_1(TR("%1: Reconnect deactivate.").arg(this->metaObject()->className()));
			break;
		default:
			break;
	}
}

void TCP_Client::onErrorOcurred(QAbstractSocket::SocketError error)
{
	if(!m_client)
		return;
	//QMutexLocker locker(&m_mutex);
	switch (error)
	{
		case QAbstractSocket::ConnectionRefusedError:
			if (m_client->state() == QAbstractSocket::UnconnectedState)
			{
				// locker.unlock();
				if(f_Reconnect)
				{
					updateState(TcpClientStatus::CLIENT_TRYING);
					QTimer::singleShot(500,this,[&]() {  this->connectToServer(); });
				}
				else
				{
					DSI_LOG_WARNING(TR("%1: Impossible to establish connection with %2").arg(this->metaObject()->className(),m_remoteHost.toString()));
					reportEvent(TcpClientEvent::DISCONNECT);
					updateState(TcpClientStatus::CLIENT_DISCONNECTED);
				}
			}

			break;
		default:
			Q_ASSERT_X(1,"TCP_Sockets::OnErrorOcurred","error unknown");
			break;
	}
}

bool TCP_Client::isConnected() const
{
	if(!m_client)
		return false;
	return m_clientState == TcpClientStatus::CLIENT_CONNECTED;
}


HostInfo TCP_Client::getServerInfo()
{
	return m_remoteHost;
}

HostInfo TCP_Client::getClientInfo()
{
	HostInfo clientInfo;
	if(m_client)
		clientInfo = HostInfo(m_client->localAddress(),m_client->localPort());
	return clientInfo;
}

TCP_ClientUI* TCP_Client::getUI(QWidget *parent)
{
	return new TCP_ClientUI(this,parent);
}

void TCP_Client::updateState(TcpClientStatus state)
{
	if(m_clientState == state)
		return;
	m_clientState = state;
	emit sg_StateChanged(m_clientState);
}

void TCP_Client::reportEvent(TcpClientEvent event)
{
	emit sg_EventSocket(event);
}


