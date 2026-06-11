QT += core xml

TEMPLATE = lib

DEFINES += ACTIONWAIT_LIBRARY

TARGET = ActionWait

CONFIG += plugin
CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    ActionWait.cpp

HEADERS += \
    ActionWait_global.h \
	ActionWait.h

LIB_DEPENDENCIES += 03-DSIplusUtil
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/actions
include(../include.pri)
