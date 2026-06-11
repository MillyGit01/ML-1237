QT       += core xml widgets gui qml


TARGET = Machine

VERSION = 1.1.0

TEMPLATE = lib

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

HEADERS += \
    Machine.h \
    MachineAction.h \
    MachineEntity.h \
    MachineErrors.h \
    MachineScriptReader.h \
	MachineSequence.h \
	Measurement.h \
	MeasurementPool.h \
    MeasurementWidget.h

SOURCES += \
    Machine.cpp \
    MachineAction.cpp \
    MachineEntity.cpp \
    MachineScriptReader.cpp \
	MachineSequence.cpp \
	Measurement.cpp \
	MeasurementPool.cpp \
    MeasurementWidget.cpp

LIB_DEPENDENCIES += 03-DSIplusUtil 04-Xml 15-DSIsensorConcurrentInterface  MachineKinematics  15-Camera 30-DSImotorInterface

USE_QWT = yes
include(../include.pri)

FORMS += \
    MeasurementWidget.ui

