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
*  @file    TCP_MonitorUI.h
*  @author  Daniel Pérez García
*  @date    19/06/2018
*  @version 1.0
*/
#include "TCP_MonitorUI.h"
#include "ui_TCP_MonitorUI.h"
#include <QElapsedTimer>
#include <QDateTime>
TCP_MonitorUI::TCP_MonitorUI(TcpType type, QWidget *parent) : QWidget(parent), m_type(type), ui(new Ui::TCP_MonitorUI)
{
	ui->setupUi(this);
	if(type == TcpType::CLIENT)
	{
		ui->localLabel->setText("Client");
		ui->remoteLabel->setText("Server");
		ui->receivedLabel->setText("Received answers:");
		ui->sendLabel->setText("Send requests:");
		ui->eventsLabel->setText("Client events:");
	}
	else
	{
		ui->localLabel->setText("Server");
		ui->remoteLabel->setText("Client");
		ui->receivedLabel->setText("Received requests:");
		ui->sendLabel->setText("Send answers:");
		ui->eventsLabel->setText("Server events:");
	}
}

TCP_MonitorUI::~TCP_MonitorUI()
{
	delete ui;
}

void TCP_MonitorUI::setCurrentState(TcpServerStatus state)
{
	QString stateString;
	switch (state)
	{
		case TcpServerStatus::SERVER_CLOSED:
			stateString = "SERVER CLOSED";
			break;
		case TcpServerStatus::SERVER_LISTENING:
			stateString = "SERVER LISTENING";
			break;
		case TcpServerStatus::SERVER_PAUSED:
			stateString = "SERVER ACCEPTING PAUSED";
			break;
	};
	ui->currentState->setText(stateString);
}

void TCP_MonitorUI::setCurrentState(TcpClientStatus state)
{
	QString stateString;
	switch (state)
	{
		case TcpClientStatus::CLIENT_DISCONNECTED:
			stateString = "CLIENT DISCONNECTED";
			break;
		case TcpClientStatus::CLIENT_CONNECTED:
			stateString = "CLIENT CONNECTED";
			break;
		case TcpClientStatus::CLIENT_TRYING:
			stateString = "CLIENT TRYING";
			break;
	};
	ui->currentState->setText(stateString);
}

void TCP_MonitorUI::setLocalHost(HostInfo local)
{
	m_local = local;
	ui->localLineEdit->setText(local.toString());
	QString tittle = QString("%1 - %2").arg(((m_type == TcpType::CLIENT) ? "CLIENT" : "SERVER")).arg(local.toString());
	this->setWindowTitle(tittle);
}

void TCP_MonitorUI::setRemoteHost(HostInfo remote)
{
	m_remote = remote;
	ui->remoteLineEdit->setText(remote.toString());
}


void TCP_MonitorUI::onServerStateChanged(TcpServerStatus state)
{
	setCurrentState(state);
}

void TCP_MonitorUI::onServerEvent(TcpServerEvent event, HostInfo client)
{
	QString eventString;
	switch (event)
	{
		case TcpServerEvent::LISTEN:
			// eventString = QString("SERVER: listening in %1").arg(m_host.toString());
			break;
		case TcpServerEvent::LISTEN_PAUSE:
			eventString = QString("SERVER: listening paused");
			break;
		case TcpServerEvent::CLOSE:
			eventString = QString("SERVER: closed");
			break;
		case TcpServerEvent::LISTEN_ERROR:
			eventString = QString("SERVER: can't listen in: ").append(client.toString());
			break;
		case TcpServerEvent::ERROR:
			eventString = QString("SERVER: Error found in server");
			break;
		case TcpServerEvent::BUSY:
			//  eventString = QString("SERVER: It already exists a server opened: ").append(m_host.toString());
			break;
		case TcpServerEvent::CLIENT_CONNECTED:
			eventString = QString("SERVER: New connection established with client: ").append(client.toString());
			break;
		case TcpServerEvent::CLIENT_DISCONNECTED:
			eventString = QString("SERVER: Client  %1 disconnected").arg(client.toString());
			break;
		case TcpServerEvent::CLIENT_FAILED:
			eventString = QString("SERVER: New client connection failed");
			break;
		default:
			break;
	}
	eventString.append("\n");
	ui->eventsText->moveCursor(QTextCursor::EndOfLine);
	ui->eventsText->insertPlainText(eventString);
}

