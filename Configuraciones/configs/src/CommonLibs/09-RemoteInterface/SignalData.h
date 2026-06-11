/********************************************************************
============================================================================
 Name        : SignalData.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 2018-09-11
 Copyright   : 2018 DSI+
 WEB		 : http://www.dsiplus.es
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
#ifndef SIGNALDATA_H
#define SIGNALDATA_H

#include <QObject>

/**
 * @brief The SignalData class Clase base para la gestión de una variable que puede ser representada.
 */
class SignalData : public QObject
{
    Q_OBJECT
public:
    enum SignalType{SIGNAL_X=0, SIGNAL_Y, SIGNAL_XY, SIGNAL_UNKNOWN};
    explicit SignalData(QString id,
                        QString name,
                        QString units,
                        QString scale_range,
                        QString scale,
                        QString nominal,
                        QString symbol,
                        SignalData::SignalType signalType,
                        QObject *parent = nullptr);
    explicit SignalData(const SignalData&);
    ~SignalData(){}

    QString GetId() const {return this->id;}
    QString GetName() const {return this->name;}
    QString GetUnits() const {return this->units;}
    QString GetScaleRange() const {return this->scale_range;}
    QString GetRange() const {return this->range;}
    QString GetNominal() const {return this->nominal;}
    QString GetSymbol() const {return this->symbol;}
    void SetRange(QPair<qreal, qreal> newRange);
    void SetRange(QList<qreal> newRange); //para cuando tenemos que actualizar rango en una señal XY
    void SetNominal(qreal newNominalValue);
    SignalData::SignalType GetType() const {return this->signalType;}
    SignalData& operator = (const SignalData& in);
signals:

public slots:

private:
    QString id;
    QString name;
    QString units;
    QString scale_range;
    QString range;
    QString nominal;
    QString symbol;
    SignalType signalType;
};

#endif // SIGNALDATA_H
