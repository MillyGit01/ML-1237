#-------------------------------------------------
#
# Project created by QtCreator 2020-05-13T13:05:58
#
#-------------------------------------------------

QT       += core gui widgets xml network

CONFIG += c++20

TARGET = LinearAtSensor
TEMPLATE = lib

DEFINES += LINEARATSENSOR_LIBRARY

#QMAKE_CXXFLAGS += -fpermissive
QMAKE_CXXFLAGS += -save-temps

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
        LinearAtSensor.cpp \
        LinearAtSensorGui.cpp \
        main.cpp

HEADERS += \
        LinearAtSensor.h \
        LinearAtSensorGui.h \
        linearatsensor_global.h 

include(../AtLibs.pri)


USE_QWT=yes
LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml 05-QtUtils  15-DSIsensorConcurrentInterface AtSensorBase 15-Camera LinearAtScan
include(../include.pri)

FORMS += \
    LinearAtSensorGui.ui
