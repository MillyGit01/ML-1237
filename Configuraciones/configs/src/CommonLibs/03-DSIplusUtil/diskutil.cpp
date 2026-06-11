/********************************************************************
 ============================================================================
 Name        : diskutil.cpp
 Author      : Jorge Marina Juárez (DSI+)
 Version     : 1.0
 Date		 : 28/06/2011
 Copyright   : 2011 DSI+
 WEB		 : http://www.dsiplus.es
 Description : 
 ============================================================================
 http://www.dsiplus.es

 Copyright (c) 2011, DSI+

 All rights reserved.

 Redistribution and use in source and/or binary forms, with or without
 modification, are NOT permitted without specific prior written permission.

 Redistributions in binary form must reproduce the above copyright
 notice, this list of conditions and the following disclaimer in the
 documentation and/or other materials provided with the distribution.

 Neither the name of DSI+ nor the names of its contributors
 may be used to endorse or promote products derived from this
 software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
 TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
 THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
 DAMAGE.

 ********************************************************************/

#include "diskutil.h"
#include <sys/statvfs.h>
#include <errno.h>
#include <string.h>
#include <strings.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <dirent.h>
#include <stdio.h>

#include "logmanager.h"

DiskUtil::DiskUtil()
{
	this->porcentaje_espacio_min_disco = 5;
}

DiskUtil::~DiskUtil() {
	// TODO Auto-generated destructor stub
}

/**
 * Comprueba el espacio disponible en disco en el directorio de almacenamiento de las adquisiciones, si ese
 * espacio es menor, porcentualmente, que el fijado en el archivo de configuración se borran los directorios
 * antiguos, no se comprueba el nombre por lo que si hay información que se desee preservar en algún directorio
 * será necesario moverlo a un lugar seguro.
 * \return 0 si se pudo comprobar y en su caso liberar espacio o un valor negativo en caso de error.
 */
int DiskUtil::ComprobarLiberarEspacio(char *path_base)
{
	char cadena[256];
	int ret;
	float porcentaje_espacio_libre = this->CalcularEspacioLibre(path_base);
	sprintf(cadena, "Free space on disk: %f %%.", porcentaje_espacio_libre);
	LogManager::factoryLogManager()->EscribirTexto(cadena, LogManager::log_log2, true);
	//printf("Tamaño del disco: %ld MB, tamaño libre: %ld MB\n", stat.f_blocks*stat.f_bsize/1024/1024, stat.f_bfree*stat.f_bsize/1024/1024);
	if(porcentaje_espacio_libre >= this->porcentaje_espacio_min_disco)
		return 0;
	LogManager::factoryLogManager()->EscribirTexto("Is necessary to free disk space", LogManager::log_log1, true);
	while((porcentaje_espacio_libre < this->porcentaje_espacio_min_disco+5) && porcentaje_espacio_libre > 0)	//Ponemos una histéresis del 5%
	{
		ret = BorrarDirectorioMasAntiguo(path_base);
		if(ret < 0)
			return ret;
		//Comprobamos nuevamente el espacio disponible.
		porcentaje_espacio_libre = this->CalcularEspacioLibre(path_base);
	}
	return 0;
}

/**
 * Calcula el porcentaje de espacio libre en disco, el disco utilizado es en el que se encuentra el path
 * pasado como parámetro.
 * \param path del disco en el que calcular el porcentaje de espacio libre.
 * \return el porcentaje de espacio libre en disco o un valor negativo con el código de error en caso de fallo.
 */
float DiskUtil::CalcularEspacioLibre(char *path)
{
	char cadena[256];
	struct statvfs stat;
	int ret = statvfs(path, &stat);
	if(ret)
	{
		sprintf(cadena, "Error reading free space on disk. Errno: %d", errno);
		LogManager::factoryLogManager()->EscribirTexto(cadena, LogManager::log_warning, true);
		return ERR_FREE_DISK_SPACE;
	}
	return (stat.f_bfree * 100.0 / stat.f_blocks);
}

/**
 * Busca entre los subdirectorios del directorio base pasado como parámetro el más antiguo y lo borra recursivamente.
 * \param path_base directorio base a partir del cual se buscan los directorios a borrar.
 * \return 0 si se pudo borrar el directorio correctamente o un valor negativo en caso de error.
 */
