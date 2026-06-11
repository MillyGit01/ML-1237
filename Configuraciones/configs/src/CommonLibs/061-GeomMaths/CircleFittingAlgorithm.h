/********************************************************************
============================================================================
 Name        : CircleFittingAlgorithm.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 30/8/2016
 Copyright   : 2016 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2016, DSI+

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
#ifndef CIRCLEFITTINGALGORITHM_H
#define CIRCLEFITTINGALGORITHM_H

//#include "maths/mystuff.h"
//#include "maths/data.h"
//#include "maths/circle.h"
//#include "maths/Utilities.h"
#include <QString>
#include <QMap>

/**
 * \ingroup smartmeasurementmeasurement
 * @brief The CircleData struct
 */
struct CircleData
{
    double cX, cY, radius, err;
};

/**
 * \ingroup smartmeasurementmeasurement
 * @brief The CircleFittingAlgorithm class Gestión del cálculo de círculos con diferentes tipos del algoritmos, permite obtener el listado de algoritmos y seleccionarlo para hacer los cálculos.
 */
class CircleFittingAlgorithm
{
public:
    CircleFittingAlgorithm();

    QMap<QString, QString> GetValidAlgorithms(){return this->validAlgorithms;}
    bool SetAlgorithm(QString algoIn);
    void SetParams(QMap<QString, QString> paramsIn){this->params = paramsIn;}
    CircleData CircleFit(double *X, double *Y, int nData, qreal lambda = 0.001);
private:
    QMap<QString, QString> validAlgorithms;
    QString algorithm = "Taubin";
    QMap<QString, QString> params;
};

#endif // CIRCLEFITTINGALGORITHM_H
