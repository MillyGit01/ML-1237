QT += core xml

TEMPLATE = lib

DEFINES += ACTIONSENSORSTARTACQ_LIBRARY

TARGET = ActionSensorStartAcq

CONFIG += plugin
CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    ActionSensorStartAcq.cpp

HEADERS += \
    ActionSensorStartAcq.h \
    ActionSensorStart_global.h

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/actions
include(../include.pri)