int DiskUtil::BorrarDirectorioMasAntiguo(char *path_base)
{
    DIR *pdir = nullptr; // remember, it's good practice to initialise a pointer to nullptr!
    pdir = opendir (path_base); // "." will refer to the current directory
    char dir_borrar[256];
    struct dirent *pent = nullptr;
    time_t older = time(0);
    if (pdir == nullptr) // if pdir wasn't initialised correctly
    { // print an error message and exit the program
        LogManager::factoryLogManager()->EscribirTexto("Deleting dir, 'pdir' could not be initialised correctly", LogManager::log_warning, true);
        return ERR_FREE_DISK_SPACE; // exit the function
    } // end if
    int directorios_escaneados = 0;
    while ((pent = readdir (pdir))) // while there is still something in the directory to list
    {
        if (pent == nullptr) // if pent has not been initialised correctly
        { // print an error message, and exit the program
            LogManager::factoryLogManager()->EscribirTexto("Deleting dir, 'pent' could not be initialised correctly", LogManager::log_warning, true);
            return ERR_FREE_DISK_SPACE; // exit the function
        }
        directorios_escaneados++;
        // otherwise, it was initialised correctly. let's print it on the console:
        if(pent->d_type == DT_DIR && pent->d_name[0] != '.')	//No tenemos en cuenta el directorio propio, el base y los ocultos.
        {
        	char filename[1024];
        	sprintf(filename,"%s/%s", path_base, pent->d_name);
        	struct stat estado_archivo;
        	stat(filename, &estado_archivo);
        	if(estado_archivo.st_ctim.tv_sec < older)
        	{
        		older = estado_archivo.st_ctim.tv_sec;
        		strcpy(dir_borrar, filename);
        	}
        }
    }
    LogManager::factoryLogManager()->EscribirTexto("=====Deleting dir: "+string(dir_borrar), LogManager::log_log1, true);
    this->BorrarDirectorioRecursivo(string(dir_borrar));
    // finally, let's close the directory
    closedir (pdir);
    if(directorios_escaneados == 0)
    	return ERR_NO_DIRS_TO_DELETE;
	return 0;
}

/**
 * Comprueba si es un directorio por un método un poco artesanal pero que funciona, como no lo hice yo
 * lo dejo como está.
 * \param path camino al archivo/directorio para comprobar.
 * \return verdadero si es directorio y falso en caso contrario.
 */
bool DiskUtil::EsDirectorio(char path[]) {
    int i = strlen(path) - 1;
    if (path[strlen(path)] == '.') {return true;} // exception for directories
    // such as /. and /..
    for(; i >= 0; i--) {
        if (path[i] == '.') return false; // if we first encounter a . then it's a file
        else if (path[i] == '/') return true; // if we first encounter a \ it's a dir
    }
    return false;
}

/**
 * Borra recursivamente el contenido del directorio y el propio directorio.
 * \param path camino al directorio para borrar.
 * \return verdadero si no hubo problemas o falso en caso contrario.
 */
bool DiskUtil::BorrarDirectorioRecursivo(string path) {
    if (path[path.length()-1] != '/') path += "/";
    // first off, we need to create a pointer to a directory
    DIR *pdir = nullptr; // remember, it's good practice to initialise a pointer to nullptr!
    pdir = opendir (path.c_str());
    struct dirent *pent = nullptr;
    if (pdir == nullptr) { // if pdir wasn't initialised correctly
        return false; // return false to say "we couldn't do it"
    } // end if
    char file[256];

    while ((pent = readdir (pdir)))	// while there is still something in the directory to list
    {
		for (int i = 0; i < 256; i++) file[i] = '\0';
		strcat(file, path.c_str());
		if (pent == nullptr) { // if pent has not been initialised correctly
			return false; // we couldn't do it
		} // otherwise, it was initialised correctly, so let's delete the file~
		if(strcmp(pent->d_name, ".") == 0 || strcmp(pent->d_name, "..") == 0)	//Los ignoramos.
			continue;
		strcat(file, pent->d_name); // concatenate the strings to get the complete path
		if (pent->d_type == DT_DIR)
		{
			BorrarDirectorioRecursivo(file);
		} else { // it's a file, we can use remove
			remove(file);
		}
    }
    // finally, let's clean up
    closedir (pdir); // close the directory
    if (!rmdir(path.c_str())) return false; // delete the directory
    return true;
}
