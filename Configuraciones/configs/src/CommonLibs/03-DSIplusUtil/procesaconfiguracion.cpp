/***************************************************************************
                          procesaconfiguracion.cpp  -  description
                             -------------------
    begin                : mar jul 29 2003
    copyright            : (C) 2003 by Jorge Marina Juarez
    email                :
 ***************************************************************************/

/***************************************************************************
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include <iostream>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include "procesaconfiguracion.h"
#include "logmanager.h"

//Añadido el patrón de configuración Singleton.
CProcesaConfiguracion *CProcesaConfiguracion::configuracion_singleton = nullptr;

/**
 * Función estática de tipo factory para acceder a una instancia estática de la clase de procesamiento de
 * configuración, de este modo no es necesario pasar el puntero de la clase a cada uno de los sitios de la
 * aplicación donde sea necesario leer algún parámetro de configuración. Si es la primera llamada se invoca
 * al constructor de la clase para inicializar la instancia, será necesario entonces ordenar la lectura del
 * archivo.
 * \return puntero a la instancia estática de la clase de procesamiento de configuración.
 */
CProcesaConfiguracion *CProcesaConfiguracion::factoryProcesaConfiguracion()
{
	if(configuracion_singleton == nullptr)
		configuracion_singleton = new CProcesaConfiguracion();
	return configuracion_singleton;
}

/**
  El caracter "#" es considerado como el comienzo de un comentario.
  Los nombres de las secciones van entre "[sección]"
*/

CProcesaConfiguracion::CProcesaConfiguracion(){
  items = nullptr;
  next_item = nullptr;
  next_item = items;
  n_items = 0;
  inicializado = false;
  this->sendToLog = false;
}
CProcesaConfiguracion::~CProcesaConfiguracion(){
	if(m_ruta_archivo!=nullptr)
		delete []m_ruta_archivo;
}

/**
  Este método lee el archivo de configuración pasado como parámetro y lo pone en la variable archivo
  de configuración, además lee cada uno de los parámetros.
  \param nombre_archivo_configuracion nombre del archivo de configuración que se desea leer.
  \return 0 si se leyó correctamente la configuración.
*/
int CProcesaConfiguracion::CargarArchivoConfiguracion(char * nombre_archivo_configuracion){
	inicializado = false;
	m_ruta_archivo=new char[strlen(nombre_archivo_configuracion)];
	sprintf(m_ruta_archivo,nombre_archivo_configuracion,strlen(nombre_archivo_configuracion));
  int tamanio_archivo = fsize(nombre_archivo_configuracion);
  char * buffer = new char[tamanio_archivo + 1];
  FILE *archivo = fopen(nombre_archivo_configuracion, "r");
  if(archivo == nullptr){
	  delete [] buffer;
    return ERROR_ABRIR_ARCHIVO;
  }
  fread(buffer, 1, tamanio_archivo, archivo);
  fclose(archivo);

  //Comprobamos si hay saltos de línea tipo windows y los modificamos.
  for(int i = 0; i < tamanio_archivo; i++)
  {
    if(buffer[i] == 0xD)
    {
      tamanio_archivo--;
      memmove(&buffer[i], &buffer[i+1], tamanio_archivo-i);
    }
  }

  int posicion = 0;
  char seccion[256];
  while(posicion < tamanio_archivo){
    posicion = LeeLinea(buffer, posicion, tamanio_archivo, seccion);
  }
    //Ya tenemos todos los parámetros, ahora los ordenamos.
  //OrdenaParametros();
  delete [] buffer;
  inicializado = true;
  return SIN_ERROR;
}

int CProcesaConfiguracion::LimpiarConfiguracion()
{
	if(!inicializado)
		return -1;
	item_configuracion *uno, *dos;
	dos = items;
	bool continuar = true;
	while(continuar)
	{
		uno = dos;
		if(uno->siguiente == nullptr)
			continuar = false;
		else
			dos = uno->siguiente;
		delete uno;
	}
	inicializado = false;
	items = nullptr;
	next_item = nullptr;
	return 0;
}

