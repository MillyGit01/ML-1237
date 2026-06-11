TEMPLATE = lib

TARGET = 03-DSIplusUtil

QT += core network widgets

HEADERS += Buffer.h \
    CPURoutines.h \
    CoordinatesTransform.h \
    LogCompose.h \
    LogManagerModel.h \
    LogManagerWidget.h \
    MathUtil.h \
    buffercircular.h \
    bufferimagen.h \
    cycle.h \
    diskutil.h \
    ftplib.h \
    logmanager.h \
    procesaconfiguracion.h \
    AuxFn.h \
    QMyMutex.h \
    MySyncReaderThread.h \
    RemoteDebugHelper.h \
    smtp.h
    #tiempos.h
SOURCES += Buffer.cpp \
    CPURoutines.cpp \
    CoordinatesTransform.cpp \
    LogManagerModel.cpp \
    LogManagerWidget.cpp \
    MathUtil.cpp \
    buffercircular.cpp \
    bufferimagen.cpp \
    diskutil.cpp \
    ftplib.c \
    logmanager.cpp \
    procesaconfiguracion.cpp \
#    AuxFn.cpp \
    QMyMutex.cpp \
    MySyncReaderThread.cpp \
    AuxFn.cpp \
    RemoteDebugHelper.cpp \
    smtp.cpp
    #tiempos.cpp
FORMS +=  \
    LogManagerWidget.ui
RESOURCES += \
    resources.qrc

include(../include.pri)
