/********************************************************************
============================================================================
 Name        : ClientLogginControl.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date	     : 2018 - 9 - 27
 Copyright   : 2018 DSI+
 WEB	     : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2018, DSI+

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
#include "ClientLogginControl.h"
#include "RemoteInterface_common.h"
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
#include <04-Xml/procesaconfiguracionxml.h>

#define SEPARADOR_CAMPOS_USER_FILE ':'

ClientLogginControl::ClientLogginControl(QObject *parent) : QObject(parent)
{

}

ClientLogginControl::~ClientLogginControl()
{

}

int ClientLogginControl::ReadUsersFile()
{
    QString passFilename;
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(QString(TAG_PASS_FILENAME)+"#"+BASIC_RI_XML_PATH, &passFilename);
    if(passFilename.length() == 0)
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("User-Password filename is empty").toStdString(), LogManager::log_error, true);
        return RI_PASS_FILENAME_NOT_FOUND;
    }
    QFile fid(passFilename);
    if(!fid.open(QFile::ReadOnly))
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("User-Password filename '%1' can not be open").arg(passFilename).toStdString(), LogManager::log_error, true);
        return RI_PASS_FILENAME_NOT_FOUND;
    }
    int activos = 0;
    while(!fid.atEnd())
    {
        QByteArray linea = fid.readLine();
        QList<QByteArray> campos = linea.split(SEPARADOR_CAMPOS_USER_FILE);
        if(campos.length() != 4)
            continue;
        UserStr usr;
        usr.realName = campos.at(0);
        usr.user = campos.at(1);
        usr.password = campos.at(2);
        usr.activo = static_cast<quint8>(campos.at(3).toUInt());
        this->user_pass.insert(usr.user, usr);
        activos += fabs(usr.activo);
    }
    if(this->user_pass.count() == 0)
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("No valid users are defined for RemoteInterface access").toStdString(), LogManager::log_warning, true);
        return RI_PASS_NO_VALID_USERS;
    }
    if(activos == 0)
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("No active users are defined for RemoteInterface access").toStdString(), LogManager::log_warning, true);
        return RI_PASS_NO_VALID_USERS;
    }
    return RI_NO_ERROR;
}
