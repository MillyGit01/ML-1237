/********************************************************************
============================================================================
 Name        : QPlane3D.cpp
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
#include "QPlane3D.h"
#include "QLine3D.h"
#include "Common.h"
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
#include <04-Xml/procesaconfiguracionxml.h>

#define ARMA_DONT_USE_WRAPPER
#include <armadillo>

QPlane3D::QPlane3D()
{
    QString algorithm;
    this->validAlgorithms.insert("DirectSVD","Direct calculation using svd. This is slow for large points set");
    this->validAlgorithms.insert("LSQ", "Least squares algorithm.");
  //  CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("PlaneMatchingAlgorithm#CalculationParameters#Configuration", &algorithm);
    if(algorithm.length())
        this->SetAlgorithm(algorithm);
}

QPlane3D::QPlane3D(QVector3D pointIn, QVector3D normalIn)
{
    this->point = pointIn;
    this->normal = normalIn.normalized();
}

bool QPlane3D::SetAlgorithm(QString algoIn)
{
    if(!this->validAlgorithms.contains(algoIn))
    {
        LogManager::factoryLogManager()->EscribirTexto((TR("Plane fitting algorithm invalid")+DOSPTOS_COMILLAS_INICIO+algoIn+COMILLAS_FIN).toStdString(), LogManager::log_warning, true);
        return false;
    }
    this->algorithm = algoIn;
    return true;
}

/**
 * @brief QPlane3D::FromPoints Calcula el plano que se ajusta al conjunto de puntos pasado como parámetro. Se pueden realizar n iteraciones de forma recursiva para eliminar
 * outlayers considerando estos como los que están más lejos de "distancetimes" veces la distancia media
 * @param pointsIn Puntos de entrada para realizar el cálculo y sobre este mismo vector se devuelve los puntos realmente utilizados.
 * @param pointIO
 * @param normalIO
 * @param iterations número de iteraciones, en cada una se eliminan los puntos que están a una distancia mayor de "distancetimes" veces la media, de esta forma se eliminan los outlayers.
 * @param distancetimes número de veces la media que se utilizará para eliminar puntos para el cálculo en la siguiente iteración.
 * @return
 */
int QPlane3D::FromPoints(QList<QVector3D> &pointsIn, QVector3D &pointIO, QVector3D &normalIO, int iterations, qreal distancetimes)
{
    int iteracion = 0;
    int ret = SIN_ERROR;
    if(this->algorithm.length() == 0)
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("Invalid plane fitting algorithm").toStdString(), LogManager::log_warning, true);
        return MATCHING_INVALID_ALGORITHM;
    }
    QVector3D normalInput = normalIO;
    int cuentaPointsIn = pointsIn.count();
    while(iteracion < iterations){
        if(pointsIn.length() < 3)
        {
            LogManager::factoryLogManager()->EscribirTexto(TR("Insufficient points to fit a plane").toStdString(), LogManager::log_warning, true);
            return MATCHING_NOT_ENOUGH_POINTS;
        }
        if(this->algorithm.compare("DirectSVD", Qt::CaseInsensitive) == 0)
            ret = this->FitSVD(pointsIn, pointIO, normalIO);
        else if(this->algorithm.compare("LSQ", Qt::CaseInsensitive) == 0)
            ret = this->FitLSQ(pointsIn, pointIO, normalIO);
        if(ret != NO_CALC_ERROR)
            break;
        iteracion++;
        if(iteracion < iterations)
        {
            ///INI JMJ 2018-04-10
            if(!normalInput.isNull() && fabs(QVector3D::dotProduct(normalIO, normalInput)) < 0.995) //Si está muy torcida la normal quiere decir que está tomado muchos puntos que no son.
                this->normal = normalInput;
            ///FIN JMJ 2018-04-10
            this->FilterOutlayers(pointsIn, distancetimes);
            if(pointsIn.count() < cuentaPointsIn*0.5)   //Si cae mucho el número de puntos dejamos de iterar.
                iteracion = iterations;
        }
    }
    this->point = pointIO;
    this->normal = normalIO;
    return ret;
}

