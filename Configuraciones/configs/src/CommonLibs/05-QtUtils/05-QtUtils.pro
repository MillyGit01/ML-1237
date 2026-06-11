TARGET = 05-QtUtils
TEMPLATE = lib

QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

LIBS += -lopencv_calib3d -lopencv_features2d -lopencv_imgproc -lopencv_highgui -lopencv_core

FORMS += \
    QImageViewerForm.ui \
    QImageWidget.ui \
    QImageViewerSplitterForm.ui \
    QPathSelectionForm.ui \
#    MainWindow.ui \
    QRowColSelectionDialog.ui

HEADERS += \
    QImageViewerForm.h \
    QImageScrollArea.h \
    QImageWidget.h \
    auxqvectorfunctions.h \
    niceticks.h \
    QImageViewerSplitterForm.h \
    QPathSelectionForm.h \
    CvImgToQImageARGB32.h \
    QCircularVector.h \
    QDrawArrow.h \
    conversions.h \
    LogAndErrorManager.h \
    QMyList.h \
    QVector3Dd.h \
    QVector4Dd.h \
    QVector2Dd.h \
    QQuaterniond.h \
    QRowColSelectionDialog.h \
    qchecklist.h

SOURCES += \
    QImageViewerForm.cpp \
    QImageScrollArea.cpp \
    QImageWidget.cpp \
    auxqvectorfunctions.cpp \
    niceticks.cpp \
    QImageViewerSplitterForm.cpp \
    QPathSelectionForm.cpp \
    CvImgToQImageARGB32.cpp \
    QCircularVector.cpp \
    QDrawArrow.cpp \
    LogAndErrorManager.cpp \
    QMyList.cpp \
    QVector3Dd.cpp \
    QVector4Dd.cpp \
    QVector2Dd.cpp \
    QQuaterniond.cpp \
    QRowColSelectionDialog.cpp

USE_QWT=yes

include(../include.pri)
