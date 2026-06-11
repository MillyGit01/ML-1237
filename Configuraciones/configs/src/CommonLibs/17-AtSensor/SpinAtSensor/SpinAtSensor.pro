QT       += core gui widgets xml network quick

TARGET = SpinAtSensor

TEMPLATE = lib
CONFIG += c++20
DEFINES += SPINATSENSOR_LIBRARY


DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
        SpinAtSensor.cpp \
        main.cpp


HEADERS += \
        SpinAtSensor.h \
        SpinAtSensor_global.h

include(../AtLibs.pri)

USE_QWT = yes
LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml  15-DSIsensorConcurrentInterface AtSensorBase 15-Camera SpinAtScan
include(../include.pri)

