/********************************************************************
============================================================================
 Name        : ClientLogginControl.h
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
#ifndef CLIENTLOGGINCONTROL_H
#define CLIENTLOGGINCONTROL_H

#include <QObject>
#include <QString>
#include <QMap>

/**
 * @brief The ClientLogginControl class Esta clase lee y mantiene el registro de usuarios con las contraseñas
 * y se encarga de hacer las comprobaciones para dar acceso a los clientes o rechazar la conexión.
 */
class ClientLogginControl : public QObject
{
    Q_OBJECT
public:
    explicit ClientLogginControl(QObject *parent = nullptr);
    ~ClientLogginControl();
private:
    int ReadUsersFile();
signals:

public slots:
private:
    struct UserStr{
        QString user;
        QString realName;
        QByteArray password;
        quint8 activo;
    };
    QMap<QString, UserStr> user_pass;
};

#endif // CLIENTLOGGINCONTROL_H
