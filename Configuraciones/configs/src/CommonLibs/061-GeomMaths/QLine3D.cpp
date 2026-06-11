/********************************************************************
============================================================================
 Name        : General/QLine3D.cpp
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
#include "QLine3D.h"
#include "Common.h"
#include <QList>
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
#define ARMA_DONT_USE_WRAPPER
#include <armadillo>

QLine3D::QLine3D() :
    p0(QVector3D()), p1(QVector3D()), isNull(true)
{

}

/**
 * @brief QLine3D::FromPoints Se calcula el ajuste de una línea según el algoritmo(https://www.codefull.org/2015/06/3d-line-fitting/):
 * % Step 1: arrange points in a matrix format
 * points = [x0 y0 z0 ; x1 y1 z1 ; .... ; xn yn zn];
 *
 * % Step 2: find the mean of the points
 * avg = mean(points, 1);
 *
 * % Step 3: subtract the mean from all points
 * subtracted = bsxfun(minus, points, avg);
 *
 * % Step 4 : perform SVD
 * [~ ~ V] = svd(subtracted);
 *
 * % Step 5: find the direction vector (which is the top singular value)
 * direction = V(:, 1);
 *
 * % Optionally normalize the direction vector
 * direction = direction ./ direction (1);
 *
 * % Line is 'mean' and 'direction'
 * @param points
 * @param media
 * @param dirIO
 * @return
 */
int QLine3D::FromPoints(QList<QVector3D> const &points, QVector3D &media, QVector3D &dirIO)
{
    if(points.length() < 3)
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("Insufficient points to fit a line").toStdString(), LogManager::log_warning, true);
        return MATCHING_NOT_ENOUGH_POINTS;
    }
    return this->FromPoints(points.begin(), points.end(), media, dirIO);
}

/**
 * @brief QLine3D::FromPoints
 * @param it1
 * @param it2 Debe apuntar al elemento siguiente al último que se debe utilizar, es decir si es el último de la lista, este elemento debería apuntar a "end"
 * @param media
 * @param dirIO
 * @return
 */
int QLine3D::FromPoints(QList<QVector3D>::const_iterator it1, QList<QVector3D>::const_iterator it2, QVector3D &media, QVector3D &dirIO)
{
    media = QVector3D(0,0,0);
    QList<QVector3D>::const_iterator it1_orig = it1;
    arma::mat M(it2-it1, 3);
    double *c0 = M.colptr(0);
    double *c1 = M.colptr(1);
    double *c2 = M.colptr(2);
    while(it1 != it2)
    {
        media += (*it1);
        *c0 = it1->x();c0++;
        *c1 = it1->y();c1++;
        *c2 = it1->z();c2++;
        it1++;
    }
    media /= M.n_rows;

    arma::mat Vm = arma::mat(1,3);
    Vm(0,0) = media.x(); Vm(0,1)=media.y(); Vm(0,2)=media.z();
    M.each_row() -= Vm;
    arma::mat U;
    arma::vec s;
    arma::mat V;
    //if(!arma::svd_econ(U,s,V,M))
    if(!arma::svd(U,s,V,M))
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("Line fitting, singular value decomposition failed").toStdString(), LogManager::log_warning, true);
        media = QVector3D(0,0,0);
        dirIO = QVector3D(0,0,0);
        return MATCHING_DATA_BAD_FORMED;
    }
    //std::cout << M << std::endl;
    //std::cout << V << std::endl;
    this->dir = QVector3D(V(0,0), V(1,0), V(2,0)).normalized();
    if(fabs(this->dir.x()) > 0.001)
    {
        this->p0 = QVector3D(it1_orig->x(), it1_orig->y(), (it1_orig->x()-media.x())*this->dir.z()/this->dir.x()+media.z());
        this->p1 = QVector3D((it2-1)->x(), (it2-1)->y(), ((it2-1)->x()-media.x())*this->dir.z()/this->dir.x()+media.z());
    }
    else if(fabs(this->dir.y()) > 0.001)
    {
        this->p0 = QVector3D(it1_orig->x(), it1_orig->y(), (it1_orig->y()-media.y())*this->dir.z()/this->dir.y()+media.z());
        this->p1 = QVector3D((it2-1)->x(), (it2-1)->y(), ((it2-1)->y()-media.y())*this->dir.z()/this->dir.y()+media.z());
    }else
    {
        this->p0 = QVector3D(media.x(), media.y(), it1_orig->z());
        this->p1 = QVector3D(media.x(), media.y(), (it2-1)->z());
    }
    dirIO = this->dir;
    this->Nullify(false);
    return NO_CALC_ERROR;
}

