#-------------------------------------------------
#
# Project created by QtCreator 2019-08-13T09:26:34
#
#-------------------------------------------------

QT       += widgets network gui core quick xml

USE_QWT = yes

TARGET = AtSensorBase

TEMPLATE= lib

DEFINES += QT_DEPRECATED_WARNINGS
QMAKE_CXXFLAGS += -fpermissive
CONFIG += c++20

SOURCES += \
        AtScanBase.cpp \
		AtSensorBase.cpp \
		AtSensorCore.cpp \
		AtSensorUI.cpp


HEADERS += \
        AtScanBase.h \
		AtSensorBase.h \
		AtSensorChunkData.h \
		AtSensorCore.h \
		AtSensorOptionsUI.h \
		tSensorParameters.h \
		AtSensorUI.h

FORMS += \
        AtSensorUI.ui

include(../AtLibs.pri)

win32{
HEADERS += \
        "$${AT_LIBS_PATH}/Lib/C/cvb/ui/_detail/*.hpp" \
        "$${AT_LIBS_PATH}/Lib/C/cvb/ui/*.hpp" \
}

unix{
HEADERS += \
        "$${AT_LIBS_PATH}/include/cvb/ui/_detail/*.hpp" \
        "$${AT_LIBS_PATH}/include/cvb/ui/*.hpp" \
}



LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil 04-Xml  15-DSIsensorConcurrentInterface 05-QtUtils 15-Camera
include(../include.pri)


win32 {
    INCLUDEPATH += D:\msys64\home\mario\opencv-3.4.6\build\install\include
    LIBS += -LD:\msys64\home\mario\opencv-3.4.6\build\install\x64\mingw\lib
}
LIBS += -lopencv_imgproc$$OPENCV_VERSION -lopencv_core$$OPENCV_VERSION -lopencv_highgui$$OPENCV_VERSION