void TCP_MonitorUI::onClientStateChanged(TcpClientStatus state)
{
	setCurrentState(state);
}

void TCP_MonitorUI::onClientEvent(TcpClientEvent event)
{
	QString eventString;
	switch (event)
	{

		case TcpClientEvent::TRY_CONNECT:
			eventString = QString("CLIENT: Trying connection to: ").append(m_remote.toString()).append(".");
			break;
		case TcpClientEvent::CONNECT:
			eventString = QString("CLIENT: Connected to: ").append(m_remote.toString()).append(" from: ").append(m_local.toString()).append(".");
			break;
		case TcpClientEvent::DISCONNECT:
			eventString = QString( "CLIENT: Disconnected.");
			break;
		case TcpClientEvent::BUSY:
			eventString = QString("CLIENT: ").append(m_local.toString()).append(" busy.");
			break;
		case TcpClientEvent::RECONNECT_ACTIVATE:
			eventString = QString("CLIENT: Reconnect activate.");
			break;
		case TcpClientEvent::RECONNECT_DEACTIVATE:
			eventString = QString("CLIENT: Reconnect deactivate.");
			break;
		default:
			break;
	}
	eventString.append("\n");
	ui->eventsText->moveCursor(QTextCursor::EndOfLine);
	ui->eventsText->insertPlainText(eventString);
}

void TCP_MonitorUI::onReceived(QByteArray received)
{

	static QElapsedTimer el;
	QString currentTime =  QDateTime::currentDateTime().toString("HH:mm:ss:zzz ->");
	if(!el.isValid())
		ui->receivedInterval->setText("0");
	else
		ui->receivedInterval->setText(QString::number(el.elapsed()));
	el.start();
	if(m_printTime)
		received.prepend(currentTime.toUtf8());
	if(!received.contains("\n"))
		received.append("\n");

	if(ui->receivedPause->isChecked())
	{
		QTextCursor c = ui->receivedText->textCursor();
		c.beginEditBlock();
		c.movePosition(QTextCursor::End);
		c.insertText(received);
		c.endEditBlock();
	}
	else
	{
		ui->receivedText->moveCursor(QTextCursor::EndOfLine);
		ui->receivedText->insertPlainText(received);
	}
}

void TCP_MonitorUI::onSend(QByteArray mssg)
{
	QString currentTime =  QDateTime::currentDateTime().toString("HH:mm:ss:zzz ->");
	static QElapsedTimer el;
	if(!el.isValid())
		ui->sendInterval->setText("0");
	else
		ui->sendInterval->setText(QString::number(el.elapsed()));
	el.start();
	if(m_printTime)
		mssg.prepend(currentTime.toUtf8());
	if(!mssg.contains("\n"))
		mssg.append("\n");

	if(ui->sendPause->isChecked())
	{
		QTextCursor c = ui->sendText->textCursor();
		c.beginEditBlock();
		c.movePosition(QTextCursor::End);
		c.insertText(mssg);
		c.endEditBlock();
	}
	else
	{
		ui->sendText->moveCursor(QTextCursor::EndOfLine);
		ui->sendText->insertPlainText(mssg);
	}


}

void TCP_MonitorUI::on_toSendButton_clicked()
{
	if(ui->toSendLineEdit->text().isEmpty())
		return;
	QString mssg = ui->toSendLineEdit->text();
	if(ui->newLineChecBox->isChecked())
		mssg.append("\n");
	if(ui->returCarriage->isChecked())
		mssg.append("\r");
	if(ui->endCheckBox->isChecked())
		mssg.append("\0");
	QByteArray toSend = mssg.toUtf8();
	emit send(toSend);
	ui->toSendLineEdit->clear();
}
