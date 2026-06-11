QT       += core gui widgets serialbus

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

TARGET = ModbusComm
TEMPLATE = lib

SOURCES += \
    ModbusCommUI.cpp \
    ModbusComm.cpp

HEADERS += \
    ModbusCommSettings.h \
    ModbusCommUI.h \
    ModbusComm.h

FORMS += \
    ModbusCommUI.ui \

LIB_DEPENDENCIES += 03-DSIplusUtil 04-Xml
PROJECT_FOLDER_LIB = $$(COMMONLIBS_LIBS_PATH)
include(../include.pri)

