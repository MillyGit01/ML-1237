/********************************************************************
============================================================================
 Name        : include/QLine3D.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 1/8/2016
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
#ifndef QLINE3D_H
#define QLINE3D_H

#include <QVector3D>
#include <QQuaternion>
#define ARMA_DONT_USE_WRAPPER
#include <armadillo>

/**
 * \ingroup smartmeasurementmeasurement
 * @brief Clase auxiliar para la representación de una línea en 3D. La línea está definida por 2 puntos, inicio y fin.
 *
 * Esta clase proporciona un conjunto de funcionalidades extra como el cálculo de la línea por mínimos cuadrados a partir de una nube
 * de puntos o el cálculo de un punto de la línea dado un valor de una de las coordenadas.
 * También puede obtenerse el punto de intersección de la recta con un plano y obtener la recta transformada con una rotación y una traslación.
 */
class QLine3D
{
public:
    QLine3D();
    QLine3D(QVector3D p0In, QVector3D p1In):p0(p0In), p1(p1In){this->dir = (p1-p0).normalized(); this->Nullify(false);}
    void SetP0(QVector3D p0In){p0 = p0In;this->dir = (p1-p0).normalized();}
    void SetP1(QVector3D p1In){p1 = p1In;this->dir = (p1-p0).normalized();}
    void SetDir(QVector3D dirIO){this->dir = dirIO; this->Nullify(false);}
    //void SetNormal(QVector3D normalIn){normal = normalIn;}
    QVector3D GetP0() const {return p0;}
    QVector3D GetP1() const {return p1;}
    QVector3D GetDir() const {return this->dir;}
    //QVector3D GetNormal(){return this->normal;}
    float GetLength() const {return p0.distanceToPoint(p1);}
    int FromPoints(QList<QVector3D> const&, QVector3D &point, QVector3D &dir);
    int FromPoints(QList<QVector3D>::const_iterator it1, QList<QVector3D>::const_iterator it2, QVector3D &media, QVector3D &dirIO);
	QLine3D GetRotatedTranslated(QQuaternion rot, QVector3D offset) const;
	QVector3D PlaneIntersection(QVector3D point, QVector3D normal);
    bool IsNull() const { return this->isNull;}
    void Nullify(bool isNullIn){this->isNull = isNullIn;}
    QVector3D GetPointFromX(double X);
    QVector3D GetPointFromY(double Y);
    QVector3D GetPointFromZ(double Z);
private:
    QVector3D p0, p1;
    QVector3D dir;
    bool isNull;
};

#endif // QLINE3D_H
