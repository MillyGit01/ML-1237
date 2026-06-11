TEMPLATE = subdirs

INCLUDEPATH += . ..
CONFIG += ordered
SUBDIRS +=  \
            02-AuxFunctions\
            03-DSIplusUtil\
            04-Xml \
            05-QtUtils \
            15-Camera \
            15-DSIsensorConcurrentInterface \
            17-AtSensor \
            22-TcpComm \
            30-DSImotorInterface \
            061-GeomMaths \
            08-WebServer \
            09-RemoteInterface \



#Se separa los archivos del código
UI_DIR = uics
MOC_DIR = mocs
OBJECTS_DIR = objs


