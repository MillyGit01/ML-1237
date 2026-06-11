QT += core xml

TEMPLATE = lib

DEFINES += ACTIONSENSORCONFIGURE_LIBRARY

TARGET = ActionSensorConfigure

CONFIG += plugin
CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    ActionSensorConfigure.cpp

HEADERS += \
    ActionSensorConfigure_global.h \
	ActionSensorConfigure.h

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/actions
include(../include.pri)
