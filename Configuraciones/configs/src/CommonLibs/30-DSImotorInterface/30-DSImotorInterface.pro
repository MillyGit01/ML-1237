#-------------------------------------------------
#
# Project created by QtCreator 2015-10-22T09:51:07
#
#-------------------------------------------------

TARGET = 30-DSImotorInterface
TEMPLATE = lib

DEFINES += DSIMOTORINTERFACE_LIBRARY

include(../include.pri)

SOURCES += DSImotorInterface.cpp

HEADERS += DSImotorInterface.h \
    Errors.h

unix {
    target.path = /usr/lib
    INSTALLS += target
}
