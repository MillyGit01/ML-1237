QT       += core gui network multimedia multimediawidgets
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = 04-Xml
TEMPLATE = lib

INCLUDEPATH+=../


HEADERS +=     DomNode.h \
    QXmlTreeEditor.h \
    treemodelxml.h \
    QMyTreeView.h \
    procesaconfiguracionxml.h \
    QAttrEditWidget.h


SOURCES +=     DomNode.cpp \
    QXmlTreeEditor.cpp \
    treemodelxml.cpp \
    QMyTreeView.cpp \
    procesaconfiguracionxml.cpp \
    QAttrEditWidget.cpp

FORMS    += QXmlTreeEditor.ui \
    QAttrEditWidget.ui

LIBS += -rdynamic

LIB_DEPENDENCIES += 03-DSIplusUtil

include(../include.pri)

CMAKE_CXX_FLAGS+=-fPIC

SUBDIRS += \
    QXmlTreeEditor.pro
