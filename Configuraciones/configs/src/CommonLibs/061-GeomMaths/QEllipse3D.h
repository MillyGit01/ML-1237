/********************************************************************
============================================================================
 Name        : QEllipse3D.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 22/01/2019
 Copyright   : 2019 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2019, DSI+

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
#ifndef QELLIPSE3D_H
#define QELLIPSE3D_H

#include <QVector3D>
#include <QVector2D>
#include <QString>
#include <QList>
#include <QVector>
#include "EllipseFit.h"

/**
 * \ingroup smartmeasurementmeasurement
 * @brief The QEllipse3D class Clase para la reconstrucción de una elipse en el espacio 3D a partir de una nube de puntos utilizando el método de mínimos cuadrados.
 */
class QEllipse3D
{
	public:
		QEllipse3D(QString algorithm = "");
		QEllipse3D(QVector3D centerIn,QVector3D normalIn, qreal semiAxis1In, qreal semiAxis2In) : center(centerIn), normal(normalIn), semiAxis1(semiAxis1In), semiAxis2(semiAxis2In) {}

		void SetCenter(const QVector3D centerIn){this->center = centerIn;}
		void SetNormal(const QVector3D normalIn){this->normal = normalIn;}
		void SetSemiAxis1(const qreal semiAxis1In){this->semiAxis1 = semiAxis1In;}
		void SetSemiAxis2(const qreal semiAxis2In){this->semiAxis2 = semiAxis2In;}
		QVector3D GetCenter(){return this->center;}
		QVector3D GetNormal(){return this->normal;}
		double GetSemiAxis1(){return this->semiAxis1;}
		double GetSemiAxis2(){return this->semiAxis2;}
		int FromPoints(QList<QVector3D>&, QVector3D &centerIO, QVector3D &normalIO, qreal &semiAio, qreal &semiBio);
		int FromPoints(QList<QVector3D>& points, QVector3D& center, qreal& semiAio, qreal& semiBio);
		QList<double> DistancesToPoints(QList<QVector3D> &ptos);
		Ellipse GetFittedEllipse() const {return this->elipse;}
	private:
		bool FilterFarPoints(QVector<double> &x, QVector<double> &y, const double &radius, const QVector2D &center);
	private:
		QVector3D center;
		QVector3D normal;
		double semiAxis1, semiAxis2;
		Ellipse elipse;
};

#endif // QELLIPSE3D_H
