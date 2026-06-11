/*
 * logmanager.h
 *
 *  Created on: 30/09/2009
 *      Author: jorge
 */

#ifndef LOGMANAGER_H_
#define LOGMANAGER_H_
#include <QMutex>
#include <string>
#include <time.h>
#include "smtp.h"

#define SECCION_LOG "LOG"
#define PARAM_TIME_RESOLUTION   "Time_Resolution"
#define PARAM_DIR_LOG	"log path"
#define PARAM_ARCHIVO_LOG "log filename"
#define PARAM_LOG_ARCHIVO_DIARIO	"daily filename"	//!<Indica, si es 1, si el nombre del archivo de salida es log_fecha.log
#define PARAM_LOG_CONSOLA "console log"
#define PARAM_LOG_WEBVER "webver log"
#define PARAM_NIVEL_LOG "log level"
#define PARAM_NIVEL_LOG_CONSOLA "console log level"
#define PARAM_NIVEL_LOG_ARCHIVO "file log level"
#define PARAM_NIVEL_LOG_SOCKET "socket log level"
#define PARAM_NIVEL_LOG_CALLBACK "callback log level"
#define PARAM_LINEAS_LAZY	"lazy size"		//Número de líneas para el buffer de escritura retardado.
#define PARAM_ANTIGUEDAD_LOG	"older log"

/**
 * Tipo de dato para identificar las diferentes salidas del log.
 */
typedef enum{LOG_ARCHIVO=0x01, LOG_SOCKET=0x02, LOG_CALLBACK=0x04, LOG_CONSOLA=0x08} LogType;

#define ERROR_MSG	"ERROR: "
#define WARNING_MSG	"WARNING: "
#define LOG_MSG		"LOG: "

//#define _USE_WEBVER_

#ifdef _USE_WEBVER_
	#include "Webver.h"
#endif

using namespace std;

class CProcesaConfiguracion;
class Webver;

/**
 * /ingroup dsiplusutil
 * Esta clase es una interface con un método virtual puro, este método es llamado por el LogManager si se pasó una instancia como par�metro
 * y sirve para lanzar una callback cada vez que se llama al método escribir texto, el método recibe el mismo texto que se escribió en
 * el log y su llamada puede ser configurada según el nivel de log. Es útil para reenviar el mensaje del log por sockets, independientemente
 * de la implementación actual cuando hay que enviarlo con un formato específico, también puede ser utilizado para mostrar el mensaje
 * en una pantalla LCD, por ejemplo.
 */
class LogManagerCB{
public:
    virtual ~LogManagerCB(){}
	/**
	 * Función virtual pura para que pueda ser llamado desde el controlador de log, debe implementarse
	 * donde se desee que sea llamada.
	 * \param cadena  cadena de texto con el mensaje, tal como se mostraría en archivo, consola, ...
	 * \param level  nivel con el que se presenta esta cadena, por si se deseara realizar un filtrado más exahustivo en la llamada
	 * \return verdadero si todo funcionó correctamente o falso en caso contrario.
	 */
    virtual bool LogManagerCallback(string cadena, char level, QDateTime datetime = QDateTime()) = 0;
};

/**
 * \ingroup dsiplusutil
 * Esta clase es la encargada de gestionar los log del sistema, que se puede enviar a diferentes destinos:
 * -Archivo
 * -Widget GUIChan
 * -Socket
 * -remotoWeb
 * Se debería utilizar "logrotate" para gestionar el tamaño del archivo de log generado.
 */
class LogManager {
public:
	static LogManager *factoryLogManager();
	void EscribirTexto(string cadena, char nivel = LogManager::log_log1, bool with_timestamp = true);
	char ConfigurarNivelLog(int nivel_log);
	void ConfigurarNivelLog(LogType log, int nivel_log);

	void SetLogCallback(LogManagerCB *callback_log);
#ifdef _USE_WEBVER_
	void SetLogWebver(Webver *servidor_webver);
#endif
protected:
	LogManager();
	~LogManager();
public:
	static const char log_nada = 0x00;
	static const char log_error = 0x01;
	static const char log_warning = 0x02;
	static const char log_log1 = 0x04;
	static const char log_log2 = 0x08;
	static const char log_log3 = 0x10;
	static const char log_log4 = 0x20;
	static const char log_log5 = 0x40;

    string getnombrearchivodiario(int day, int month, int year);
private:
    string timestamp(QDateTime &t);
	string getnombrearchivodiario();
	int borrarantiguos();
    void InitFromConfig();
    void InitFromXml();
	static LogManager* log_singleton;
	short destinos_activados;
	char nivel_log_archivo;
	char nivel_log_consola;
	char nivel_log_socket;
	char nivel_log_callback;

	bool nombre_archivo_diario;	//!< Si es verdadero se escribe el log en el un archivo específico del día.
	fstream *archivo_log;		//!< Archivo de log genérico para escribir.
	char *directorio_log;		//!< Directorio en el que se almacenan los archivos diarios y el general.
    string directorio_log_str;
	LogManagerCB *callback_log; //!< Puntero a una instancia de LogManagerCB para la ejecución de la callback.
	time_t maxima_antiguedad;	//!< Máxima antiguedad de los archivos de log diarios.
	char nombre_diario_antiguo[256];	//!< Mantiene el nombre anterior del archivo diario, con esto solo se llama a borrar logs antiguos cuando cambia el nombre.
	int lineas_lazy;			//!< Número de líneas por configuración antes de escribir en el archivo de log.
	int cuenta_lineas_lazy;		//!< Número de líneas escritas en el buffer para escritura retardada.
	string texto_lazy;			//!< Buffer de escritura retardada
    bool time_resolution_use_ms;    //!< Usar resolucion de tiempos en ms
    Smtp *smtp;
    QString emailDestination, emailOrigin, emailTitle;

    QMutex mMutex;
};

#endif /* LOGMANAGER_H_ */
