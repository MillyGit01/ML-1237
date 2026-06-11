/*
 * logmanager.cpp
 *
 *  Created on: 30/09/2009
 *      Author: jorge
 */

#include <iostream>
#include <fstream>
#include <string>
#include <dirent.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>
#include <QDateTime>

using namespace std;

#include "logmanager.h"
#include "procesaconfiguracion.h"
#include "04-Xml/procesaconfiguracionxml.h"

//Añadido el patrón de configuración Singleton.
LogManager *LogManager::log_singleton = nullptr;
/**
 * Factory para la creación y acceso a una instancia estática de la clase, de esta forma no es necesario pasar el puntero de la
 * clase a cada uno de los posibles orígenes de entradas en el log dentro de la aplicación, simplemente con llamar a este Factory
 * se obtiene un puntero a la clase válido para escribir directamente. Si es la primera llamada se llama al constructor de la clase
 * y se crea, si no es la primera se devuelve el puntero a la variable estática.
 * \return un puntero a la variable estática singleton para escribir en los log.
 */
LogManager *LogManager::factoryLogManager()
{
	if(log_singleton == nullptr)
	{
		log_singleton = new LogManager();
	}
	return log_singleton;
}

/**
 * Constructor de la clase, inicializa todas las variables internas y lee la configuración desde un archivo. Los parámetros
 * de configuración del log están en la sección [LOG]. En el archivo logmanager.h están definidos los nombres de los parámetros
 * adminidos por esta clase.
 */
LogManager::LogManager(){
    this->destinos_activados = LOG_CONSOLA;
	this->callback_log = nullptr;
    this->smtp = nullptr;
    memset(this->nombre_diario_antiguo, 256, 0);
    this->archivo_log = nullptr;
    if(CProcesaConfiguracion::factoryProcesaConfiguracion()->IsInicializado())
        this->InitFromConfig();
    else if(CProcesaConfiguracionXml::factoryProcesaConfiguracion()->isInitialized())
        this->InitFromXml();
}

void LogManager::InitFromConfig()
{
    CProcesaConfiguracion *configuracion = CProcesaConfiguracion::factoryProcesaConfiguracion();
	this->directorio_log = configuracion->GetParametroStr(SECCION_LOG, PARAM_DIR_LOG);
	char *nombre_archivo_log = configuracion->GetParametroStr(SECCION_LOG, PARAM_ARCHIVO_LOG);
	if(nombre_archivo_log != nullptr)
	{
		string nombre_log = string(this->directorio_log) + string(nombre_archivo_log);
		this->archivo_log = new fstream(nombre_log.c_str(), fstream::out | fstream::ate | fstream::app);
		if(!this->archivo_log->is_open())
		{
			//cout << "ERROR: Error al abrir el archivo de log: " << nombre_archivo_log << endl;
		}
		else
			this->destinos_activados = this->destinos_activados | LOG_ARCHIVO;
	}
	this->nombre_archivo_diario = (configuracion->GetParametroInt(SECCION_LOG, PARAM_LOG_ARCHIVO_DIARIO, 0) != 0)?true:false;
	if(configuracion->GetParametroInt(SECCION_LOG, PARAM_LOG_CONSOLA, 0))
		this->destinos_activados = this->destinos_activados | LOG_CONSOLA;

	int nivel_log_def = configuracion->GetParametroInt(SECCION_LOG, PARAM_NIVEL_LOG, 2);
	this->nivel_log_consola = this->ConfigurarNivelLog(configuracion->GetParametroInt(SECCION_LOG, PARAM_NIVEL_LOG_CONSOLA, nivel_log_def));
	this->nivel_log_archivo = this->ConfigurarNivelLog(configuracion->GetParametroInt(SECCION_LOG, PARAM_NIVEL_LOG_ARCHIVO, nivel_log_def));
	this->nivel_log_socket = this->ConfigurarNivelLog(configuracion->GetParametroInt(SECCION_LOG, PARAM_NIVEL_LOG_SOCKET, nivel_log_def));
	this->nivel_log_callback = this->ConfigurarNivelLog(configuracion->GetParametroInt(SECCION_LOG, PARAM_NIVEL_LOG_CALLBACK, nivel_log_def));
	this->maxima_antiguedad = configuracion->GetParametroInt(SECCION_LOG, PARAM_ANTIGUEDAD_LOG, 10)*24*60*60;
	this->lineas_lazy = configuracion->GetParametroInt(SECCION_LOG, PARAM_LINEAS_LAZY, 1);
	cuenta_lineas_lazy = 0;

    QString time_resolution_str=configuracion->GetParametroStr(SECCION_LOG,PARAM_TIME_RESOLUTION);
    if (time_resolution_str=="ms")
        this->time_resolution_use_ms=true;
    else
        this->time_resolution_use_ms=false;
	configuracion->SendToLog(true);
}

