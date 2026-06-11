QT += core xml

TEMPLATE = lib

DEFINES += ACTIONMOTORCONFIGURE_LIBRARY

TARGET = ActionMotorConfigure
VERSION = 1.0.0

CONFIG += plugin
CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    ActionMotorConfigure.cpp

HEADERS += \
    ActionMotorConfigure_global.h \
    ActionMotorConfigure.h

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/actions
include(../include.pri)

