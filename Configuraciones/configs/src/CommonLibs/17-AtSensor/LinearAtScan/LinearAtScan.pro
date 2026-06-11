#-------------------------------------------------
#
# Project created by QtCreator 2020-05-22T13:36:04
#
#-------------------------------------------------

QT       += widgets quick network xml

TARGET = LinearAtScan
TEMPLATE = lib

CONFIG += c++20
DEFINES += LINEARATSCAN_LIBRARY

DEFINES += QT_DEPRECATED_WARNINGS



SOURCES += \
        LinearAtScan.cpp

HEADERS += \
        LinearAtScan.h \
        linearatscan_global.h 

include(../AtLibs.pri)

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml  15-Camera AtSensorBase
include(../include.pri)
