QT       += core network multimedia

TARGET = 061-GeomMaths

TEMPLATE = lib

CXXFLAGS += -Wno-unused-variable

HEADERS += \
    Circle.h \
    CircleFit2.h \
    Common.h \
    CircleFittingAlgorithm.h \
    CoordinatesTransform.h \
    CustomFilters.h \
    Data.h \
    EllipseFit.h \
    MinMaxCircleFitting.h \
    Mystuff.h \
    QCircle3D.h \
    QEllipse3D.h \
    QLine3D.h \
	QPlane3D.h \
    Utilities.h \
    algorithms.h

SOURCES += \
    Circle.cpp \
    CircleFit2.cpp \
    CircleFitByChernovHoussam.cpp \
    CircleFitByChernovLesort.cpp \
    CircleFitByHyper.cpp \
    CircleFitByKasa.cpp \
    CircleFitByLevenbergMarquardtFull.cpp \
    CircleFitByLevenbergMarquardtReduced.cpp \
    CircleFitByPratt.cpp \
    CircleFitByTaubin.cpp \
    CircleFittingAlgorithm.cpp \
    CoordinatesTransform.cpp \
    CustomFilters.cpp \
    Data.cpp \
    EllipseFit.cpp \
    MinMaxCircleFitting.cpp \
    Mystuff.cpp \
    QCircle3D.cpp \
    QEllipse3D.cpp \
    QLine3D.cpp \
    QPlane3D.cpp \
    Utilities.cpp


LIB_DEPENDENCIES += 02-AuxFunctions 03-DSIplusUtil  lapack gmp mpfr
#LIBS += -lCGAL
include(../include.pri)