/**
  Este método salva los parámetros al archivo de configuración indicado, si no existen parámetros
  no se escribe nada
*/
int CProcesaConfiguracion::GuardarArchivoConfiguracion(char * nombre_archivo_configuracion/*=nullptr*/){
  if(items == nullptr)
    return NO_ITEMS;
  if(nombre_archivo_configuracion==nullptr)
  	nombre_archivo_configuracion=m_ruta_archivo;
  char *seccion = new char[1];
  seccion[0] = '\0';
  item_configuracion *item_tmp = items;
  FILE *archivo = fopen(nombre_archivo_configuracion, "w");
  if(archivo == nullptr)
    return ERROR_ABRIR_ARCHIVO;
  while(item_tmp != nullptr){
    if(strcmp(seccion, item_tmp->seccion)){
      seccion = item_tmp->seccion;
      fprintf(archivo, "[%s]\n", seccion);
    }
    fprintf(archivo, "%s = %s\n", item_tmp->nombre_item, item_tmp->valor_item);
    item_tmp = item_tmp->siguiente;
  }
  fclose(archivo);
  return SIN_ERROR;
}

/**
  Este método calcula el tamaño del archivo pasado como parámetro, esto es útil para reservar memoria para leer el archivo completo.
  \param nombre_archivo nombre del archivo del cual se quiere saber su tamaño.
*/
int CProcesaConfiguracion::fsize(char * nombre_archivo){
  int i = 0;
  char c;
  FILE * archivo = fopen(nombre_archivo, "r");
  if(archivo == nullptr)
    return 0;
  while(!feof(archivo)){
    fread(&c, 1, 1, archivo);
    i++;
  }
  fclose(archivo);
  return i-1;
}

/**
  Este método lee una linea y determina si es una sección nueva, un comentario o un parámetro de configuración. El puntero a sección
  será igual a nullptr para el comienzo del archivo, de esta manera, cuando se encuentre una nueva sección se sabrá.
  \param buffer buffer con el archivo de configuración.
  \param inicio inicio de la nueva linea.
  \param tamanio_buffer tamanio del archivo de configuración, para controlar que no se sale del buffer.
  \param seccion sección actual en la que se está trabajando, es la propia función la encargada de reservar memoria para guardar el nuevo
  tamaño de la sección.
  \return la posición del primer caracter de la siguiente linea.
*/
int CProcesaConfiguracion::LeeLinea(char * buffer, int inicio, int tamanio_buffer, char *seccion){
  int j, i = inicio;
  int fin;
  while(i < tamanio_buffer && buffer[i] != '\n'){
    i++;
  }
  fin = i;
  inicio = PasaEspacios(buffer, inicio, fin);  //Pasamos los espacios inicialies de la linea.
  i = inicio;
    //Comprobamos si es inicio de sección.
  if(buffer[i] == '['){  //Buscamos el nombre de la sección.
    while(i < fin && buffer[i] != ']')
      i++;
    if(i >= fin) return fin+1; //La linea es erronea y pasamos de ella.
    for(j = inicio + 1; j < i; j++)
      seccion[j - inicio - 1] = buffer[j];
    seccion[j - inicio - 1] = '\0';
    return fin + 1;
  }
    //Comprobamos si es comentario, para ello la linea deberá comenzar por #
  if(buffer[i] == '#') //Si es un comentario pasamos de la línea.
    return fin+1;
    //Por último comprobamos si es un parámetro, para que este sea válido la sección deberá ser distinta de nullptr.
  if(seccion != nullptr){
    int k, tamanio_seccion = strlen(seccion);
    //Se supone que ya estamos en el primer caracter y por tanto podemos considerarlo el nombre del parámetro.
    while((i < fin) && (buffer[i] != '='))
      i++;
    if(i >= fin) return fin+1;  //No existe el "=" y pasamos de la linea.
    j = RewindEspacios(buffer, i-1);  //Eliminamos los espacios entre el nombre del parámetro y el "=".
    if(next_item == nullptr){
      next_item = new item_configuracion;
      items = next_item;
    }else{
      next_item->siguiente = new item_configuracion;
      next_item = next_item->siguiente;
    }
    next_item->siguiente = nullptr;
    next_item->nombre_item = new char[j - inicio + 2];
    for(k = 0; inicio + k <= j; k++)
      next_item->nombre_item[k] = buffer[inicio + k];
    next_item->nombre_item[k] = '\0';
      //Leemos el valor del item.
    inicio = PasaEspacios(buffer, i+1, fin);
    i = inicio;
    while((i < fin) && (buffer[i] != '#'))
      i++;
    i = RewindEspacios(buffer, i-1);
    next_item->valor_item = new char[i - inicio + 2];
    for(k = 0; inicio + k <= i; k++)
      next_item->valor_item[k] = buffer[inicio + k];
    next_item->valor_item[k] = '\0';
    next_item->seccion = new char[tamanio_seccion + 1];
    for(i = 0; i < tamanio_seccion; i++)
      next_item->seccion[i] = seccion[i];
    next_item->seccion[i] = '\0';
    n_items++;
#ifdef _DEBUG_
  cout << "--[" << next_item->seccion << "] " << next_item->nombre_item << "=" << next_item->valor_item << "--" << endl;
#endif
  }
  return fin+1;
}

