TEMPLATE = subdirs

INCLUDEPATH += . ..
CONFIG += ordered                                            #Proyectos compilados según el orden de SUBDIRS para respetar dependencias
SUBDIRS +=  \
            #CommonLibs \
            #SmMachine \
            ActionDiscTurn \
            ModbusComm \
            NissanMotorControl \
            PluginModbusMotorNissan \
            DpiMeasurements \
            NissanCore \
			RemoteInterfaceNissan \
			IkNissan

#Se separa los archivos del código
UI_DIR = uics
MOC_DIR = mocs
OBJECTS_DIR = objs


 
