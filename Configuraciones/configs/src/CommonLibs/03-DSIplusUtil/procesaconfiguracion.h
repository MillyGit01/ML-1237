/***************************************************************************
                          procesaconfiguracion.h  -  description
                             -------------------
    begin                : mar jul 29 2003
    copyright            : (C) 2003 by Jorge Marina Juarez
    email                : jorgemj@isa.uniovi.es
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#ifndef PROCESACONFIGURACION_H
#define PROCESACONFIGURACION_H

#define SIN_ERROR 0
#define ERROR_ABRIR_ARCHIVO 301
#define NO_ITEMS  302

using namespace std;
//#define _DEBUG_

/**
 * \ingroup dsiplusutil
 * Esta estructura contiene cada uno de los items del archivo de configuración incluyendo la sección a la que
 * pertenece, el nombre del parámetro y el valor, contiene además un puntero para almacenar la referencia
 * al siguiente elemento del archivo de configuración.
 */
struct item_configuracion{
  char *seccion;	//!< Nombre de la sección a la que pertenece el parámetro.
  char *nombre_item;	//!< Nombre del parámetro.
  char *valor_item;	//!< Valor del parámetro.
  item_configuracion * siguiente;	//!< Puntero a la siguiente estructura para el siguiente parámetro.
};

/**
 * \defgroup dsiplusutil DSIplusUtil
 */

/**
 * \addtogroup dsiplusutil
 * Esta librería contiene diversas clases con utilidades como el manejo de archivos de configuración tipo .ini de windows,
 * manejo del sistema de log, funciones para el cronometrado de tiempo, utilidades matemáticas, funciones para la liberación
 * de espacio en disco, ...
 */

/**
 * \ingroup dsiplusutil
 * Esta clase lee y escribe archivos de configuración al estilo de los archivos .ini de windows. La información
 * de la configuración es guardada en una lista que es recorrida en busca de cada uno de los parámetros, esto es más
 * rápido que leer cada vez el archivo de configuracián. Por tanto si se modifica la configuración en tiempo de
 * ejecución, es necesario releer el archivo de configuración para actualizar la lista.
 */
class CProcesaConfiguracion {
public:
	static CProcesaConfiguracion *factoryProcesaConfiguracion();

	char * GetParametroStr(const char *seccion, const char *parametro);
	int GetParametroInt(const char *seccion, const char *parametro, int valor_predefinido);
	double GetParametroReal(const char *seccion, const char *parametro, double valor_predefinido);
	int AddParametro(const char * seccion, const char * nombre_parametro, const char * valor);
	int AddParametro(const char * seccion, const char * nombre_parametro, int valor);
	int AddParametro(const char * seccion, const char * nombre_parametro, double valor);
	int CargarArchivoConfiguracion(char * nombre_archivo_configuracion);
	int LimpiarConfiguracion();
	int GuardarArchivoConfiguracion(char * nombre_archivo_configuracion=nullptr);
	int OrdenaParametros();
	bool IsInicializado(){return inicializado;};
	void SendToLog(bool toLog){this->sendToLog = toLog;};	//!< Devuelve el puntero a la lista de items del archivo de configuracion.
	item_configuracion *GetItems(){return items;};
	item_configuracion *GetItemByName(const char * seccion, const char *nombre_parametro);
protected:
	CProcesaConfiguracion();
	~CProcesaConfiguracion();
private: // Private attributes
	int LeeLinea(char * buffer, int inicio, int tamanio_buffer, char *seccion);
	int PasaEspacios(char * buffer, int inicio, int tamanio_buffer);
	int RewindEspacios(char * buffer, int inicio);
	int fsize(char * nombre_archivo);
	item_configuracion * items, *next_item;
	int n_items;
	bool inicializado;
	char *m_ruta_archivo;
	bool sendToLog;
	static CProcesaConfiguracion* configuracion_singleton;
};

#endif
