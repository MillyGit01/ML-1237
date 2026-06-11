/********************************************************************
============================================================================
 Name        : QEllipse3D.cpp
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
#include "QEllipse3D.h"
#include <QVector2D>
#include <QQuaternion>
#include <QtMath>
#include "Common.h"
#include "EllipseFit.h"

#include <opencv2/opencv.hpp>
#include <02-AuxFunctions/MathUtil.h>
#include <03-DSIplusUtil/AuxFn.h>

#include <03-DSIplusUtil/logmanager.h>
#include <04-Xml/procesaconfiguracionxml.h>

QEllipse3D::QEllipse3D(QString algorithm)
{

}

int QEllipse3D::FromPoints(QList<QVector3D>&points, QVector3D &centerIO, QVector3D &normalIO, qreal &semiAio, qreal &semiBio)
{
	if(points.length() < 3)
	{
		LogManager::factoryLogManager()->EscribirTexto(TR("Insufficient points to fit a circle").toStdString(), LogManager::log_warning, true);
		return MATCHING_NOT_ENOUGH_POINTS;
	}
	/// 1-CALCULAR ROTACIÓN DESDE LA NORMAL AL PLANO XY
	QQuaternion rot = QQuaternion::rotationTo(normalIO, QVector3D(0,0,1));
	/// 2-ROTAR TODOS LOS PUNTOS SEGÚN LA ROTACIÓN ANTERIOR
	int nPtos = points.count();
	QVector<double> x(nPtos); double *xt = x.data();
	QVector<double> y(nPtos); double *yt = y.data();
	for(QVector3D pto : points)
	{
		pto = rot.rotatedVector(pto);
		*xt = static_cast<double>(pto.x()); xt++;
		*yt = static_cast<double>(pto.y()); yt++;
	}
	EllipseFit e;
	e.Append(x,y);
	e.Calculate(EllipseFit::FIT_LINEAR_LEAST_SQUARES);
	elipse = e.GetEllipse();
	this->center.setX(e.GetCenterX());
	this->center.setY(e.GetCenterY());
	this->center.setZ(0);
	/// 4-DESHACER LA ROTACIÓN DEL CENTRO CALCULADO.
	this->center = rot.inverted().rotatedVector(this->center);
	///Actualizamos las variables de salida.
	this->normal = normalIO;
	centerIO = this->center;
	this->semiAxis1 = semiAio= e.GetSemiAxisLarge();
	this->semiAxis2 = semiBio =e.GetSemiAxisSmall();
	return NO_CALC_ERROR;
}

int QEllipse3D::FromPoints(QList<QVector3D>&points, QVector3D& center, qreal &semiAio, qreal &semiBio)
{
	int pointsCount = points.length();
	if(pointsCount < 3)
	{
		LogManager::factoryLogManager()->EscribirTexto(TR("Insufficient points to fit a circle").toStdString(), LogManager::log_warning, true);
		return MATCHING_NOT_ENOUGH_POINTS;
	}

	cv::Mat cvPoints(pointsCount,3,CV_64FC1);

	/// Puntos a cv::Mat
	for(int r = 0; r < pointsCount; r++)
	{
		double* data = cvPoints.ptr<double>(r);
		* data = points.at(r).x();
		*(data + 1) = points.at(r).y();
		*(data + 2) = points.at(r).z();
	}

	cv::Mat cvPointsTranspose;

	/// Punto medio de los datos
	cv::transpose(cvPoints,cvPointsTranspose);
	double xMedian = MeanD(cvPointsTranspose.ptr<double>(0),pointsCount);
	double yMedian = MeanD(cvPointsTranspose.ptr<double>(1),pointsCount);
	double zMedian = MeanD(cvPointsTranspose.ptr<double>(2),pointsCount);

	cv::Mat meanPoint(3,1,CV_64F);
	meanPoint.at<double>(0) = xMedian;
	meanPoint.at<double>(1) = yMedian;
	meanPoint.at<double>(2) = zMedian;

	/// Se llevan los puntos al punto medio
	cv::Mat cvPointsIn0 = cvPoints.clone();
	for(int r = 0; r < pointsCount; r++)
	{
		const double* in = cvPointsIn0.ptr<const double>(r);
		double* out = cvPointsIn0.ptr<double>(r);
		* out = *in - xMedian;
		*(out + 1) = *(in + 1) - yMedian;
		*(out + 2) = *(in + 2) - zMedian;
	}


	/// Se cálcula la rotación de los puntos.
	cv::Mat w, u, v;
	cv::SVDecomp(cvPointsIn0,w,u,v);

	/// Se llevan todos los puntos  al plano horizontal
	cv::Mat rotatedPoints = v * cvPointsIn0.t();

	// Se cargan los puntos en QVectors
	int nPtos = points.count();
	double* xInPtr = rotatedPoints.ptr<double>(0);
	double* yInPtr = rotatedPoints.ptr<double>(1);
	QVector<double> x(nPtos); double *xOutPtr = x.data();
	QVector<double> y(nPtos); double *yOutPtr = y.data();
	for(int p = 0; p < pointsCount; p++)
	{
		xOutPtr[p] = xInPtr[p];
		yOutPtr[p] = yInPtr[p];
	}

	// Se realiza el fit de la elipse
	EllipseFit e;
	e.Append(x,y);
	e.Calculate(EllipseFit::FIT_LINEAR_LEAST_SQUARES);
	elipse = e.GetEllipse();


	cv::Mat centerMat(4,1,CV_64F);
	centerMat.at<double>(0) = this->center.x();
	centerMat.at<double>(1) = this->center.y();
	centerMat.at<double>(2) = 0;
	centerMat.at<double>(3) = 1;

	cv::Mat transformMatrix;
	// Se lleva el centro al sistema de coordenadas inicial
	cv::invert(v,v);
	cv::hconcat(v,meanPoint,transformMatrix);
	cv::vconcat(transformMatrix,cv::Mat(1,4,CV_64F, { 0,0,0,1 }),transformMatrix);
	cv::Mat finalCenter = transformMatrix * centerMat;

	center.setX(finalCenter.at<double>(0));
	center.setY(finalCenter.at<double>(1));
	center.setZ(finalCenter.at<double>(2));


	this->center = center;
	this->semiAxis1 = semiAio= e.GetSemiAxisLarge();
	this->semiAxis2 = semiBio= e.GetSemiAxisSmall();

	return NO_CALC_ERROR;
}





