QT       += core network #multimedia multimediawidgets

TARGET = 15-Camera
TEMPLATE = lib


HEADERS += \
    CameraBase.h \
    Image.h \
    CameraCalib.h \
    Functions3D.h \
    ReadWriteMatRaw.h \
    ReadWriteMatXml.h
SOURCES += \
    CameraBase.cpp \
    Image.cpp \
    CameraCalib.cpp \
    Functions3D.cpp \
    ReadWriteMatRaw.cpp \
    ReadWriteMatXml.cpp

message(QMAKESPEC = $$QMAKESPEC)


LIB_DEPENDENCIES += 03-DSIplusUtil 04-Xml
#LIB_DEPENDENCIES += Xml
include(../include.pri)

LIBS += -lopencv_features2d$$OPENCV_VERSION -lopencv_imgproc$$OPENCV_VERSION -lopencv_calib3d$$OPENCV_VERSION -lopencv_core$$OPENCV_VERSION -lopencv_highgui$$OPENCV_VERSION -lopencv_imgcodecs$$OPENCV_VERSION
