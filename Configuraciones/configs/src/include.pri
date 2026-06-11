# Variables de entorno necesarias:
#	- COMMONLIBS_SRC_PATH
#   - COMMONLIBS_LIBS_PATH
#   - COMMONLIBS_TMP_PATH
#   - QWT_INSTALL_PATH
#   - SMMAHINE_SRC_PATH
#	- SMMACHINE_LIBS_PATH

message($$TARGET ($$TEMPLATE) : Starting Qmake...)
PROJECT_FOLDER_LIB_DEFAULT = /usr/local/lib/dsi/nissan

isEmpty(PROJECT_FOLDER_LIB) {
#A menos que se defina otro path en el .pro las librerías se instalan en la siguiente definición
PROJECT_FOLDER_LIB =  $$PROJECT_FOLDER_LIB_DEFAULT
}else{
#Si se ha definido otro path de intalación se incluye en las librerias el de defecto para que encuentre el resto de librerías del proyecto
LIBS += -L$${PROJECT_FOLDER_LIB_DEFAULT}
}

PROJECT_FOLDER_SRC = $$PWD

SMMACHINE_INCLUDE = $$clean_path($$(SMMACHINE_SRC_PATH))
COMMONLIBS_INCLUDE = $$clean_path($$(COMMONLIBS_SRC_PATH))

INCLUDEPATH +=  $$dirname(SMMACHINE_INCLUDE) $${SMMACHINE_INCLUDE} $${COMMONLIBS_INCLUDE}
INCLUDEPATH += . ..  ../..  $${PROJECT_FOLDER_SRC}  ../$${PROJECT_FOLDER_SRC}

CONFIG(release,debug|release){
    OBJECTS_DIR = release_desktop
	MOC_DIR = release_desktop
	DESTDIR = $$PROJECT_FOLDER_LIB
	LIBS += -L$$PROJECT_FOLDER_LIB
	message($$TARGET : $$TEMPLATE compiled. $$TEMPLATE copied to $${PROJECT_FOLDER_LIB})
}

CONFIG(debug,debug|release){
    DEFINES += IS_DEBUG_CONFIG
    OBJECTS_DIR = debug_desktop
	MOC_DIR = debug_desktop
	DESTDIR = $$PROJECT_FOLDER_LIB/debug/
	LIBS += -L$$PROJECT_FOLDER_LIB/debug
	message($$TARGET : $$TEMPLATE compiled. $$TEMPLATE copied to $${PROJECT_FOLDER_LIB})
}

# Flags de compilación
QMAKE_CXXFLAGS_DEBUG -= -Wsign-compare
QMAKE_CXXFLAGS_DEBUG += -Wno-sign-compare
QMAKE_LFLAGS += -Wl,-rpath=.
QMAKE_CXXFLAGS+= -fopenmp -fPIC
QMAKE_CFLAGS += -fPIC
QMAKE_LFLAGS +=  -fopenmp
QMAKE_CLEAN += -r  $$OUT_PWD

CONFIG += plugin

#Librerías genéricas
LIBS += $$system(pkg-config opencv --libs)
LIBS += -rdynamic
#LIBS += -lCGAL
#Librerías CommonLibs
LIBS += -L$$(COMMONLIBS_LIBS_PATH)

#Librerías SmMachine
LIBS += -L$$(SMMACHINE_LIBS_PATH)/debug

#Librerías de dependencias
for (LIB_DEPENDENCY,LIB_DEPENDENCIES) {
    LIBS += -l$$LIB_DEPENDENCY
}

#Configuración de QWT
contains(USE_QWT,yes) {
    message($$TARGET : use QWT)
	include ( $$(QWT_INSTALL_PATH)/features/qwt.prf )
	!exists($$(COMMONLIBS_LIBS_PATH)/libqwt.so) {
	                message($$TARGET : coping qwt library)
		system(cp -P $$(QWT_INSTALL_PATH)/lib/libqwt.* $$(COMMONLIBS_LIBS_PATH))
	}
	CONFIG += qwt
	LIBS += -lqwt -L$$(COMMONLIBS_LIBS_PATH)
	INCLUDEPATH += $$(QWT_INSTALL_PATH)/include
}

