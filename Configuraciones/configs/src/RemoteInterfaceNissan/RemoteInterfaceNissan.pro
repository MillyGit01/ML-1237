#-------------------------------------------------
#
# Project created by QtCreator 2018-09-11T16:56:15
#
#-------------------------------------------------

QT += core gui network websockets webengine webenginewidgets sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = RemoteInterfaceNissan
TEMPLATE = app

QMAKE_CXXFLAGS += -Werror=return-type
QMAKE_CXXFLAGS_RELEASE += -O3

#QMAKE_CXXFLAGS_DEBUG += -fsanitize=address -fno-omit-frame-pointer
#QMAKE_LFLAGS_DEBUG += -fsanitize=address -fno-omit-frame-pointer

#CONFIG += use_gold_linker
CONFIG += c++17

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
    DbManager.cpp \
    TCP_Server_Nissan.cpp \
    main.cpp \
    nissancoremessage.cpp \
    RemoteInterfaceNissan.cpp


HEADERS += \
    DbManager.h \
    PartSupport.h \
    RemoteInterfaceNissan.h \
    RemoteInterfaceNissanSupport.h \
    TCP_Server_Nissan.h \
    nissancoremessage.h


FORMS += \
    RemoteInterfaceNissan.ui

OTHER_FILES += \
    ../../configs/configuration_interface/remote_interface.xml \
    ../../configs/configuration_interface/ric/*.ric

#LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml 08-WebServer 09-RemoteInterface
LIB_DEPENDENCIES += 03-DSIplusUtil 04-Xml 08-WebServer 09-RemoteInterface 22-TcpComm

LIBS += -lssl -lcrypto #para abrir un navegador https en cliente

include(../include.pri)
#include(/home/developer/Projects/CommonLibs/include.pri)
