QT	   += core gui xml widgets qml

TARGET = MachineKinematics
TEMPLATE = app
VERSION = 1.2.0

CONFIG += c++14

LIBS += -larmadillo

SOURCES += \
    MachineIKinematics.cpp \
	MachineKinematics.cpp \
	Node.cpp \
	Transform.cpp \
	main.cpp \

HEADERS += \
    MachineIKinematics.h \
	MachineKinematics.h \
	MachineKinematicsDefinitions.h \
	Node.h \
	Transform.h \


LIB_DEPENDENCIES +=   02-AuxFunctions 03-DSIplusUtil 30-DSImotorInterface 15-DSIsensorConcurrentInterface 04-Xml
include(../include.pri)
