QT += core gui xml

TEMPLATE = lib

TARGET = DpiCommon

DEFINES += DPICOMMON_LIBRARY

CONFIG += c++14
CONFIG += unversioned_lib

DEFINES += QT_DEPRECATED_WARNINGS


SOURCES += \
    Blobs.cpp \
	DpiCommon.cpp \
    DpiFindCorner.cpp \
	DpiHoleDetector.cpp \
    DpiHoleDetectorV2.cpp \
	DpiNebula.cpp \
	DpiPore.cpp \
	DpiPoreDetector.cpp \
    DpiPoreGrouper.cpp \
	DpiPositionCorrector.cpp \
	DpiSlotsDetector.cpp \
    DpiSlotsDetectorV2.cpp \
    DpiSlotsDetectorV2_2.cpp \
    DpiFissureDetector.cpp \
#    DpiSlotsDetectorV3.cpp

HEADERS += \
    Blobs.h \
    Defines.h \
	DpiCommon_global.h \
	DpiCommon.h \
    DpiFindCorner.h \
    DpiFissureDetector.h \
    DpiHoleDetector.h \
   # DpiNebula.h \
    DpiHoleDetectorV2.h \
	DpiNebula.h \
	DpiPore.h \
    DpiPoreDetector.h \
    DpiPoreGrouper.h \
    DpiPositionCorrector.h \
    DpiSlotsDetector.h \
    DpiSlotsDetectorV2.h \
    DpiSlotsDetectorV2_2.h \
#    DpiSlotsDetectorV3.h



#CONFIG += SLOT_DETECTOR_UI
SLOT_DETECTOR_UI{
    message(SLOT_DETECTOR_UI);
    QT += widgets gui
    SOURCES += main.cpp \
    DpiSlotsDetectorUI.cpp
    HEADERS  += DpiSlotsDetectorUI.h
    FORMS += DpiSlotsDetectorUI.ui
    TEMPLATE -= lib
    TEMPLATE += app
    LIB_DEPENDENCIES += 05-QtUtils
}

INCLUDEPATH+= /opt/cvb/include /opt/cvb/include/qt

LIBS +=  -llapack  -lgmp -lmpfr

LIB_DEPENDENCIES += 02-AuxFunctions 04-Xml 061-GeomMaths 03-DSIplusUtil  15-Camera Machine

PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/measurements
include(../include.pri)

