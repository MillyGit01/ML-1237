QT       += core gui  widgets network

TARGET = 22-TcpComm

#CONFIG += tcp_interface_example

TEMPLATE = lib

CONFIG += c++14

SOURCES += TCP_ServerUI.cpp \
	TCP_Server.cpp \
	TCP_MonitorUI.cpp \
	TCP_ClientUI.cpp \
	TCP_Client.cpp

HEADERS  += TCP_Support.h \
	TCP_ServerUI.h \
	TCP_Server.h \
	TCP_MonitorUI.h \
	TCP_ClientUI.h \
	TCP_Client.h

FORMS    += TCP_MonitorUI.ui


tcp_interface_example{
    message(tcp_interface_example);
    SOURCES += main.cpp \
	    TCP_MainWindow.cpp
    HEADERS  += TCP_MainWindow.h
    FORMS    +=
    TEMPLATE -= lib
    TEMPLATE += app
}
LIB_DEPENDENCIES +=  02-AuxFunctions 03-DSIplusUtil 04-Xml
include(../include.pri);
