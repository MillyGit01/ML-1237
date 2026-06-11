/********************************************************************
============================================================================
 Name        : QPlane3D.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 5/9/2016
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
#ifndef QPLANE3D_H
#define QPLANE3D_H

#include <QVector3D>
#include <QList>
#include <QMap>
#include "QLine3D.h"

/**
 * \ingroup smartmeasurementmeasurement
 * @brief The QPlane3D class Clase básica para la reconstrucción de un plano desde una nube de puntos utilizando un método de mínimos cuadrados.
 */
class QPlane3D
{
public:
    QPlane3D();
    QPlane3D(QVector3D pointIn, QVector3D normalIn);

    void SetPoint(QVector3D pointIn){this->point = pointIn;}
    void SetNormal(QVector3D normalIn){this->normal = normalIn;}
    QVector3D GetPoint() const {return this->point;}
    QVector3D GetNormal() const {return this->normal;}
    int FromPoints(QList<QVector3D>&, QVector3D &pointIO, QVector3D &normalIO, int iterations=1, qreal distancetimes=1.5);
    QMap<QString, QString> GetValidAlgorithms(){return this->validAlgorithms;}
    bool SetAlgorithm(QString algoIn);
    QVector3D ProjectPoint(QVector3D point) const;
    QList<QVector3D> ProjectPoints(QList<QVector3D> &points) const;
    QLine3D ProjectLine(QLine3D &line) const;
    QVector3D ProjectVector(QVector3D &vector) const;
    double DistanceToPoint(QVector3D point) const;
    double DistanceToPointSigned(QVector3D point) const;
    QList<double> DistanceToPoints(QList<QVector3D> const &points) const;
    QList<double> DistanceToPointsSigned(QList<QVector3D> const &points) const;
	QVector3D LineIntersection(QVector3D point, QVector3D dir);
	QList<QVector3D> GetClosePoints(const QList<QVector3D>& points, qreal maxDistance) const;
	private:
    int FitSVD(QList<QVector3D>&, QVector3D &pointIO, QVector3D &normalIO);
    int FitLSQ(QList<QVector3D>&, QVector3D &pointIO, QVector3D &normalIO);
    void FilterOutlayers(QList<QVector3D>&, qreal distancetimes);
private:
    QVector3D point;
    QVector3D normal;
    QMap<QString, QString> validAlgorithms;
    QString algorithm;
};

#endif // QPLANE3D_H