/**
  Este método busca a partir de la posición indicada como parámetros, en el buffer los espacios, y devuelve la posición del
  primer caracter distinto de espacio.
  \param buffer cadena en la que se realizará la búsqueda.
  \param inicio punto de inicio de la búsqueda.
  \param tamanio_buffer tamaño máximo del buffer.
  \return la posición del primer caracter distinto de espacio.
*/
int CProcesaConfiguracion::PasaEspacios(char * buffer, int inicio, int tamanio_buffer){
  while((inicio < tamanio_buffer) && (buffer[inicio] == ' '))
    inicio++;
  return inicio;
}

/**
  Este método busca a partir de la posición indicada como parámetro, en el buffer los espacios, y devuelve la posición del
  primer caracter distinto de espacio. La búsqueda se realiza hacia atrás en la caden.
  \param buffer cadena en la que se realizará la búsqueda.
  \param inicio punto de inicio de la búsqueda.
  \return la posición del primer caracter distinto de espacio.
*/
int CProcesaConfiguracion::RewindEspacios(char * buffer, int inicio){
  while((inicio > 0) && (buffer[inicio] == ' '))
    inicio--;
  return inicio;
}

/**
  Esta función busca el parámetro dentro de la sección, en caso de no encontrarlo, lo incluye como un nuevo parámetro
*/
char * CProcesaConfiguracion::GetParametroStr(const char *seccion, const char *parametro){
  item_configuracion * item_tmp = items;
  while(item_tmp != nullptr){
    if(strncmp(item_tmp->seccion, seccion, strlen(seccion)) == 0){
      if(strncmp(item_tmp->nombre_item, parametro, strlen(parametro)) == 0){
        return item_tmp->valor_item;
      }
    }
    item_tmp = item_tmp->siguiente;
  }
	if(sendToLog)
	{
	  LogManager *log = LogManager::factoryLogManager();
	  if(log != nullptr)
		  log->EscribirTexto("Param '"+string(parametro)+"' not found in section '"+string(seccion)+"'", LogManager::log_warning, true);
	  /*else
		  printf("Parámetro: '%s' de la sección: '%s'. no encontrado\n", parametro, seccion);*/
	}
	/*else
		printf("Parámetro: '%s' de la sección: '%s'. no encontrado\n", parametro, seccion);*/
  return nullptr;
}

