# Variables de entorno necesarias:
#     - COMMONLIBS_SRC_PATH
#     - COMMONLIBS_LIBS_PATH
#     - COMMONLIBS_TMP_PATH
#     - QWT_INSTALL_PATH
#     - SMMAHINE_SRC_PATH
#     - SMMACHINE_LIBS_PATH


message($$TARGET ($$TEMPLATE) : Starting Qmake...)

PROJECT_FOLDER_LIB_DEFAULT = $$(SMMACHINE_LIBS_PATH)

isEmpty(PROJECT_FOLDER_LIB) {
#A menos que se defina otro path en el .pro las librerías se instalan en la siguiente definición
PROJECT_FOLDER_LIB =  $$PROJECT_FOLDER_LIB_DEFAULT
}else{
#Si se ha definido otro path de intalación se incluye en las librerias el de defecto para que encuentre el resto de librerías del proyecto
    if(CONFIG(debug,debug|release)){
        LIBS += -L$${PROJECT_FOLDER_LIB_DEFAULT}/debug
	}else {
        LIBS += -L$${PROJECT_FOLDER_LIB_DEFAULT}
	}
}

SMMACHINE_INCLUDE = $$clean_path($$(SMMACHINE_SRC_PATH))
COMMONLIBS_INCLUDE = $$clean_path($$(COMMONLIBS_SRC_PATH))

INCLUDEPATH +=  $$dirname(SMMACHINE_INCLUDE) $${SMMACHINE_INCLUDE} $$dirname(COMMONLIBS_INCLUDE) $${COMMONLIBS_INCLUDE}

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

QMAKE_CLEAN += -r  $$OUT_PWD

# Flags Debug
QMAKE_CXXFLAGS_DEBUG +=  -Werror=return-type

# Flags Compilación
QMAKE_LFLAGS += -Wl,-rpath=. -fopenmp
QMAKE_CXXFLAGS+= -fopenmp -fPIC
QMAKE_CFLAGS += -fPIC
QMAKE_CLEAN += -r  $$OUT_PWD

#Librerías genéricas
LIBS += $$system(pkg-config opencv --libs)
LIBS += -rdynamic

LIBS += -L$$(COMMONLIBS_LIBS_PATH)/
for (LIB_DEPENDENCY,LIB_DEPENDENCIES) {
    LIBS += -l$$LIB_DEPENDENCY
}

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

