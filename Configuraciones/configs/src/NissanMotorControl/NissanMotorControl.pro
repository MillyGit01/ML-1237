QT += gui widgets serialbus core

TEMPLATE = lib
DEFINES += NISSAN_DISK_MOTORS_LIBRARY

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    NissanMotor.cpp \
    NissanMotorControl.cpp

HEADERS += \
    NissanMotor.h \
    NissanMotorControl.h \
    NissanMotorControl_global.h

LIB_DEPENDENCIES += 03-DSIplusUtil 04-Xml 30-DSImotorInterface ModbusComm

#Se copia la librearía con las commonlibs
PROJECT_FOLDER_LIB = $$(COMMONLIBS_LIBS_PATH)
include(../include.pri)
