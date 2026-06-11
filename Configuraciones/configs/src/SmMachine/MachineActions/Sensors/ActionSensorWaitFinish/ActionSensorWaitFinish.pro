QT += core xml

TEMPLATE = lib

DEFINES += ACTIONSENSORWAITFINISH_LIBRARY

TARGET = ActionSensorWaitFinish

CONFIG += plugin
CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    ActionSensorWaitFinish.cpp

HEADERS += \
    ActionSensorWaitFinish_global.h \
	ActionSensorWaitFinish.h

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/actions
include(../include.pri)