void LogManager::InitFromXml()
{
    CProcesaConfiguracionXml *configuracion = CProcesaConfiguracionXml::factoryProcesaConfiguracion();
    QString strTmp;
    int intTmp;
    configuracion->GetParameter("Log_Path#Log#Configuration", &strTmp);
    directorio_log_str = strTmp.trimmed().toStdString();
    this->directorio_log = (char*)directorio_log_str.c_str();
    configuracion->GetAttribute("File#Log#Configuration", "general_name", &strTmp);
    if(strTmp.trimmed().length())
    {
        char *nombre_archivo_log = (char*) strTmp.toStdString().c_str();
        string nombre_log = string(this->directorio_log) + string(nombre_archivo_log);
        this->archivo_log = new fstream(nombre_log.c_str(), fstream::out | fstream::ate | fstream::app);
        if(!this->archivo_log->is_open())
        {
            //cout << "ERROR: Error al abrir el archivo de log: " << nombre_archivo_log << endl;
        }
        else
            this->destinos_activados = this->destinos_activados | LOG_ARCHIVO;
    }
    configuracion->GetAttribute("Daily#File#Log#Configuration", "active", &intTmp, 0);
    this->nombre_archivo_diario = (intTmp != 0)?true:false;
    configuracion->GetAttribute("Console#Log#Configuration", "active", &intTmp, 0);
    if(intTmp)
        this->destinos_activados = this->destinos_activados | LOG_CONSOLA;
    configuracion->GetAttribute("Socket#Log#Configuration", "active", &intTmp, 0);
    if(intTmp)
        this->destinos_activados = this->destinos_activados | LOG_SOCKET;

    int nivel_log_def;
    configuracion->GetAttribute("Log#Configuration", "level", &nivel_log_def, 2);
    configuracion->GetAttribute("Console#Log#Configuration", "level", &intTmp, nivel_log_def);
    this->nivel_log_consola = this->ConfigurarNivelLog(intTmp);
    configuracion->GetAttribute("File#Log#Configuration", "level", &intTmp, nivel_log_def);
    this->nivel_log_archivo = this->ConfigurarNivelLog(intTmp);
    configuracion->GetAttribute("Socket#Log#Configuration", "level", &intTmp, nivel_log_def);
    this->nivel_log_socket = this->ConfigurarNivelLog(intTmp);
    configuracion->GetAttribute("Callback#Log#Configuration", "level", &intTmp, nivel_log_def);
    this->nivel_log_callback = this->ConfigurarNivelLog(intTmp);
    configuracion->GetAttribute("Daily#File#Log#Configuration", "older", &intTmp, 10);
    this->maxima_antiguedad = intTmp*24*60*60;
    configuracion->GetAttribute("Log#Configuration", "lazy_size", &this->lineas_lazy, 1);
    cuenta_lineas_lazy = 0;
    if(this->destinos_activados & LOG_SOCKET)
    {
        QMap<QString, QString> attrs;
        QString kk;
        configuracion->GetParameter("Socket#Log#Configuration", &kk, &attrs);
        this->smtp = new Smtp(attrs.value("user"), attrs.value("pass"), attrs.value("host"), attrs.value("port").toInt(), 5000, true);
        this->emailDestination = attrs.value("destination");
        this->emailOrigin = attrs.value("user");
        this->emailTitle = attrs.value("title");
    }

    QString time_resolution_str;
    configuracion->GetParameter("Time_Resolution#Log#Configuration",&time_resolution_str);
    if (time_resolution_str=="ms")
        this->time_resolution_use_ms=true;
    else
        this->time_resolution_use_ms=false;

    configuracion->SendToLog(true);
}

LogManager::~LogManager() {
	cuenta_lineas_lazy = lineas_lazy-1;
	this->EscribirTexto("Closing log", LogManager::log_log5, true);
	if(this->destinos_activados & LOG_ARCHIVO)
		archivo_log->close();
}

