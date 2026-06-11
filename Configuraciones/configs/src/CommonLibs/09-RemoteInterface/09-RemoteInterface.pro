#-------------------------------------------------
#
# Project created by QtCreator 2018-09-04T23:26:38
#
#-------------------------------------------------

QT	+=	xml gui network websockets sql webengine

TARGET	=	09-RemoteInterface
TEMPLATE	=	lib

QMAKE_CXXFLAGS += -Werror=return-type

CONFIG += use_gold_linker
CONFIG += c++17

QMAKE_CXXFLAGS_RELEASE += -O3

DEFINES += REMOTEINTERFACE_LIBRARY
DEFINES += QT_DEPRECATED_WARNINGS

WEB_INSTALL = $$(REMOTE_WEB_PATH)
message(Installing  $$(REMOTE_WEB_PATH) web 0 $(WEB_INSTALL))
!isEmpty($(WEB_INSTALL)) {
message(Installing web 1)
webfiles.files = web
webfiles.path =$$(REMOTE_WEB_PATH)
INSTALLS += webfiles
}


SOURCES += \
    InteractiveTable.cpp \
    Part.cpp \
    RemoteInterface.cpp \
    RiWidget.cpp \
    UserData.cpp \
    SignalData.cpp \
    ClientConnection.cpp
 #    ClientLogginControl.cpp

HEADERS += \
    InteractiveTable.h \
    Part.h \
    RemoteInterface.h \
    RiWidget.h \
    UserData.h \
    SignalData.h \
    RemoteInterface_common.h \
    ClientConnection.h
 #    ClientLogginControl.h


LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml 08-WebServer
include(../include.pri)
