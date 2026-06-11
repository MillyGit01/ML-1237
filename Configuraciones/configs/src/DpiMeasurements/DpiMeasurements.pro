TEMPLATE = subdirs
INCLUDEPATH += . ..
CONFIG += ordered
                                    #Proyectos compilados según el orden de SUBDIRS para respetar dependencias
SUBDIRS +=  \
            DpiCommon \
            DpiEccentricityCalculator \
			DpiHorizontalSurface \
			DpiCornerSurface \
			DpiPatternParser \
                        #DpiHoleMeter

#Se separa los archivos del código
UI_DIR = uics
MOC_DIR = mocs
OBJECTS_DIR = objs


