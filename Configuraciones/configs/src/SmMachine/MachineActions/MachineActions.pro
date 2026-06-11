TEMPLATE = subdirs
INCLUDEPATH += . ..
CONFIG += ordered
SUBDIRS +=  \
            Motors/ActionMotorConfigure \
	    Motors/ActionMotorTarget \
		Motors/ActionMotorGo \
		Motors/ActionMotorWait \
		Motors/ActionMotorWaitPosition \
	    Sensors/ActionSensorConfigure \
	    Sensors/ActionSensorStartAcq \
	    Sensors/ActionSensorStopAcq \
	    Sensors/ActionSensorWaitFinish \
	    ActionWait \

HEADERS += \
            Sensors/ActionSensorsCommon.h \
            Motors/ActionMotorsCommon.h

UI_DIR = uics
MOC_DIR = mocs
OBJECTS_DIR = objs
