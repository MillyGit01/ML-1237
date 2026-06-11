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
*  @file    TCP_MainWindow.cpp
*  @author  Daniel Pérez García
*  @date    19/06/2018
*  @version 1.0
*/

#include "TCP_MainWindow.h"
#include <QThread>
#include <QHostAddress>
#include <QDockWidget>
#include <QObject>
#include "TCP_Client.h"
#include "TCP_ClientUI.h"
#include "TCP_Server.h"
#include "TCP_ServerUI.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

TCP_MainWindow::TCP_MainWindow(QWidget *parent) : QWidget(parent)
{
	m_clientThread = new QThread();
    m_clientThread2 = new QThread();
	m_serverThread = new QThread();
	m_clientThread->start();
    m_clientThread2->start();
	m_serverThread->start();

    m_client = new TCP_Client(QHostAddress("192.168.10.9"),8000);
	m_client->moveToThread(m_clientThread);

    m_client2 = new TCP_Client(QHostAddress("192.168.10.9"),8000);
    m_client2->moveToThread(m_clientThread2);

	m_server = new TCP_Server(QHostAddress::Any,8000);
	m_server->moveToThread(m_serverThread);

    this->setWindowTitle("-    TCP TESTER    -    DSI Plus  (CIN Group)");

    auto horizontalLayout = new QHBoxLayout(this);
    horizontalLayout->setSpacing(6);
    horizontalLayout->setContentsMargins(11, 11, 11, 11);
    auto verticalLayout = new QVBoxLayout();
    verticalLayout->setSpacing(6);

    verticalLayout->addWidget(m_client->getUI(this));
    verticalLayout->addWidget(m_client2->getUI(this));
    horizontalLayout->addLayout(verticalLayout);
    horizontalLayout->addWidget(m_server->getUI(this));


    /*auto dockWidget = new QDockWidget(this);
	dockWidget->setWidget(m_client->getUI(this));
	this->addDockWidget(static_cast<Qt::DockWidgetArea>(1), dockWidget);

	auto dockWidget2 = new QDockWidget(this);
	dockWidget2->setWidget(m_server->getUI(this));
	this->addDockWidget(static_cast<Qt::DockWidgetArea>(2), dockWidget2);
*/
}

TCP_MainWindow::~TCP_MainWindow()
{
	delete m_client;
	delete m_server;
	delete m_clientThread;
    delete m_serverThread;
}