/**
 * Establece la función de callback para escribir log.
 */
void LogManager::SetLogCallback(LogManagerCB *callback_log)
{
	this->callback_log = callback_log;
	if(this->callback_log != nullptr)
		this->destinos_activados |= LOG_CALLBACK;
}

/**
 * Este método escribe en el log del sistema el texto pasado como parámetro dependiendo de los destinos activados.
 * \param cadena texto para añadir al log.
 * \param nivel indica el nivel de log asignado al mensaje, en función de este nivel de log y de cada una de las salidas se decide si
 * se muestra el mensaje o no.
 * \param with_timestamp si es verdadero se pinta la fecha y hora delante del mensaje, sino se pinta el mensaje directamente.
 */
void LogManager::EscribirTexto(string cadena, char nivel, bool with_timestamp)
{
	string cadena_salida("");
    QDateTime t = QDateTime::currentDateTime();
	if(with_timestamp)
        cadena_salida = this->timestamp(t);
	if(nivel & LogManager::log_error)
		cadena_salida = cadena_salida + ERROR_MSG;
	else if(nivel & LogManager::log_warning)
		cadena_salida = cadena_salida + WARNING_MSG;
	else
		cadena_salida = cadena_salida + LOG_MSG;
	cadena_salida = cadena_salida + cadena;
    mMutex.lock();
	if(((this->destinos_activados & LOG_ARCHIVO) || this->nombre_archivo_diario) && (this->nivel_log_archivo & nivel))
	{
		cuenta_lineas_lazy++;
		texto_lazy += cadena_salida + "\n";
		if(cuenta_lineas_lazy >= lineas_lazy || (nivel & LogManager::log_error) || (nivel & LogManager::log_warning))
		{
			if(archivo_log != nullptr)
				*archivo_log << texto_lazy << flush;
			if(this->nombre_archivo_diario)
			{
				fstream *archivo_diario = new fstream(this->getnombrearchivodiario().c_str(), fstream::out | fstream::ate | fstream::app);
				if(archivo_diario != nullptr)
				{
					*archivo_diario << texto_lazy << flush;
					archivo_diario->close();
					delete archivo_diario;
				}
			}
			cuenta_lineas_lazy = 0;
			texto_lazy = "";
		}
	}
	if((this->destinos_activados & LOG_CONSOLA) && (this->nivel_log_consola & nivel)) {
		// Se colorea la salida a consola en función del nivel del log
		// https://www.lihaoyi.com/post/BuildyourownCommandLinewithANSIescapecodes.html#decorations
		if (nivel & LogManager::log_error) {
			std::cout << "\u001b[31m" + cadena_salida + "\u001b[0m" << std::endl << std::flush;
		} else if (nivel & LogManager::log_warning) {
			std::cout << "\u001B[33m" + cadena_salida + "\u001b[0m" << std::endl << std::flush;
		} else {
			cout << cadena_salida << endl << flush;
		}
	}
    if((this->destinos_activados & LOG_SOCKET) && (this->nivel_log_socket & nivel)) //El socket se utiliza para enviar por correo.
        smtp->sendMail(this->emailOrigin, this->emailDestination, this->emailTitle, QString::fromStdString(cadena_salida));
	if(this->callback_log != nullptr && (this->destinos_activados & LOG_CALLBACK) && (this->nivel_log_callback & nivel))
		this->callback_log->LogManagerCallback(cadena, nivel, t);
    mMutex.unlock();
}

/**
 * Genera el nombre del archivo de log utilizando el día, así se separan los log por días.
 * \return el nombre del archivo de log correspondiente al día actual.
 */
string LogManager::getnombrearchivodiario()
{
	time_t ltime;
	struct tm *Tm;

	ltime=time(nullptr);
	Tm=localtime(&ltime);

    return getnombrearchivodiario(Tm->tm_mday,Tm->tm_mon+1,Tm->tm_year+1900);
}

string LogManager::getnombrearchivodiario(int day,int month,int year)
{
    char cadena_salida[256];
    sprintf(cadena_salida, "log_%d-%02d-%02d.log",year,month,day);
    if(strcmp(cadena_salida, this->nombre_diario_antiguo) != 0)
    {
        this->borrarantiguos();
        strcpy(this->nombre_diario_antiguo, cadena_salida);
    }
    return string(this->directorio_log)+string(cadena_salida);

}