/**
  Esta función busca el parámetro dentro de la sección, en caso de no encontrarlo, lo incluye como un nuevo parámetro
*/
int CProcesaConfiguracion::GetParametroInt(const char *seccion, const char *parametro, int valor_predefinido){
    item_configuracion * item_tmp = items;
  while(item_tmp != nullptr){
    if(strncmp(item_tmp->seccion, seccion, strlen(seccion)) == 0){
      if(strncmp(item_tmp->nombre_item, parametro, strlen(parametro)) == 0){
        return atoi(item_tmp->valor_item);
      }
    }
    item_tmp = item_tmp->siguiente;
  }
	if(sendToLog)
	{
	  LogManager *log = LogManager::factoryLogManager();
	  if(log != nullptr)
		  log->EscribirTexto("Param '"+string(parametro)+"' not found in section '"+string(seccion)+"'", LogManager::log_warning, true);
	  /*else
		  printf("Parámetro: '%s' de la sección: '%s'. no encontrado\n", parametro, seccion);*/
	}
	/*else
		printf("Parámetro: '%s' de la sección: '%s'. no encontrado\n", parametro, seccion);*/
  return valor_predefinido;
}

double CProcesaConfiguracion::GetParametroReal(const char *seccion, const char *parametro, double valor_predefinido){
  item_configuracion * item_tmp = items;
  while(item_tmp != nullptr){
    if(strncmp(item_tmp->seccion, seccion, strlen(seccion)) == 0){
      if(strncmp(item_tmp->nombre_item, parametro, strlen(parametro)) == 0){
        return atof(item_tmp->valor_item);
      }
    }
    item_tmp = item_tmp->siguiente;
  }
	if(sendToLog)
	{
	  LogManager *log = LogManager::factoryLogManager();
	  if(log != nullptr)
		  log->EscribirTexto("Param '"+string(parametro)+"' not found in section '"+string(seccion)+"'", LogManager::log_warning, true);
	  /*else
		  printf("Parámetro: '%s' de la sección: '%s'. no encontrado\n", parametro, seccion);*/
	}
	/*else
		printf("Parámetro: '%s' de la sección: '%s'. no encontrado\n", parametro, seccion);*/
  return valor_predefinido;
}

/**
  Esta función añade un nuevo parámetro al archivo de configuracón dentro de la sección indicada.
  Pone el parámetro en la sección indicada si ya existe, si no, crea una nueva. Antes de añadir el parámetro
  comprueba si existe, en caso de existir únicamente modifica el valor de dicho parámetro con el nuevo valor.
  \param seccion nombre de la sección en la cual ha de ser incluido el parámetro
  \param nombre_parametro nombre del nuevo parámetro.
  \param valor valor para el nuevo parámetro, en este caso se trata de una cadena de caracteres.
  \return código de finalización de la función
*/
int CProcesaConfiguracion::AddParametro(const char * seccion, const char * nombre_parametro, const char * valor){
  item_configuracion *item_tmp = items;
  item_configuracion *nuevo_item;
  bool aniadir = false;
  bool dentro_seccion = false;
    //Estamos en el bucle hasta que se acabaron los archivos de configuración o se acabó la sección de interés.
  if(!strncmp(seccion, item_tmp->seccion, strlen(seccion))){
    if(!strncmp(nombre_parametro, item_tmp->nombre_item, strlen(nombre_parametro))){  //Comprobamos si ya existe el parámetro.
      delete [] item_tmp->valor_item;
      item_tmp->valor_item = new char[strlen(valor)];
      strcpy(item_tmp->valor_item, valor);
      return SIN_ERROR;
    }
    dentro_seccion = true;
  }
  while(item_tmp->siguiente != nullptr && !aniadir){
    if(!strncmp(seccion, item_tmp->siguiente->seccion, strlen(seccion))){
      if(!strncmp(nombre_parametro, item_tmp->siguiente->nombre_item, strlen(nombre_parametro))){
        delete [] item_tmp->siguiente->valor_item;
        item_tmp->siguiente->valor_item = new char[strlen(valor)];
        strcpy(item_tmp->siguiente->valor_item, valor);
        return SIN_ERROR;
      }
      dentro_seccion = true;
      item_tmp = item_tmp->siguiente;
    }else if(dentro_seccion)
      aniadir = true;
    else
      item_tmp = item_tmp->siguiente;
  }
  nuevo_item = new item_configuracion;
  if(items == nullptr){  //Si no exist�a ningún archivo, se comienza la lista desde 0
    items = nuevo_item;
    nuevo_item->siguiente = nullptr;
  }else{
    nuevo_item->siguiente = item_tmp->siguiente;
    item_tmp->siguiente = nuevo_item;
  }
  nuevo_item->seccion = new char[strlen(seccion)];
  strcpy(nuevo_item->seccion, seccion);
  nuevo_item->nombre_item = new char[strlen(nombre_parametro)];
  strcpy(nuevo_item->nombre_item, nombre_parametro);
  nuevo_item->valor_item = new char[strlen(valor)];
  strcpy(nuevo_item->valor_item, valor);
  return SIN_ERROR;
}

