QT += gui widgets serialbus core

TEMPLATE = lib
DEFINES += PLUGIN_MODBUS_MOTOR_NISSAN_LIBRARY

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    NissanModbusMotor.cpp \
	PluginModbusMotorNissan.cpp

HEADERS += \
    NissanModbusMotor.h \
	PluginModbusMotorNissan.h \
	PluginModbusMotorNissan_global.h

LIB_DEPENDENCIES += 03-DSIplusUtil 04-Xml 30-DSImotorInterface ModbusComm

#Se copia la librearía con las commonlibs
PROJECT_FOLDER_LIB = $$(COMMONLIBS_LIBS_PATH)
include(../include.pri)