/**
 * @brief QPlane3D::FilterOutlayers Filtro de outlayers, elimina los puntos del array que están a una distancis superior a distancetimes veces la distancia media de los puntos
 * al plano.
 * @param points
 * @param distancetimes
 */
void QPlane3D::FilterOutlayers(QList<QVector3D> &points, qreal distancetimes)
{
    double distancia = 0.0;
    QList<double> distancias = this->DistanceToPoints(points);
    int nPtos = points.count();
    for(int k = 0; k < nPtos; k++)
    {
        distancia += distancias[k];
    }
    distancia /= nPtos;
    distancia *= distancetimes;
    for(int k = nPtos-1; k >= 0;k--)
    {
        if(distancia < distancias[k])
            points.removeAt(k);
    }
}

/**
 * @brief QPlane3D::GetClosePoints Devuelve los puntos que cercanos al plano en base a la distancia dada.
 * @param points
 * @param maxDistance
 */
QList<QVector3D> QPlane3D::GetClosePoints(const QList<QVector3D> &points, qreal maxDistance) const
{
	QList<QVector3D> out;
	out.reserve(points.count());
	for(QVector3D point : points)
	{
		if(this->DistanceToPoint(point) <= maxDistance)
			out << point;
	}
	return out;
}


int QPlane3D::FitLSQ(QList<QVector3D> &points, QVector3D &pointIO, QVector3D &normalIO)
{
    int nPoints = points.length();
    pointIO = QVector3D(0,0,0);
    for(QVector3D point : points)
    {
        pointIO += point;
    }
    pointIO /= nPoints;
    double xx = 0.0;
    double xy = 0.0;
    double xz = 0.0;
    double yy = 0.0;
    double yz = 0.0;
    double zz = 0.0;
    for(QVector3D point : points)
    {
        point -= pointIO;
        xx += point.x()*point.x();
        xy += point.x()*point.y();
        xz += point.x()*point.z();
        yy += point.y()*point.y();
        yz += point.y()*point.z();
        zz += point.z()*point.z();
    }
    double det_x = yy*zz - yz*yz;
    double det_y = xx*zz - xz*xz;
    double det_z = xx*yy - xy*xy;
    double det_max = det_x;
    if(det_y > det_max)
        det_max = det_y;
    if(det_z > det_max)
        det_max = det_z;
    if(det_max < 0.0)
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("Points doesn't fit a plane").toStdString(), LogManager::log_warning, true);
        return MATCHING_DATA_BAD_FORMED;
    }
    if(det_max == det_x)
        normalIO = QVector3D(1.0, (xz*yz - xy*zz)/det_x, (xy*yz - xz*yy)/det_x).normalized();
    else if(det_max == det_y)
        normalIO = QVector3D((yz*xz - xy*zz)/det_y, 1.0, (xy*xz - yz*xx)/det_y).normalized();
    else
        normalIO = QVector3D((yz*xy - xz*yy)/det_z, (xz*xy - yz*xx)/det_z, 1.0).normalized();
    this->normal = normalIO;
    this->point = pointIO;
    return NO_CALC_ERROR;
}

int QPlane3D::FitSVD(QList<QVector3D> &points, QVector3D &pointIO, QVector3D &normalIO)
{
    int nPoints = points.length();
    arma::mat M(nPoints, 3);
    double *c0 = M.colptr(0);
    double *c1 = M.colptr(1);
    double *c2 = M.colptr(2);
    for(QVector3D point : points)
    {
        pointIO += point;
        *c0 = point.x();c0++;
        *c1 = point.y();c1++;
        *c2 = point.z();c2++;
    }
    pointIO /= nPoints;
    arma::mat Vm = arma::mat(1,3);
    Vm(0,0) = pointIO.x(); Vm(0,1)=pointIO.y(); Vm(0,2)=pointIO.z();
    M.each_row() -= Vm;
    arma::mat U;
    arma::vec s;
    arma::mat V;
    arma::svd_econ(U,s,V,M);
    //std::cout << M << std::endl;
    //std::cout << V << std::endl;
    normalIO = QVector3D(V(0,2), V(1,2), V(2,2)).normalized();
    this->normal = normalIO;
    this->point = pointIO;
    return NO_CALC_ERROR;
}