/**
  Esta función añade un nuevo parámetro al archivo de configuración dentro de la sección indicada.
  Pone el parámetro en la sección indicada si ya existe, si no, crea una nueva. Antes de añadir el parámetro
  comprueba si existe, en caso de existir únicamente modifica el valor de dicho parámetro con el nuevo valor.
  \param seccion nombre de la sección en la cual ha de ser incluido el parámetro
  \param nombre_parametro nombre del nuevo parámetro.
  \param valor valor para el nuevo parámetro, en este caso se trata de un entero
  \return código de finalización de la función
*/
int CProcesaConfiguracion::AddParametro(const char * seccion, const char * nombre_parametro, int valor){
  item_configuracion *item_tmp = items;
  item_configuracion *nuevo_item;
  bool aniadir = false;
  bool dentro_seccion = false;
    //Estamos en el bucle hasta que se acabaron los archivos de configuración o se acabó la sección de interés.
  if(!strncmp(seccion, item_tmp->seccion, strlen(seccion))){
    if(!strncmp(nombre_parametro, item_tmp->nombre_item, strlen(nombre_parametro))){
      delete [] item_tmp->valor_item;
      item_tmp->valor_item = new char[256];
      sprintf(item_tmp->valor_item, "%d", valor);
      return SIN_ERROR;
    }
    dentro_seccion = true;
  }
  while(item_tmp->siguiente != nullptr && !aniadir){
    if(!strncmp(seccion, item_tmp->siguiente->seccion, strlen(seccion))){
      if(!strncmp(nombre_parametro, item_tmp->siguiente->nombre_item, strlen(nombre_parametro))){
        delete [] item_tmp->siguiente->valor_item;
        item_tmp->siguiente->valor_item = new char[256];
        sprintf(item_tmp->siguiente->valor_item, "%d", valor);
        return SIN_ERROR;
      }
      dentro_seccion = true;
      item_tmp = item_tmp->siguiente;
    }else if(dentro_seccion)
      aniadir = true;
    else
      item_tmp = item_tmp->siguiente;
  }
  nuevo_item = new item_configuracion;
  if(items == nullptr){  //Si no exist�a ningún archivo, se comienza la lista desde 0
    items = nuevo_item;
    nuevo_item->siguiente = nullptr;
  }else{
    nuevo_item->siguiente = item_tmp->siguiente;
    item_tmp->siguiente = nuevo_item;
  }
  nuevo_item->seccion = new char[strlen(seccion)];
  strcpy(nuevo_item->seccion, seccion);
  nuevo_item->nombre_item = new char[strlen(nombre_parametro)];
  strcpy(nuevo_item->nombre_item, nombre_parametro);
  nuevo_item->valor_item = new char[256];
  sprintf(nuevo_item->valor_item, "%d", valor);
  return SIN_ERROR;
}

