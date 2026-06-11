TEMPLATE = subdirs

INCLUDEPATH += . ..
CONFIG += ordered
SUBDIRS +=  \
            MachineKinematics \
            Machine \
			MachineActions \
			MeasurementPoolOffline

#Se separa los archivos del código
UI_DIR = uics
MOC_DIR = mocs
OBJECTS_DIR = objs


