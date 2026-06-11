QT += core xml

TEMPLATE = lib

DEFINES += ACTIONMOTORWAIT_LIBRARY

TARGET = ActionMotorWait

CONFIG += plugin
CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    ActionMotorWait.cpp

HEADERS += \
    ActionMotorWait_global.h \
	ActionMotorWait.h

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/actions
include(../include.pri)
