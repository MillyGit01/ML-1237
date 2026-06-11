QT += core xml

TEMPLATE = lib

DEFINES += ACTIONMOTORTARGET_LIBRARY

TARGET = ActionMotorTarget
VERSION = 1.0.0

CONFIG += plugin
CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    ActionMotorTarget.cpp

HEADERS += \
    ActionMotorTarget_global.h \
	ActionMotorTarget.h

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml 15-DSIsensorConcurrentInterface MachineKinematics 30-DSImotorInterface
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/actions
include(../include.pri)
