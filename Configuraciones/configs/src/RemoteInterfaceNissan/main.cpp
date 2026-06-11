/********************************************************************
============================================================================
 Name        : main.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : %{CurrentDate} %DATE%-%MONTH%-%YEAR%
 Copyright   : %YEAR% DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) %YEAR%, DSI+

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
#include "RemoteInterfaceNissan.h"
#include <QApplication>
#include <QMessageBox>
#include <03-DSIplusUtil/AuxFn.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <iostream>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    if(argc < 2)
    {
        QMessageBox::warning(nullptr, TR("Config file not found"), TR("Configuration file was not passed as param, please pass it as a param of the application"));
        std::cout << "No se ha indicado el archivo de configuración\n";
        exit(0);
    }
    if(CProcesaConfiguracionXml::factoryProcesaConfiguracion()->LoadFile(argv[1]) != 0)
    {
        QMessageBox::critical(nullptr, "Config file", "Error reading configuration file. Applicacion can not continue.");
        exit(0);
    }

    RemoteInterfaceNissan w;

 //   w.show();

    return a.exec();
}