/**
 * @brief QPlane3D::ProjectPoint Calcula la proyección de un punto sobre el plano, para ello se traza la recta que es normal al plano y que pasa por el punto y se calcula la
 * intersección de esa recta con el plano. El punto de intersección es la proyección del punto.
 * @param pointIn
 * @return
 */
QVector3D QPlane3D::ProjectPoint(QVector3D pointIn) const
{
    QVector3D projected;
//    QLine3D linea;
//    linea.SetDir(this->normal);
//    linea.SetP0(pointIn);

    double w = -(this->normal.x()*this->point.x() + this->normal.y()*this->point.y() + this->normal.z()*this->point.z());
    qreal t = -(w + this->normal.x()*pointIn.x() + this->normal.y()*pointIn.y() + this->normal.z()*pointIn.z())/(this->normal.x()*this->normal.x() + this->normal.y()*this->normal.y() + this->normal.z()*this->normal.z());

    projected = pointIn + this->normal*t;
    return projected;
}

QList<QVector3D> QPlane3D::ProjectPoints(QList<QVector3D> &points) const
{
    QList<QVector3D> salida;
    salida.reserve(points.count());
    for(QVector3D point : points)
        salida << this->ProjectPoint(point);
    return salida;
}

/**
 * @brief QPlane3D::DistanceToPoint calcula la distancia absoluta entre el punto pasado como parámetro y el plano.
 * @param point
 * @return
 */
double QPlane3D::DistanceToPoint(QVector3D point) const
{
    return qAbs(point.distanceToPlane(this->point, this->normal));
}

double QPlane3D::DistanceToPointSigned(QVector3D point) const
{
    return point.distanceToPlane(this->point, this->normal);
}


QList<double> QPlane3D::DistanceToPoints(QList<QVector3D> const &points) const
{
    QList<double> distancias;
    distancias.reserve(points.count());
    for(QVector3D point : points)
        distancias << this->DistanceToPoint(point);
    return distancias;
}

QList<double> QPlane3D::DistanceToPointsSigned(const QList<QVector3D> &points) const
{
    QList<double> distancias;
    distancias.reserve(points.count());
    for(QVector3D point : points)
        distancias << this->DistanceToPointSigned(point);
    return distancias;
}

QLine3D QPlane3D::ProjectLine(QLine3D &line) const
{
    QVector3D p1 = this->ProjectPoint(line.GetP0());
    QVector3D p2 = this->ProjectPoint(line.GetP1());

    return QLine3D(p1, p2);
}

QVector3D QPlane3D::ProjectVector(QVector3D &vector) const
{
    QVector3D p1 = this->point;
    QVector3D p2 = this->ProjectPoint(this->point + vector);

    return (p2 - p1);
}

/**
 * @brief QPlane3D::LineIntersection Calcula la intersección de una línea con el plano y devuelve el punto de intersección.
 * @param point
 * @param dir
 * @return
 */
QVector3D QPlane3D::LineIntersection(QVector3D point, QVector3D dir)
{
    QVector3D intersection;
    dir.normalize();
    //Los parámetros del plano son: A.x+B.y+C.z+D=0 con (A,B,C) como vector normal del plano.
    //Calculamos D
    double D = -(this->normal.x()*this->point.x() + this->normal.y()*this->point.y() + this->normal.z()*this->point.z());
    //Para la recta tenemos: (a,b,c)+(Va, Vb, Vc)*t=punto por tanto podemos sustituir cada una de las coordenadas en la ecuación del plano y calcular el valor de "t" par el
    //que se produce la intersección.
    //La ecuación sustituida queda como: A*(a+Va.t)+B*(b+Vb.t)+C(c+Vc.t)+D=0
    //Despejando "t": t=-(D+A.a+B.b+C.c)/(A.Va+B.Vb+C.Vc);
    double t = -(D + this->normal.x()*point.x() + this->normal.y()*point.y() + this->normal.z()*point.z())/(this->normal.x()*dir.x() + this->normal.y()*dir.y() + this->normal.z()*dir.z());
    intersection.setX(point.x() + dir.x()*t);
    intersection.setY(point.y() + dir.y()*t);
    intersection.setZ(point.z() + dir.z()*t);
    return intersection;
}
