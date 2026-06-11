QT += core xml

TEMPLATE = lib

DEFINES += ACTIONMOTORWAITPOSITION_LIBRARY

TARGET = ActionMotorWaitPosition

CONFIG += plugin
CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    ActionMotorWaitPosition.cpp

HEADERS += \
    ActionMotorWaitPosition_global.h \
	ActionMotorWaitPosition.h

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/actions
include(../include.pri)