/**
 * @brief QLine3D::GetRotatedTranslated Genera una línea en el espacio 3D rotada y traladada según los parámetros pasados. Si no es necesario hacer una rotación se puede pasar el cuaternión
 * identidad que se genera utilizando el constructor vacío de la clase QQuaternion
 * @param rot Quaternión que representa una rotación en el espacio 3D según un determinado eje y un determinado ángulo.
 * @param offset Desplazamiento aplicado después de la rotación.
 * @return
 */
QLine3D QLine3D::GetRotatedTranslated(QQuaternion rot, QVector3D offset) const
{
    QLine3D ret;
    ret.SetDir((rot.rotatedVector(this->dir)).normalized());
    ret.SetP0(rot.rotatedVector(this->p0)+offset);
    ret.SetP1(rot.rotatedVector(this->p1)+offset);
    return ret;
}

/**
 * @brief QLine3D::LineIntersection Calcula la intersección de una línea con el plano y devuelve el punto de intersección.
 * @param point
 * @param normal
 * @return
 */
QVector3D QLine3D::PlaneIntersection(QVector3D point, QVector3D normal)
{
    QVector3D intersection;
    normal.normalize();
    //Los parámetros del plano son: A.x+B.y+C.z+D=0 con (A,B,C) como vector normal del plano.
    //Calculamos D
    double D = -(normal.x()*point.x() + normal.y()*point.y() + normal.z()*point.z());
    //Para la recta tenemos: (a,b,c)+(Va, Vb, Vc)*t=punto por tanto podemos sustituir cada una de las coordenadas en la ecuación del plano y calcular el valor de "t" par el
    //que se produce la intersección.
    //La ecuación sustituida queda como: A*(a+Va.t)+B*(b+Vb.t)+C(c+Vc.t)+D=0
    //Despejando "t": t=-(D+A.a+B.b+C.c)/(A.Va+B.Vb+C.Vc);
    double t = -(D + normal.x()*this->p0.x() + normal.y()*this->p0.y() + normal.z()*this->p0.z())/(normal.x()*this->dir.x() + normal.y()*this->dir.y() + normal.z()*this->dir.z());
    intersection.setX(this->p0.x() + this->dir.x()*t);
    intersection.setY(this->p0.y() + this->dir.y()*t);
    intersection.setZ(this->p0.z() + this->dir.z()*t);
    return intersection;
}

QVector3D QLine3D::GetPointFromX(double X)
{
    double t = (X-this->p0.x())/this->dir.x();
    QVector3D pto;
    pto.setX(X);
    pto.setY(this->p0.y() + t*this->dir.y());
    pto.setZ(this->p0.z() + t*this->dir.z());
    return pto;
}

QVector3D QLine3D::GetPointFromY(double Y)
{
    double t = (Y-this->p0.y())/this->dir.y();
    QVector3D pto;
    pto.setX(this->p0.x() + t*this->dir.x());
    pto.setY(Y);
    pto.setZ(this->p0.z() + t*this->dir.z());
    return pto;
}

QVector3D QLine3D::GetPointFromZ(double Z)
{
    double t = (Z-this->p0.z())/this->dir.z();
    QVector3D pto;
    pto.setX(this->p0.x() + t*this->dir.x());
    pto.setY(this->p0.y() + t*this->dir.y());
    pto.setZ(Z);
    return pto;
}
