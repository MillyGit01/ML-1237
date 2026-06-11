/********************************************************************
============================================================================
 Name        : QCircle3D.cpp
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
#include "QCircle3D.h"
#include "QPlane3D.h"
#include <QList>
#include <QFile>
#include <QVector2D>
#include <QQuaternion>
#include <QtMath>
#include "Common.h"
#include <02-AuxFunctions/MathUtil.h>
#include <03-DSIplusUtil/AuxFn.h>

#include <03-DSIplusUtil/logmanager.h>
#include <04-Xml/procesaconfiguracionxml.h>

/**
 * @brief QCircle3D::QCircle3D Constructor del calculador de círculos. Si el nombre del algoritmo está vacío configura el procesador con el valor indicado en el archivo de configuración.
 * @param algorithm
 */
QCircle3D::QCircle3D(QString algorithm)
{
    if(algorithm.length())
        this->fittingCircle.SetAlgorithm(algorithm);
    else
        this->ConfigureDefaultAlgorithm();
}

/**
 * @brief QCircle3D::ConfigureDefaultAlgorithm Configura el algoritmo utilizando el nombre de algoritmo indicado en el archivo de configuración.
 */
void QCircle3D::ConfigureDefaultAlgorithm()
{
    QString algorithm;
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("CircleMatchingAlgorithm#CalculationParameters#Configuration", &algorithm);
    this->fittingCircle.SetAlgorithm(algorithm);
}

/**
 * @brief QCircle3D::FromPoints Proyección de los puntos según el algoritmo http://www.professorglobal.cbpf.br/mediawiki/images/c/c3/FittingCircles.pdf
 * Los puntos deben estar proyectados sobre un plano con normal igual a normalIO. El círculo puede estar en el espacio 3D. Los puntos se rotarán para ponerlos sobre el plano XY en otro sistema de coordenadas.
 * Al finalizar, el centro calculado se rota inversamente para llevarlo al plano original de los datos.
 * @param points
 * @param centerIO
 * @param normalIO normal del plano contenedor de los puntos, es necesario especificar el valor correcto ya que los datos se rotan para ponerlos sobre el plano XY para aplicacar el algoritmo de ajuste.
 * @param radiusIO
 * @param iterations
 * @return
 */
int QCircle3D::FromPoints(QList<QVector3D> &points, QVector3D &centerIO, QVector3D &normalIO, double &radiusIO, int iterations)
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
    CircleData circle;
    QVector2D cen = QVector2D(static_cast<float>(MeanD(x.data(), x.count())), static_cast<float>(MeanD(y.data(), y.count())));
    //if(!this->FilterFarPoints(R, this->radius, QVector2D(circle.cX, circle.cY)))
    this->FilterFarPoints(x, y, 0.0, cen);  //Hacemos un filtro de outlayers a ciegas.
    for(int it = 0; it < iterations;)
    {
        /// 3-CALCULAR EL CÍRCULO CON LOS PUNTOS ROTADOS
        circle = this->fittingCircle.CircleFit(x.data(), y.data(), points.length());
        if(it < iterations)
        {
            //cen = QVector2D(circle.cX, circle.cY);
            cen = QVector2D(static_cast<float>(MeanD(x.data(), x.count())), static_cast<float>(MeanD(y.data(), y.count())));
            if(!this->FilterFarPoints(x, y, circle.radius, cen))
            {
                it = iterations;
                continue;
            }
        }
        it++;
    }
    this->center.setX(static_cast<float>(circle.cX));
    this->center.setY(static_cast<float>(circle.cY));
    this->center.setZ(0);
    /// 4-DESHACER LA ROTACIÓN DEL CENTRO CALCULADO.
    this->center = rot.inverted().rotatedVector(this->center);
    this->radius = circle.radius;
    ///Actualizamos las variables de salida.
    this->normal = normalIO;
    centerIO = this->center;
    radiusIO = this->radius;
    return NO_CALC_ERROR;
}

/**
 * @brief QCircle3D::FilterFarPoints
 * @param x
 * @param y
 * @param radius
 * @param center
 * @return
 */
bool QCircle3D::FilterFarPoints(QVector<double> &x, QVector<double> &y, const double &radius, const QVector2D &center)
{
    if(x.count() != y.count())
        return false;
    QVector<double> absError(x.count());
    double *xt = x.data();
    double *yt = y.data();
    double mean = 0;
    double max = 0.0;
    double tmp;
    ///Calculamos el valor absoluto del error, la media y el valor máximo
    double xc = static_cast<double>(center.x());
    double yc = static_cast<double>(center.y());
    int npuntos = x.count();
    for(int k = 0; k < npuntos; k++, ++xt, ++yt)
    {
        tmp = qAbs(DISTANCE2POINT(*xt, xc, *yt, yc)-radius);
        absError[k] = tmp;
        mean += tmp;
        if(max < tmp) max=tmp;
    }
    mean /= npuntos;
    ///Eliminamos los elementos que están más alejados.
    /// DETERMINAR EL CRITERIO DE ELIMINACIÓN.
    if(max < 0.2)   //No hay mucho ruido. Este valor debería ser parametrizable
        return false;
    double std = StdDevD(absError.data(), npuntos);
    double umbral = mean + 2*std;
    printf("Error medio: %f, Std error: %f, Error máximo: %f, Umbral, %f\n", mean, std, max, umbral);fflush(nullptr);
    double *absErrorP = absError.data() + npuntos - 1;
    for(int k = npuntos-1; k >= 0; --k, --absErrorP)
    {
        if((*absErrorP) > umbral)
        {
            x.remove(k);
            y.remove(k);
        }
    }
    return true;
}

QList<double> QCircle3D::DistancesToPoints(QList<QVector3D> &ptos)
{
    QList<double> distancias;
    QPlane3D plano(this->center, this->normal);
    QList<QVector3D> projectedPoints = plano.ProjectPoints(ptos);
    QList<double> distanciasNormales = plano.DistanceToPoints(ptos);
    for(int k = 0; k < ptos.count(); k++)
    {
        qreal x = static_cast<qreal>(projectedPoints.at(k).distanceToPoint(this->center))-this->radius;
        qreal y = distanciasNormales.at(k);
        distancias << qSqrt(x*x + y*y);
    }
    return distancias;
}
