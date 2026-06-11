/********************************************************************
============================================================================
 Name        : UserData.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date	     : 07-10-2018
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

#include "UserData.h"
#include <QStringList>
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <qpassworddigestor.h>

#include "RemoteInterface_common.h"
#include <QSqlQuery>

UserData *UserData::userData_singleton = nullptr;

UserData *UserData::singleton()
{
    if (userData_singleton == nullptr) {
        userData_singleton = new UserData();
    }
    return userData_singleton;
}
//UserData::UserData(const QString linea) : configurationValid(false)
//{
//    const QStringList campos = linea.split(SEPARADOR_CAMPOS);
//    if (campos.length() != 5)
//    {
//        LogManager::factoryLogManager()->EscribirTexto(TR("Invalid line in users file").toStdString(), LogManager::log_warning, true);
//        return;
//    }
//    this->realName = campos[0];
//    this->user = campos[1];
//    this->salt = campos[2];
//    this->hashedPass = campos[3];
//    this->status = campos[4].toUShort();
//    this->configurationValid = true;
//}

/**
 * @brief UserData::ValidateUser Comprueba si el nombre de usuario y la contraseña coinciden. La contraseña se mezcla con la sal del archivo passfilename.ric y se compara su hash con el establecido
 * @param userIn Nombre de usuario
 * @param passIn Contraseña en texto plano
 * @return
 */
UserData::ValidationResult UserData::ValidateUser(const QString userIn, const QString passIn) const
{
    QString salt, hash;

    QSqlDatabase sqliteDb = *this->sqliteDb;

    if (sqliteDb.open()) {
        QSqlQuery query(sqliteDb);
        query.prepare("SELECT salt, hash FROM users WHERE username=?");
        query.addBindValue(userIn);
        query.exec();

        bool noUser = true;
        while (query.next()) {
            noUser = false;
            salt = query.value("salt").toString();
            hash = query.value("hash").toString();
        }

        if (noUser) {
            return ValidationResult::UserNotInDatabase;
        }
    } else {
		DSI_LOG_WARNING(TR("No se puede abrir la bbdd"));
    }
    sqliteDb.close();

    const QByteArray passInBA = passIn.toLocal8Bit();
    QByteArray saltBA;
    for (int i = 0; i < 32; i+=2) {
        QString byte = QString(salt[i]) + salt[i+1]; //"ee" "d3" ...
        saltBA.append(char(byte.toInt(nullptr, 16)));
    }

    // Se siguen las recomendaciones de
    // https://crackstation.net/hashing-security.htm
    const QByteArray hashedPassIn = QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha1, passInBA, saltBA, 32000, 16);


    if (hashedPassIn.toHex() == hash) {
        return ValidationResult::LoginSuccess;
    } else {
        return ValidationResult::IncorrectPassword;
    }
}
