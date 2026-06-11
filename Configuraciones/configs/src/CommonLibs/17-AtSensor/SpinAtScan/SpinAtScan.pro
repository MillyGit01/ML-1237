QT += core xml

TEMPLATE = lib

TARGET = SpinAtScan

DEFINES += SPINATSCAN_LIBRARY
CONFIG += c++20

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    SpinAtScan.cpp

HEADERS += \
    SpinAtScan.h \
    SpinAtScan_global.h


include(../AtLibs.pri)


LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml  15-DSIsensorConcurrentInterface 15-Camera AtSensorBase
include(../include.pri)
