QT += core xml gui widgets qml

TEMPLATE = app

TARGET = MeasurementPoolOffline
VERSION = 1.2.0

CONFIG += c++14

DEFINES += QT_DEPRECATED_WARNINGS

HEADERS += \
    MeasurementPoolOffline.h


SOURCES += \
    MeasurementPoolOffline.cpp \
    main.cpp

INCLUDEPATH+= /opt/cvb/include /opt/cvb/include/qt

LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml  15-Camera Machine MachineKinematics 30-DSImotorInterface 15-DSIsensorConcurrentInterface

include(../include.pri)

FORMS += \
    MeasurementPoolOffline.ui
