/********************************************************************
============================================================================
 Name        : SignalData.cpp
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
#include "SignalData.h"

SignalData::SignalData(const SignalData& in) : QObject(in.parent())
{
    this->id = in.GetId();
    this->name = in.GetName();
    this->units = in.GetUnits();
    this->scale_range = in.GetScaleRange();
    this->range = in.GetRange();
    this->nominal = in.GetNominal();
    this->symbol = in.GetSymbol();
    this->signalType = in.GetType();
}

SignalData::SignalData(QString idIn,
                       QString nameIn,
                       QString unitsIn,
                       QString scale_range,
                       QString range,
                       QString nominal,
                       QString symbol,
                       SignalData::SignalType signalTypeIn,
                       QObject *parent) :
    QObject(parent),
    id(idIn),
    name(nameIn),
    units(unitsIn),
    scale_range(scale_range),
    range(range),
    nominal(nominal),
    symbol(symbol),
    signalType(signalTypeIn)
{

}

SignalData& SignalData::operator = (const SignalData& in)
{
    const SignalData d(in);
    this->id = in.GetId();
    this->name = in.GetName();
    this->units = in.GetUnits();
    this->scale_range = in.GetScaleRange();
    this->range = in.GetRange();
    this->nominal = in.GetNominal();
    this->symbol = in.GetSymbol();
    this->signalType = in.GetType();
    return *this;
}

void SignalData::SetNominal(qreal newNominalValue)
{
    //convertimos el nuevo valor nominal de la señal a la QString adecuada
    this->nominal = QString::number(newNominalValue);
}

void SignalData::SetRange(QPair<qreal, qreal> newRange)
{
    //dejamos una QString preparada para ser leida como array en javascript
    //"[toleranciaInf, toleranciaSup]"
    this->range = "[" + QString::number(newRange.first) + "," + QString::number(newRange.second) + "]";
}

void SignalData::SetRange(QList<qreal> newRange)
{
    if (newRange.length() == 4 && this->signalType==SIGNAL_XY) {
        this->range = "[" + QString::number(newRange[0]) + "," +
                            QString::number(newRange[1]) + "," +
                            QString::number(newRange[2]) + "," +
                            QString::number(newRange[3]) + "]";
    } else if (newRange.length() == 6 && this->signalType==SIGNAL_XY) {
        this->range = "[" + QString::number(newRange[0]) + "," +
                            QString::number(newRange[1]) + "," +
                            QString::number(newRange[2]) + "," +
                            QString::number(newRange[3]) + "," +
                            QString::number(newRange[4]) + "," +
                            QString::number(newRange[5]) + "]";
    }
}
