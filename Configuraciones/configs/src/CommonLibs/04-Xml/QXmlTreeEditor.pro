#-------------------------------------------------
#
# Project created by QtCreator 2014-07-09T22:57:53
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = QXmlTreeEditor
TEMPLATE = lib


SOURCES += QXmlTreeEditor.cpp \
    treemodelxml.cpp \
    treeitemxml.cpp

HEADERS  += QXmlTreeEditor.h \
    treemodelxml.h \
    treeitemxml.h

FORMS    += QXmlTreeEditor.ui

LIBS += -rdynamic


CMAKE_CXX_FLAGS+=-fPIC

message(QMAKESPEC = $$QMAKESPEC)
message($$CONFIG)

LIB_DEPENDENCIES += DSIplusUtil
include(../include.pri)

