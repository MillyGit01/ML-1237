QT       += core network multimedia

TARGET = 02-AuxFunctions
TEMPLATE = lib

CXXFLAGS += -Wno-unused-variable -mavx
QMAKE_CXXFLAGS += -march=native

QMAKE_CXXFLAGS += -march=native -mavx2 -mavx512f

INCLUDEPATH+=../

DEFINES += realType=double
DEFINES += SCANF_FMT=\\\"%lf\\\"
DEFINES += PRINTF_FMT=\\\"%.3lf\\\"

include(../include.pri)

HEADERS += MathUtil.h \
    GRANSAC.hpp \
    GRANSAC_AbstractModel.hpp \
    HampelFilter.h \
    HampelFilterVariant.h \
    Matlab_RPC_Server.h \
    Matrix.h \
    MediatorClass.h \
    SavGolayFilter.h \
    SavGolayFilterSequence.h \
    SavGolayGramFilter.h \
    initpuertoserie.h \
    LinearRelation.h \
    LinearFit.h \
    Mode.h \
    PolyFit.h \
    algor_svd.h \
    Nrutil.h \
    GridData1D.h \
    MedianFilter1D.h \
    LittleAndBigEndian.h \
    NelderMeadMinSearch.h \
    CircleFit.h \
    PlaneFit.h \
    Histogram.h \
    SavGolayFilterSequence.h \
    FilterIIR.h \
    Filter.h \
#    FastRANSAC_FindCircle.h \
    MyRansac.h \ 
    HampelFilter.h

SOURCES += MathUtil.cpp \
    Matlab_RPC_Server.cpp \
    SavGolayGramFilter.cpp \
    initpuertoserie.cpp \
    LinearRelation.cpp \
    LinearFit.cpp \
    Mode.cpp \
    PolyFit.cpp \
    algor_svd.cpp \
    MedianFilter1D.cpp \
    NelderMeadMinSearch.cpp \
    CircleFit.cpp \
    PlaneFit.cpp \
    Histogram.cpp \
    FilterIIR.cpp \
    Filter.cpp \
#    FastRANSAC_FindCircle.cpp \
    HampelFilter.cpp \
    HampelFilterVariant.cpp

contains (TEMPLATE,app) {
QT -= gui
SOURCES +=  main.cpp
}

#LIBS += -lgsl -lblas
