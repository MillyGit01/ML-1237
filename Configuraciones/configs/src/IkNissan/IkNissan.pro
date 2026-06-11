QT += core xml

TEMPLATE = lib
DEFINES += IKNISSAN_LIBRARY

CONFIG += c++17 plugin

DEFINES += QT_DEPRECATED_WARNINGS


SOURCES += \
    IkNissan.cpp

HEADERS += \
    IkNissan_global.h \
	IkNissan.h

LIBS += -larmadillo

PROJECT_FOLDER_LIB = $$(SMMACHINE_LIBS_PATH)/kinematics
include(../include.pri)