/**
  Esta función añade un nuevo parámetro al archivo de configuración dentro de la sección indicada.
  Pone el parámetro en la sección indicada si ya existe, si no, crea una nueva. Antes de añadir el parámetro
  comprueba si existe, en caso de existir únicamente modifica el valor de dicho parámetro con el nuevo valor.
  \param seccion nombre de la sección en la cual ha de ser incluido el parámetro
  \param nombre_parametro nombre del nuevo parámetro.
  \param valor valor para el nuevo parámetro, en este caso se trata de un double
  \return código de finalización de la función
*/
int CProcesaConfiguracion::AddParametro(const char * seccion, const char * nombre_parametro, double valor){
  item_configuracion *item_tmp = items;
  item_configuracion *nuevo_item;
  bool aniadir = false;
  bool dentro_seccion = false;
    //Estamos en el bucle hasta que se acabaron los archivos de configuración o se acabó la sección de interés.
  if(!strncmp(seccion, item_tmp->seccion, strlen(seccion))){
    if(!strncmp(nombre_parametro, item_tmp->nombre_item, strlen(nombre_parametro))){
      delete [] item_tmp->valor_item;
      item_tmp->valor_item = new char[256];
      sprintf(item_tmp->valor_item, "%f", valor);
      return SIN_ERROR;
    }
    dentro_seccion = true;
  }
  while(item_tmp->siguiente != nullptr && !aniadir){
    if(!strncmp(seccion, item_tmp->siguiente->seccion, strlen(seccion))){
      if(!strncmp(nombre_parametro, item_tmp->siguiente->nombre_item, strlen(nombre_parametro))){
        delete [] item_tmp->siguiente->valor_item;
        item_tmp->siguiente->valor_item = new char[256];
        sprintf(item_tmp->siguiente->valor_item, "%f", valor);
        return SIN_ERROR;
      }
      dentro_seccion = true;
      item_tmp = item_tmp->siguiente;
    }else if(dentro_seccion)
      aniadir = true;
    else
      item_tmp = item_tmp->siguiente;
  }
  nuevo_item = new item_configuracion;
  if(items == nullptr){  //Si no existía ningún archivo, se comienza la lista desde 0
    items = nuevo_item;
    nuevo_item->siguiente = nullptr;
  }else{
    nuevo_item->siguiente = item_tmp->siguiente;
    item_tmp->siguiente = nuevo_item;
  }
  nuevo_item->seccion = new char[strlen(seccion)];
  strcpy(nuevo_item->seccion, seccion);
  nuevo_item->nombre_item = new char[strlen(nombre_parametro)];
  strcpy(nuevo_item->nombre_item, nombre_parametro);
  nuevo_item->valor_item = new char[256];
  sprintf(nuevo_item->valor_item, "%f", valor);
  return SIN_ERROR;
}

/**
  Este método ordena los parámetros poniendo todos los parámetros con la misma sección juntos, no
  se hace una ordenación alfabética, de este modo cuando se escriba el archivo de configuración todos
  los parámetros estarán juntos.
  //////No se acabó de implementar porque de momento se supone que las secciones no están duplicadas.
  \return código de finalización de la función.
*/
int CProcesaConfiguracion::OrdenaParametros(){
//  item_configuracion * item_tmp = items;
//  item_configuracion * item_tmp2 = items;
//  char * seccion = nullptr;
//  while(item_tmp != nullptr){
//    item_tmp = item_tmp->siguiente;
//  }
  return SIN_ERROR;
}

/**
 * Este método devuelve la estructura que contiene el valor de un determinado parámetro de configuración.
 * Se utiliza para monitorizar el valor del parámetro sin necesidad de buscarlo cada vez en el array de
 * items de configuración.
 * @param seccion
 * @param parametro
 * @return
 */
item_configuracion *CProcesaConfiguracion::GetItemByName(const char * seccion, const char *parametro)
{
	item_configuracion *item = this->items;
	while(item != nullptr){
		if(strncmp(item->seccion, seccion, strlen(seccion)) == 0){
			if(strncmp(item->nombre_item, parametro, strlen(parametro)) == 0){
				return item;
			}
		}
		item = item->siguiente;
	}
	return nullptr;
}
