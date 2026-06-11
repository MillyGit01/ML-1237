QT       += core gui xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

TEMPLATE = lib

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    DpiPatternParser.cpp


HEADERS += \
    DpiPatternParser.h


INCLUDEPATH+= /opt/cvb/include /opt/cvb/include/qt

LIBS +=  -llapack  -lgmp -lmpfr


LIB_DEPENDENCIES += 02-AuxFunctions 04-Xml 061-GeomMaths 03-DSIplusUtil  15-Camera Machine DpiCommon DpiCornerSurface DpiHorizontalSurface

PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/measurements
include(../include.pri)
