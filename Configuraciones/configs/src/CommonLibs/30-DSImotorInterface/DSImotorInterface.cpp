/********************************************************************
============================================================================
 Name        : DSImotorInterface.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 22/10/2015
 Copyright   : 2015 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2015, DSI+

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

#include "DSImotorInterface.h"
#include <QLibrary>
#include <QFile>
#include <QDir>
#include <03-DSIplusUtil/logmanager.h>
#include <03-DSIplusUtil/AuxFn.h>
#include <04-Xml/procesaconfiguracionxml.h>

DSImotorInterface* DSImotorInterface::NewMotor(const QString &init_xml_file)
{
    QFile fid(init_xml_file);
    if(!fid.open(QFile::ReadOnly))
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("Error reading xml motor config file").toStdString()+DOSPTOS+init_xml_file.toStdString(), LogManager::log_error, true);
        return NULL;
    }
    QString content = fid.readAll();
    QString typeString;
    CProcesaConfiguracionXml config_tmp;
    config_tmp.LoadFile(init_xml_file);
    if(config_tmp.GetParameter("Type#Motor", &typeString))
    {
        QString dllPath;
        CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Plugin_Path#General#Configuration", &dllPath);
        QLibrary *plugin = new QLibrary(dllPath+QDir::separator()+typeString);
        if(!plugin->load())
        {
            LogManager::factoryLogManager()->EscribirTexto((TR("Plugin load failed")+DOSPTOS+typeString+PUNTO+plugin->errorString()).toStdString(), LogManager::log_warning, true);
            return NULL;
        }
        CreateMotor nm = (CreateMotor) plugin->resolve("NewMotor");
        if(nm == NULL)
        {
            LogManager::factoryLogManager()->EscribirTexto((TR("Motor wasn't loaded, no 'CreateMotor' method found")).toStdString(), LogManager::log_error, true);
            return NULL;
        }
        DSImotorInterface *motor = nm(init_xml_file.toStdString().c_str());
        return motor;
    }else{
        LogManager::factoryLogManager()->EscribirTexto((TR("Motor type not found in XML or format error in file")+DOSPTOS_COMILLAS_INICIO+init_xml_file+COMILLAS_FIN).toStdString(), LogManager::log_error, true);
    }
    fid.close();
    return NULL;
}

bool DSImotorInterface::FreeMotor(DSImotorInterface *motor)
{
    if(motor)
        delete motor;
    return true;
}

DSImotorInterface::DSImotorInterface(QString xmlFilenameIn)
    : xmlFilename(xmlFilenameIn), hasConfigDialog(false), initiated(false)
{
}