/**
 * Genera una cadena con la fecha y hora actual, para añadir en los log.
 * \return una cadena de caracteres con la fecha y hora en formato "YYYY-MM-DD HH:MM:SS ->"
 */
string LogManager::timestamp(QDateTime& t)
{
	QString str;

    if (time_resolution_use_ms)
        str=t.toString("yyyy-MM-dd, HH:mm:ss:zzz -> ");
    else
        str=t.toString("yyyy-MM-dd, HH:mm:ss -> ");

    return str.toStdString();
}

/**
 * Permite cambiar el nivel de log de una de las salidas. Se puede llamar en cualquier momento y la aplicación es inmediata.
 * \param log nombre de la salida del log sobre la que se actúa.
 * \param nivel_log nuevo nivel de log aplicado.
 */
void LogManager::ConfigurarNivelLog(LogType log, int nivel_log)
{
	switch(log)
	{
	case LOG_ARCHIVO:
		this->nivel_log_archivo = this->ConfigurarNivelLog(nivel_log);
		break;
	case LOG_SOCKET:
		this->nivel_log_socket = this->ConfigurarNivelLog(nivel_log);
		break;
	case LOG_CALLBACK:
		this->nivel_log_callback = this->ConfigurarNivelLog(nivel_log);
		break;
	case LOG_CONSOLA:
		this->nivel_log_consola = this->ConfigurarNivelLog(nivel_log);
		break;
	}
}
/**
 * Configuración de los bits de nivel de log en función del valor leído de la configuración.
 * \param nivel_log entero con el nivel de log deseado leído de la configuración, los valore válidos son:
 * 	-0 para no mostrar ningún mensaje.
 * 	-1 para mostrar solamente los errores.
 * 	-2 para mostrar también los avisos.
 * 	-3,4,5,6 y 7 para diferentes niveles de depuración, cuanto mayor es el número más mensajes se muestran.
 * \return un caracter con los bits activados en función del nivel de log.
 */
char LogManager::ConfigurarNivelLog(int nivel_log)
{
	char nivel = 0x0;
	switch(nivel_log)
	{
	case 7:
		nivel = LogManager::log_log5;
		/* no break */
	case 6:
		nivel = nivel | LogManager::log_log4;
		/* no break */
	case 5:
		nivel = nivel | LogManager::log_log3;
		/* no break */
	case 4:
		nivel = nivel | LogManager::log_log2;
		/* no break */
	case 3:
		nivel = nivel | LogManager::log_log1;
		/* no break */
	case 2:
	default:
		nivel = nivel | LogManager::log_warning;
		/* no break */
	case 1:
		nivel = nivel | LogManager::log_error;
		/* no break */
	case 0:
		nivel = nivel | LogManager::log_nada;
		/* no break */
	}
	return nivel;
}

/**
 * Borra los archivos de log antiguos para no hacer una acumulación infinita.
 * \return el número de archivos borrados o un valor negativo en caso de error.
 */
int LogManager::borrarantiguos()
{
    DIR *pdir = nullptr; // remember, it's good practice to initialise a pointer to nullptr!
    time_t now = time(0);
    pdir = opendir (this->directorio_log); // "." will refer to the current directory
    struct dirent *pent = nullptr;
    if (pdir == nullptr) // if pdir wasn't initialised correctly
    { // print an error message and exit the program
        printf ("\nERROR! pdir could not be initialised correctly");
        return -1; // exit the function
    } // end if

    int borrados = 0;
    while ((pent = readdir (pdir))) // while there is still something in the directory to list
    {
        if (pent == nullptr) // if pent has not been initialised correctly
        { // print an error message, and exit the program
            printf ("\nERROR! pent could not be initialised correctly");
            return -2; // exit the function
        }
        // otherwise, it was initialised correctly. let's print it on the console:
        if(strncmp(pent->d_name, "log_", 4) == 0)
        {
        	char filename[1024];
        	sprintf(filename,"%s/%s", this->directorio_log, pent->d_name);
        	struct stat estado_archivo;
        	stat(filename, &estado_archivo);
            if(estado_archivo.st_ctim.tv_sec < (now - maxima_antiguedad))
        	{
        		remove(filename);
        		borrados++;
        	}
        }
    }
    // finally, let's close the directory
    closedir (pdir);
    return borrados;
}
