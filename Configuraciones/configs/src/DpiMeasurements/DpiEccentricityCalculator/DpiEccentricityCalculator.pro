QT += core widgets xml

TEMPLATE = lib


TARGET = DpiEccentricityCalculator

DEFINES += DPIECCENTRICITYCALCULATOR_LIBRARY

CONFIG += plugin
CONFIG += c++14

SOURCES += \
    DpiEccentricityCalculator.cpp \

HEADERS += \
    DpiEccentricityCalculator.h \
    DpiEccentricityCalculator_global.h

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

LIBS +=  -llapack  -lgmp -lmpfr
LIB_DEPENDENCIES += 02-AuxFunctions 061-GeomMaths 03-DSIplusUtil 04-Xml 15-DSIsensorConcurrentInterface 15-Camera Machine  DpiCommon SpinAtScan AtSensorBase
PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/measurements
include(../include.pri)
