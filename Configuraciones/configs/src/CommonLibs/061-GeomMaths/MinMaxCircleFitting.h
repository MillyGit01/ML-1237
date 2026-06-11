/********************************************************************
============================================================================
 Name        : include/maths/MinMaxCircleFitting.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 2018-03-25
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
#ifndef MINMAXCIRCLEFITTING_H
#define MINMAXCIRCLEFITTING_H

#include "QCircle3D.h"
#include "QPlane3D.h"
#include <QVector2D>
#include <QList>
#include <02-AuxFunctions/Nrutil.h>


/**
 * \ingroup smartmeasurementmeasurement
 * @brief The MinMaxCircleFitting class Se utiliza el algoritmo según la página https://doc.cgal.org/latest/Bounding_volumes/index.html
 */
class MinMaxCircleFitting
{
public:
    MinMaxCircleFitting();
    static int CirculoCircunscrito(QVector<realValueNrUtil> &x, QVector<realValueNrUtil> &y, QVector2D &centerIO, double &radiusIO);
    static int CirculoInscrito(QVector<realValueNrUtil> &x, QVector<realValueNrUtil> &y, QVector2D &centerIO, double &radiusIO);
};

#endif // MINMAXCIRCLEFITTING_H
