#-------------------------------------------------
#
# Project created by QtCreator 2016-08-22T09:44:33
#
#-------------------------------------------------

QT       += widgets

TARGET = 15-DSIsensorConcurrentInterface
TEMPLATE = lib

DEFINES += DSISENSORCONCURRENINTERFACE_LIBRARY

SOURCES += \
    DSIscanConcurrent.cpp \
    DSIsensorConcurrentInterface.cpp

HEADERS += \
    DSIscanCamera.h \
    DSIscanConcurrent.h \
    DSIsensorConcurrentInterface.h


include (../include.pri)
