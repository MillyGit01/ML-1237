/********************************************************************
============================================================================
 Name        : QCircle3D.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 29/8/2016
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
#ifndef QCIRCLE3D_H
#define QCIRCLE3D_H

#include <QVector3D>
#include "CircleFittingAlgorithm.h"

//#define ARMA_DONT_USE_WRAPPER
//#include <armadillo>

/**
 * \ingroup smartmeasurementmeasurement
 * @brief The QCircle3D class Clase básica para la reconstrucción de un círculo en el espacio 3D desde una nube de puntos utilizando un método de mínimos cuadrados.
 * Opciones admitidas, en minúsculas:
 * - gauss: valor de la campana de gauss cuando se calculan los círculos incritos o circunscritos, puede tomar valores entre 0 y 1 correspondiendo
 * el 0 a la eliminación de todos los puntos, lo que devuelve un resultado de radio de 0 o 1 en el que se devuelve el resultado sin eliminar ningún punto.
 *
 * Las opcions están definidas en el archivo de definición de medidas como "options" de las entidades que finalmente utilicen esta clase. La entidad que llama a esta clase
 * debe pasar las opciones antes de realizar el cálculo llamando a FromPoints.
 */
class QCircle3D
{
public:
    QCircle3D(QString algorithm = "");
    QCircle3D(QVector3D centerIn,QVector3D normalIn, double radiusIn) : center(centerIn), normal(normalIn), radius(radiusIn) {}

    void SetRadius(double radiusIn){this->radius = radiusIn;}
    void SetDiameter(double diameterIn){this->radius = diameterIn/2;}
    void SetCenter(QVector3D centerIn){this->center = centerIn;}
    void SetNormal(QVector3D normalIn){this->normal = normalIn;}
    double GetRadius(){return this->radius;}
    double GetDiameter(){return this->radius*2.0;}
    QVector3D GetCenter(){return this->center;}
    QVector3D GetNormal(){return this->normal;}
    double GetSemiAxis1(){return this->semiAxis1;}
    double GetSemiAxis2(){return this->semiAxis2;}
    int FromPoints(QList<QVector3D>&, QVector3D &centerIO, QVector3D &normalIO, double &radiusIO, int iterations=1);
    QList<double> DistancesToPoints(QList<QVector3D> &ptos);
    void SetParams(QMap<QString, QString> paramsIn){this->fittingCircle.SetParams(paramsIn);}
private:
    void ConfigureDefaultAlgorithm();
    bool FilterFarPoints(QVector<double> &x, QVector<double> &y, const double &radius, const QVector2D &center);
private:
    QVector3D center;
    QVector3D normal;
    double radius;
    double semiAxis1, semiAxis2;
    CircleFittingAlgorithm fittingCircle;
};

#endif // QCIRCLE3D_H
