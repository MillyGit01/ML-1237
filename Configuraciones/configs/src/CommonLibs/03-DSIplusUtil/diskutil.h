/********************************************************************
 ============================================================================
 Name        : diskutil.h
 Author      : Jorge Marina Juárez (DSI+)
 Version     : 1.0
 Date		 : 28/06/2011
 Copyright   : 2011 DSI+
 WEB		 : http://www.dsiplus.es
 Description : Contiene diversas utilidades de disco como calcular el porcentaje
 de espacio libre, borrar el directorio más antiguo, ...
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

#ifndef DISKUTIL_H_
#define DISKUTIL_H_

#include <string>

#define ERR_FREE_DISK_SPACE	-90
#define ERR_NO_DIRS_TO_DELETE	-91

using namespace std;

/**
 * \ingroup dsiplusutil
 *
 */
class DiskUtil {
public:
	DiskUtil();
	virtual ~DiskUtil();
	void SetPorcentajeMinEspacioDisco(int porcentaje){this->porcentaje_espacio_min_disco = porcentaje;}
	int ComprobarLiberarEspacio(char *path_base);
	float CalcularEspacioLibre(char *path);
	int BorrarDirectorioMasAntiguo(char *path_base);
	bool BorrarDirectorioRecursivo(string path);
private:
	int porcentaje_espacio_min_disco;	//!<Porcentaje mínimo de espacio en disco, si no hay suficiente se intenta liberar espacio en el momento de escribir.
	bool EsDirectorio(char path[]);
};

#endif /* DISKUTIL_H_ */
