QT       += core gui widgets serialbus xml network


CONFIG += c++17

DEFINES += QT_DEPRECATED_WARNINGS

TEMPLATE = app

SOURCES += \
	IdmCore.cpp \
    IdmMainWindow.cpp \
    IdmStatusWidget.cpp \
    main.cpp

HEADERS += \
    IdmCore.h \
    IdmMainWindow.h \
    IdmStatusWidget.h

FORMS += \
    IdmMainWindow.ui \
    IdmStatusWidget.ui




#CONFIG += idmcore_old_version
idmcore_old_version{
    message("IDM CORE OLD");
	DEFINES += _IDM_COR_OLD_
	SOURCES -= IdmCore.cpp
	HEADERS -= IdmCore.h
	SOURCES += IdmCoreOld.cpp
	HEADERS += IdmCoreOld.h
}




INCLUDEPATH+= /opt/cvb/include /opt/cvb/include/qt

LIBS+= -L/opt/cvb/lib
LIBS+=  -lArithmetic \
        -lCVBase \
        -lCVCBlob \
        -lCVCDriver \
        -lCVCEdge \
        -lCVCFile \
        -lCVCImg \
        -lCVCore \
        -lCVCore3D \
        -lCVCUtilities \
        -lCVFactory \
        -lCVGenApi \
        -lCVGevServer \
        -lCVMatch3D \
        -lCVMetric \
        -lCVRegistry \
        -lCVUAL \
        -letBayerToRGB \
        -ldl

LIB_DEPENDENCIES += 061-GeomMaths 02-AuxFunctions 03-DSIplusUtil 04-Xml 15-DSIsensorConcurrentInterface 15-Camera 30-DSImotorInterface 22-TcpComm
LIB_DEPENDENCIES += MachineKinematics Machine ModbusComm NissanMotorControl SpinAtScan AtSensorBase DpiPatternParser
LIB_DEPENDENCIES += lapack  gmp mpfr

LIBS += -L$$(SMMACHINE_LIBS_PATH)/measurements/
USE_QWT = yes

include(../include.pri)
