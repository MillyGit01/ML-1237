/********************************************************************
============================================================================
 Name        : UserData.h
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
#ifndef USERDATA_H
#define USERDATA_H

#include <QString>

#include <QSqlDatabase>

#define SEPARADOR_CAMPOS ':'

/**
 * @brief The UserData class Información del usuario para hacer el login.
 */
class UserData
{
public:
    static UserData *singleton();
    enum ValidationResult {UserNotInDatabase, IncorrectPassword, LoginSuccess, DatabaseError};
//    enum{INACTIVE=0, ACTIVE, UNKNOWN};
//    UserData(const QString lineadatos);

//    bool IsConfigurationValid() const {return this->configurationValid;}
    ValidationResult ValidateUser(const QString userIn, const QString passIn) const;

//    QString GetUserName() const { return this->user;}
//    QString GetRealName() const { return this->realName;}
//    quint16 GetUserStatus() const { return this->status;}
private:
    UserData(){}
    static UserData* userData_singleton;
//    QString realName;
//    QString user;
//    QString salt;
//    QString hashedPass;
//    quint16 status;
//    bool configurationValid;

public:
    QSqlDatabase *sqliteDb;
    void setSqliteDb(QSqlDatabase *sqliteDb) {this->sqliteDb = sqliteDb;}
};

#endif //USERDATA_H
