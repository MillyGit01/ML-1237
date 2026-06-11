QT += core widgets

TEMPLATE = lib

TARGET = DpiHoleMeter

DEFINES += DPIHOLEMETER_LIBRARY

CONFIG += plugin
CONFIG += c++14

SOURCES += \
    DpiHoleData.cpp \
    DpiHoleMeter.cpp

HEADERS += \
    DpiHoleData.h \
    DpiHoleMeter.h \
    DpiHoleMeter_global.h

QMAKE_CXXFLAGS_RELEASE += -O3 -march=native

INCLUDEPATH+= /opt/cvb/include /opt/cvb/include/qt
LIBS += -L/opt/cvb/lib

LIBS+=   \
        -lCVCDriver \
        -lCVCore \
        -lCVCore3D \
        -lCVCUtilities \
        -lCVGenApi \
        -lCVFactory \
        -lCVCImg \
        -lArithmetic \
        -lCVBase \
        -lCVCBlob \
        -lCVCEdge \
        -lCVCFile \
        -lCVGevServer \
        -lCVMatch3D \
        -lCVMetric \
        -lCVRegistry \
        -lCVUAL \
        -letBayerToRGB \
        -ldl

LIBS += -llapack -lgmp -lmpfr

LIB_DEPENDENCIES += 02-AuxFunctions 061-GeomMaths 03-DSIplusUtil 04-Xml 15-DSIsensorConcurrentInterface 15-Camera Machine DpiCommon SpinAtScan AtSensorBase

INCLUDEPATH += $$(PROJECT_SRC_PATH)

PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/entities
include($$(SMMACHINE_SRC_PATH)/smlibs.pri)
