/********************************************************************
============================================================================
 Name        : Maths/CustomFilters.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 25-7-2017
 Copyright   : 2017 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2017, DSI+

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
#include "CustomFilters.h"
#include "QLine3D.h"
#include "QCircle3D.h"
#include "QPlane3D.h"
#include <QtMath>
#include <QtGlobal>
#include <QVector>

#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
#include "CoordinatesTransform.h"

#define RAD2DEGREE(a) (a*180.0/M_PI)
#define DEGREE2RAD(a) (a*M_PI/180.0)

/**
 * @brief CustomFilters::PointsToLineMaxStd Este filtro parte del punto central de la lista y avanza según el incremento indicado hasta que la desviación estándar de los puntos
 * ajustados a una recta es mayor que la que se indica en el parámetro. Se supone que el centro de la lista de datos es un punto bueno que debe pertenecer a la recta.
 * @param data
 * @param maxStd
 * @param inc
 * @return
 */
QList<QVector3D> CustomFilters::PointsToLineMaxStd(const QList<QVector3D> &data, double maxStd, float inc)
{
    QList<QVector3D> out;
    if(data.count() < 2)
        return out;
    QList<QVector3D>::const_iterator itC = data.begin() + data.count()/2;
    QList<QVector3D>::const_iterator it1 = itC;
    QList<QVector3D>::const_iterator it2 = itC;
    QList<QVector3D>::const_iterator it1p, it2p;
    bool blockleft = false; //Indica si se debe ignorar la exploración por la izquierda, hacia abajo, porque hace que el std se dispare.
    bool blockright = false; //Indica si se debe ignorar la exploración por la derecha, hacia arriba, porque hace que el std se dispare.
    while(!blockleft || !blockright)
    {
        if(!blockleft)
        {
            it1p = it1;
            it1 = CustomFilters::FindPointAtDistance(it1, data.begin(), -inc);
            if(it1 == data.begin())
                blockleft = true;
        }
        if(!blockright)
        {
            it2p = it2;
            it2 = CustomFilters::FindPointAtDistance(it2, data.end()-1, inc);
            if(it2 == data.end()-1)
                blockright = true;
        }
//        if(blockleft || blockright)   ///TODO ESTO HACE QUE NO SE VUELVA A BUSCAR MAS PUNTOS.
//            continue;
        double std = CustomFilters::CalculateStdLine(it1, it2);
        if(std > maxStd)
        {
            double std1 = CustomFilters::CalculateStdLine(it1p, it2);
            double std2 = CustomFilters::CalculateStdLine(it1, it2p);
            if(std1 > maxStd && std2 > maxStd)
            {
                it1 = it1p;
                it2 = it2p;
                blockleft = true;
                blockright = true;
                continue;
            }
            if(std1 < std2 && std1 < maxStd)
            {
                it2 = it2p;
                blockright = true;
            }
            if(std1 > std2 && std2 < maxStd)
            {
                it1 = it1p;
                blockleft = true;
            }
        }
    }
    out.reserve(it2 - it1 + 1);
    while(it1 <= it2)
    {
        out << (*it1);
        it1++;
    }
    return out;
}

/**
 * @brief CustomFilters::PointsToArcMaxStd Dado un conjunto de puntos, se calcula el círculo que los ajusta y el error de cada punto al círculo calculado. Si alguno
 * tiene una distancia mayor que maxStd se elimina y se vuelve a calcular el círculo iterativamente hasta que no se elimina ningún punto.
 * @param ptos
 * @param maxStd
 * @param normal
 * @return
 */
QList<QVector3D> CustomFilters::PointsToArcMaxStd(const QList<QVector3D> &ptos, double maxStd, QVector3D normal)
{
    ///TODO ESTO NO FUNCIONA. SE DEBERIA DE LLAMAR ANTES DE CALCULAR EL ARCO O CIRCULO.
    QList<QVector3D> out = ptos;
    bool continuar = true;
    QVector3D center;
    double radio;
    QPlane3D plano(QVector3D(), normal);
    while(continuar)
    {
        QCircle3D circulo;
        QVector3D nn = normal;
        circulo.FromPoints(out, center, nn, radio);
        continuar = false;
        int cuenta = 0;
        for(QVector3D pto : out)
        {
            pto = plano.ProjectPoint(pto);
            double tmp = qAbs(static_cast<double>(center.distanceToPoint(pto)) - radio);
            if(tmp > maxStd)    //En vez de calcular así, calcular la std de los puntos y si es superior al stdMax eliminar el más alejado. Repetir iterativamente.
            {
                out.removeAt(cuenta);
                continuar = true;
                break;
            }
            cuenta++;
        }
    }
    printf("Puntos válidos: %d\n", out.count());fflush(nullptr);
    return out;
}

/**
 * @brief CustomFilters::CalculateStdLine Dato un conjunto de puntos calcula la recta que los ajusta, en 3D y devuelve el valor de la desviación estándar de los puntos
 * respecto de la recta ajustada.
 * @param it1
 * @param it2
 * @return
 */
double CustomFilters::CalculateStdLine(QList<QVector3D>::const_iterator it1, QList<QVector3D>::const_iterator it2)
{
    QLine3D linea;
    QVector3D pointIO, dirIO;
    linea.FromPoints(it1, it2, pointIO, dirIO);
    qreal mean = 0.0;
    QList<QVector3D>::const_iterator it1t = it1;
    QVector<qreal> distancias;
    distancias.reserve(it2-it1);
    while(it1t <= it2)
    {
        qreal distance = (*it1t).distanceToLine(pointIO, dirIO);
        distancias.append(distance);
        mean += distance;
        it1t++;
    }
    mean /= distancias.count();
    qreal sumcuad = 0;
    for(qreal distance : distancias)
    {
        sumcuad += qPow(distance-mean, 2);
    }
    return qSqrt(sumcuad/distancias.count());
}

/**
 * @brief QEdgeDetector::BlobFilter Realiza una agrupación de puntos que están a una distancia menor que gapMaximo, una vez obtenidos los blobs, se busca el de mayor tamaño que será
 * el correspondiente a la zona de mayor utilidad del perfil. En general esto eliminará los arranques y paradas que suelen presentar datos con más ruido y variaciones bruscas de pendiente.
 * @param scan
 * @param gapMaximo
 * @return
 */
QList<QVector3D> CustomFilters::BlobFilter(QList<QVector3D> const &scan, float gapMaximo)
{
    QList<QPoint> blobs;
    QPoint blob;
    blob.setX(0);
    //Cálculo de los blobs
    int nPtos = scan.count();
    for(int count = 0; count < nPtos-1; count++)
    {
        if(scan[count].distanceToPoint(scan[count+1]) > static_cast<qreal>(gapMaximo))
        {
            blob.setY(count);
            blobs << blob;
            blob.setX(count+1);
        }
    }
    blob.setY(nPtos-1);
    blobs << blob;
    //Si solo hay un blob quiere decir que el escaneo es perfecto, sin agujeros.
    if(blobs.count() == 1)
        return scan;
    //Buscamos el blob más grande
    int blob_bueno = 0;
    ///TODO debería tenerse en cuenta que si el blob final resultante es pequeño, quizá sería necesario añadir blobs adyacentes.
    for(int k = 0; k < blobs.count(); k++)
    {
        if((blobs[k].y()-blobs[k].x()) > (blobs[blob_bueno].y()-blobs[blob_bueno].x()))
            blob_bueno = k;
    }
    return scan.mid(blobs[blob_bueno].x(), (blobs[blob_bueno].y()-blobs[blob_bueno].x()));
}

/**
 * @brief QEdgeDetector::FindPointAtDistancePartiendo del punto inicial it1, se recorre hacia adelante la lista buscando el punto que se encuentra
 * a una distancia igual o inmediatamente superior a "paso" del de comienzo. Si paso es negativo el avance del iterador es inverso, por tanto el iterador "fin" deberá
 * apuntar a una posición previa de la lista.
 * @param it1
 * @param fin
 * @param paso
 * @return
 */
QList<QVector3D>::const_iterator CustomFilters::FindPointAtDistance(QList<QVector3D>::const_iterator it1, QList<QVector3D>::const_iterator fin, float paso)
{
    if(it1 == fin)
        return fin;
    int inc;
    if(paso>0)
        inc = 1;
    else{
        inc = -1;
        paso = qAbs(paso);
    }
    QList<QVector3D>::const_iterator it2 = it1+inc;
    if(it2 == fin || it1 == fin)
        return fin;
    qreal length = ((*it2)-(*it1)).length();
    while(it2 != fin && length < static_cast<qreal>(paso))
    {
        it2 += inc;
        if(it2 == fin)
            return fin;
        length = ((*it2)-(*it1)).length();
    }
    return it2;
}

/**
 * @brief CustomFilters::FindPointsLinealScanArc Algoritmo determinación puntos válidos scan lineal sobre una superficie circular.
 *
 * Los puntos válidos son los que tienen un mayor valor en cada escán lineal cuando cada punto se multiplica por el vector normal del plano
 * teórico del círculo. Luego se toma una bola de puntos alrederdor del máximo y que están a una distancia =< 0.1mm Esto se tiene que hacer
 * así ya que el sensor conoscópico cuando toma superficies con mucho ángulo distorsiona la medida.
 * @param scan
 * @param normal
 * @return
 */
QList<QVector3D> CustomFilters::FindPointsLinealScanArc(QList<QVector3D> &scan, QVector3D normal)
{
    QList<QVector3D> points;
    QVector<QVector4D> ds;
    qreal max=-1e9;
    /// 1-Buscamos el punto de mayor valor de producto escalar con la normal.
    for(QVector3D pto : scan)
    {
        qreal tmp = QVector3D::dotProduct(pto, normal);
        if(tmp > max)
        {
            max = tmp;
        }
        QVector4D pto4(pto, tmp);
        ds.append(pto4);
    }
    /// 2-Buscamos los puntos en el entorno del máximo que están a una distancia menor que 0.1
    for(QVector4D d : ds)
    {
        if(fabs((d.w()-max)) <= 0.1)
            points << d.toVector3D();
    }
    return points;
}

/**
 * @brief CustomFilters::PointsToLineSlopeChange Filtra los puntos que se ajustan a una recta eliminando los que forman segmentos que tienen una pendiente
 * que se separa de la recta formada por el conjunto total de los puntos en el valor del coseno "maxSlopeChange", se toman segmentos con un tamaño inc. Se hace
 * iterativamente hasta que no se elimina ningún segmento.
 * @param ptos
 * @param maxSlopeChange Diferencia respecto de 1 máxima del coseno entre el segmento y la recta de todos los puntos.
 * @param inc
 * @return
 */
QList<QVector3D> CustomFilters::PointsToLineSlopeChange(const QList<QVector3D> &ptos, float maxSlopeChange, float inc)
{
    if(ptos.count() < 3)
        return ptos;
    bool continuar = true;
    QList<QVector3D> ptos2 = ptos;
    QVector3D pto, dir, dir2;
    while(continuar)
    {
        continuar = false;
        QLine3D linea;
        linea.FromPoints(ptos2.constBegin(), ptos2.constEnd(), pto, dir);
        QList<QVector3D> dirs;
        //1-Calculamos las pendientes de los puntos de "inc" en "inc"
        QList<QVector3D>::const_iterator it1 = ptos2.constBegin();
        QList<QVector3D>::const_iterator it2 = CustomFilters::FindPointAtDistance(it1, ptos2.constEnd(), inc);
        while(it2 != ptos2.constEnd())
        {
            linea.FromPoints(it1, it2, pto, dir2);
            dirs << dir2;
            it1++;
            it2++;
        }
        if(dirs.count() < 2)
            break;
        //2-Calculamos la variación de pendiente respecto a la recta de todos los puntos.
        bool contSlopeComp=true;
        //2.1-Primero desde el fin de los puntos. Se hace una primera comprobación para comprobar
        it1 = dirs.constEnd()-1;
        float slopeChange = static_cast<float>(1-qAbs(QVector3D::dotProduct(dir, *it1)));
        if(slopeChange > maxSlopeChange && it1 >= dirs.constBegin())
        {
            ptos2.erase(ptos2.begin()+dirs.count(), ptos2.end());
            continuar = true;
            linea.FromPoints(ptos2.constBegin(), ptos2.constEnd(), pto, dir);
            it1--;
        }
        while(contSlopeComp && it1 >= dirs.constBegin())
        {
            float slopeChange = static_cast<float>(1-qAbs(QVector3D::dotProduct(dir, *it1)));
            if(slopeChange > maxSlopeChange)
            {
                if(ptos2.count() == 0)
                {
                    continuar = false;
                    break;
                }
                ptos2.pop_back();
                continuar = true;
                linea.FromPoints(ptos2.constBegin(), ptos2.constEnd(), pto, dir);
            }else
                contSlopeComp = false;
            it1--;
        }
        //2.1-Después por el inicio de los puntos.
        it1 = dirs.constBegin();
        contSlopeComp = true;
        while(contSlopeComp)
        {
            float slopeChange = static_cast<float>(1-qAbs(QVector3D::dotProduct(dir, *it1)));
            if(slopeChange > maxSlopeChange)
            {
                if(ptos2.count() == 0)
                {
                    continuar = false;
                    break;
                }
                continuar = true;
                ptos2.pop_front();
                linea.FromPoints(ptos2.constBegin(), ptos2.constEnd(), pto, dir);
            }else
                contSlopeComp = false;
            it1++;
        }
    }
    return ptos2;
}

QVector3D CustomFilters::Mean(QList<QVector3D> const &ptos)
{
    QVector3D media;
    for(QVector3D pto : ptos)
        media += pto;
    media /= ptos.count();
    return media;
}

/**
 * @brief CustomFilters::Mean Calcula la media de los puntos de la lista usando como punto central el indicado por el iterador y tomando los puntos a izquierda y derecha que están
 * a una distancia menor o igual que sideLength. Es decir se hace una media local de un conjunto de puntos de un vector.
 * @param ptos
 * @param itCenter
 * @param sideLength
 * @return
 */
QVector3D CustomFilters::Mean(const QList<QVector3D> &ptos, QList<QVector3D>::const_iterator itCenter, float sideLength)
{
    sideLength = qAbs(sideLength);
    QList<QVector3D>::const_iterator inicio = CustomFilters::FindPointAtDistance(itCenter, ptos.constBegin(), -sideLength);
    QList<QVector3D>::const_iterator fin = CustomFilters::FindPointAtDistance(itCenter, ptos.constEnd()-1, sideLength);
    QVector3D media(0,0,0);
    int cuenta = fin-inicio+1;
    while(inicio <= fin)
    {
        media += (*inicio);
        inicio++;
    }
    return media/cuenta;
}

QList<QVector3D> CustomFilters::RemoveDuplicated(const QList<QVector3D> &ptos)
{
    QList<QVector3D> out;
    for(QVector3D pto : ptos)
    {
        bool duplicado = false;
        for(QVector3D ptoOut : out)
        {
            if(CustomFilters::qFuzzyCompare3D(pto, ptoOut))
            {
                duplicado = true;
                break;
            }
        }
        if(!duplicado)
            out << pto;
    }
    return out;
}

QList<QVector3D> CustomFilters::FilterSpiralGrooves(const QList<QVector3D> &ptos, qreal beginRadius, qreal endRadius, int turnResolution, bool envelopeUp, qreal angleCorrection, bool mean, int maxEmptySection)
{

        QList<QVector3D> spiralSection;
        QList<QVector3D> cylSpiral = CoordinatesTransform::cart2cyl(ptos);

        int cylSpiralCount = cylSpiral.count();

        // Selección de los puntos de la espiral dentro de los rangos deseados

        for(QVector3D p : cylSpiral)
        {
            if(p.y() < beginRadius || p.y() > endRadius)
                continue;
            spiralSection.append(p);
        }


        // Nos aseguramos de tener un mínimo de puntos
        if((cylSpiralCount = spiralSection.count()) < 50)
        {
            LogManager::factoryLogManager()->EscribirTexto(TR("Not enough points in spiral for circunferential step. Measurement: '%1'").toStdString(), LogManager::log_warning, true);
            return QList<QVector3D>();
        }


        // Corrección de inclinación en base a ángulo de calibración

        angleCorrection = DEGREE2RAD(angleCorrection);
        for(int i = 1; i < cylSpiralCount; i++)
        {
            spiralSection[i].setZ(spiralSection.at(i).z() + spiralSection.at(i).y() * tan(angleCorrection));
        }



        // Pasamos la espiral a arcos por vuelta con la resolución dada por la variable reosolution

        QList<QList<QVector3D>> arcs;
        arcs.append(QList<QVector3D>());
        arcs.last().append(spiralSection[0]);
        for(int i = 1; i < cylSpiralCount; i++)
        {
            if(spiralSection[i-1].x() >= 3 && spiralSection[i].x() < 3)
            {
                //    this->SavePoints(arcs.last(),QString("/home/developer/Projects/Fagor/tmp/debug/arc_%1.raw").arg(arcs.count()));
                arcs.append(QList<QVector3D>());
            }

            arcs.last().append(spiralSection[i]);
        }


        QList<QList<QVector3D>> arcsReducidos;
        int arcsCount = arcs.count();

        // Para facilitar los cálculos se desecha el primer arco, ya que es muy probable que no empiece en 0
        // Reducimos los puntos a la resolución deseada
        for (int arc = 0; arc < arcsCount; arc++)
        {
            QList<QVector3D>::iterator it = arcs[arc].begin();
            arcsReducidos.insert(arc,QList<QVector3D>());
            for (int i = 1; i < turnResolution + 1; i++)
            {
                QVector3D angle;
                qreal angleRad = i * (2 * M_PI / qreal(turnResolution));
                angle.setX(angleRad);
                angle.setZ(0);
                arcsReducidos[arc].insert(i-1,angle);
                qreal prevAngle = (i - 1) * 2 * M_PI / turnResolution;
                qreal nextAngle = i * 2 * M_PI / turnResolution;
                int valuesCount = 0;
                for(; it < arcs[arc].end(); it++)
                {
                    qreal val = it->x();
                    if(it->x() >= prevAngle && it->x() < nextAngle)
                    {
                        valuesCount++;
                        angle.setZ(angle.z() + it->z());
                        angle.setY(angle.y() + it->y());
                        if(it != arcs[arc].end() - 1)
                            continue;
                    }
                    if(valuesCount)
                    {
                        angle.setZ(angle.z() / qreal(valuesCount));
                        angle.setY(angle.y() / qreal(valuesCount));
                        arcsReducidos[arc][i-1] = angle;
                    }
                    else
                    {
                        angle.setY(-1);
                        angle.setZ(-100000);
                        arcsReducidos[arc][i-1] = angle;
                    }
                    break;
                }
            }
            //    this->SavePoints(arcsReducidos.at(arc),QString("/home/developer/Project/tmp/debug/arc_reducido_%1.raw").arg(arc));
        }


        // Se promedian las secciones para las cuales no se han obtenido puntos

        QList<QList<QVector3D>> arcsReducidosFixed;
        for (int arcIt = 1; arcIt < arcsCount; arcIt++)
        {
            int i = 0;

            QList<QVector3D> arc;

            // Se añaden 10 datos antes y datos después para que el algoritmo pueda promediar bien. En caso de haber datos suficientes se ponen los datos del arco
            // previo y del siguiente arco. En caso de no haber arcos, se pillan los datos de la propia corona.
            if(arcsReducidos[arcIt-1].count() > 10)
            {
                QList<QVector3D> points = arcsReducidos[arcIt-1].mid(turnResolution-maxEmptySection-1,maxEmptySection);
                arc.append(points);
            }
            else
            {
                QList<QVector3D> points = arcsReducidos[arcIt].mid(0,maxEmptySection);
                std::reverse(points.begin(),points.end());
                arc.append(points);
            }

            arc.append(arcsReducidos[arcIt]);

            if(arcIt == arcsCount-1 || arcsReducidos[arcIt+1].count() < 10)
            {
                QList<QVector3D> points = arcsReducidos[arcIt].mid(turnResolution-maxEmptySection-1,maxEmptySection);
                std::reverse(points.begin(),points.end());
                arc.append(points);
            }
            else
            {
                QList<QVector3D> points = arcsReducidos[arcIt+1].mid(0,maxEmptySection);
                arc.append(points);
            }


            int arcSize = turnResolution + 2* maxEmptySection;
            int lastFound = -1;
            for (i = 0; i < maxEmptySection + 1; i++)
            {
                if(!qFuzzyCompare(arc.at(i).y(),-1))
                {
                    lastFound = i;
                    break;
                }
            }

            if(lastFound == -1)
                continue;

            for (i = lastFound + 1; i < arcSize; i++)
            {
                if(!qFuzzyCompare(arc.at(i).y(),-1))
                {
                    if(i - lastFound >= maxEmptySection)
                    {
                        LogManager::factoryLogManager()->EscribirTexto(TR("MeasurementFagorSaltoEspiral: empty section too big").toStdString(),LogManager::log_warning,true);
                        break;
                    }
                    if(lastFound != i - 1)
                    {
                        int nextFound = i;
                        int positions = i - lastFound;
                        qreal averageZstep = (arc.at(nextFound).z() - arc.at(lastFound).z())/ (positions);
                        qreal averageR = (arc.at(nextFound).y() + arc.at(lastFound).y()) / 2;

                        int iterations = 1;
                        for (int j = lastFound+1; j < nextFound; j++)
                        {
                            arc[j].setY(averageR);
                            qreal zBase = arc.at(lastFound).z();
                            arc[j].setZ( zBase + (averageZstep * (iterations)));
                            iterations++;
                        }
                    }
                    lastFound = i;
                }
            }
            if(lastFound < turnResolution + maxEmptySection)
                continue;
            arc =  arc.mid(maxEmptySection,turnResolution);
            arcsReducidosFixed.append(arc);
            //     this->SavePoints(arcsReducidosFixed.last(),QString("/home/developer/Project/tmp/debug/arc_reducido_fix_%1.raw").arg(arcsReducidosFixed.count() - 1));
        }

        QList<QVector3D> out;
        int arcsReducidosFixCount  = arcsReducidosFixed.count();

        if(mean)
        {
            for (int arc = 0; arc < arcsReducidosFixCount; arc++)
            {
                qreal meanZ = 0;
                for(QVector3D pto : arcsReducidosFixed[arc])
                {
                    meanZ += pto.z();
                }
                meanZ /= turnResolution;
                for(int z = 0; z < turnResolution; z++)
                {
                    arcsReducidosFixed[arc][z].setZ(arcsReducidosFixed[arc][z].z() - meanZ);
                }
            }
        }


        for (int deg = 0; deg < turnResolution; deg++)
        {
            qreal Z = envelopeUp ? -10000 : 10000;
            qreal medRad = 0;
            qreal  angle = deg * 2 * M_PI / turnResolution;
            for (int arc = 0; arc < arcsReducidosFixCount; arc++)
            {
                if(envelopeUp)                                                              // Si es envolvente superior pillamos máximos sino mínimos
                    Z = qMax(qreal(arcsReducidosFixed[arc][deg].z()), Z);
                else
                    Z = qMin(qreal(arcsReducidosFixed[arc][deg].z()), Z);
                medRad += arcsReducidosFixed[arc][deg].y();
            }
            out.insert(deg,QVector3D(angle,medRad / arcsReducidosFixCount,Z));
        }

        out = CoordinatesTransform::cyl2cart(out);

        return  out;
}

/**
 * @brief CustomFilters::qFuzzyCompare3D devuelve verdadero si los vectores 3D pasados como parámetros son iguales desde el punto de vista de la lógica
 * borrosa, es decir son muy parecidos.
 * @param v1
 * @param v2
 * @return
 */
bool CustomFilters::qFuzzyCompare3D(QVector3D v1, QVector3D v2)
{
    if(qFuzzyCompare(v1.x(), v2.x()) && qFuzzyCompare(v1.y(), v2.y()) && qFuzzyCompare(v1.z(), v2.z()))
        return true;
    return false;
}

/**
 * @brief CustomFilters::InsertSorted Inserta un elemento en una lista que ya está ordenada en la posición que le corresponde.
 * @param io
 * @param data
 */
void CustomFilters::InsertSorted(QList<double> &io, double data)
{
    auto it1 = io.begin();
    auto it2 = it1+1;
    if(io.first() > data)
    {
        io.prepend(data);
        return;
    }
    if(io.last() < data)
    {
        io.append(data);
        return;
    }
    while(it2 < io.end())
    {
        if(data > (*it1) && data < (*it2))
        {
            io.insert(it2, data);
            break;
        }
        it1++;
        it2++;
    }
}

/**
 * @brief MatchingPart::GetBounds Calcula la caja más pequeña que contiene todos los puntos.
 * @param ptos
 * @return
 */
QPair<QVector3D, QVector3D> CustomFilters::GetBounds(QList<QVector3D> const &ptos)
{
    qreal xmin, ymin, zmin, xmax, ymax, zmax;
    QVector3D pto1 = ptos.first();
    xmin = pto1.x(); xmax = pto1.x();
    ymin = pto1.y(); ymax = pto1.y();
    zmin = pto1.z(); zmax = pto1.z();
    int nPtos = ptos.count();
    for(int k = 1; k < nPtos; k++)
    {
        pto1 = ptos.at(k);
        qreal x = pto1.x();
        if(x < xmin) xmin = x;
        if(x > xmax) xmax = x;
        qreal y = pto1.y();
        if(y < ymin) ymin = y;
        if(y > ymax) ymax = y;
        qreal z = pto1.z();
        if(z < zmin) zmin = z;
        if(z > zmax) zmax = z;
    }
    return QPair<QVector3D, QVector3D> (QVector3D(xmin, ymin, zmin), QVector3D(xmax, ymax, zmax));
}

/**
 * @brief CustomFilters::FilterZ Aplica un filtro a la componente Z de los datos pasados como parámetro.
 * @param filt
 * @param ptos
 * @return
 */
QList<QVector3D> CustomFilters::FilterZ(Filter *filt, const QList<QVector3D> &ptos)
{
    int nData = ptos.length();
    double *z = new double[nData];
    double *zOut = new double[nData];
    for(int k = 0; k < nData; k++)
        z[k] = ptos[k].z();
    filt->Apply(z, nData, zOut);
    QList<QVector3D> ptosOut;
    ptosOut.reserve(nData);
    for(int k = 0; k < nData; k++)
    {
        QVector3D pto = ptos[k];
        pto.setZ(zOut[k]);
        ptosOut << pto;
    }
    return ptosOut;
}

QList<double> CustomFilters::FilterZ(Filter *filt, const QList<double> &ptos)
{
    int nData = ptos.length();
    double *z = new double[nData];
    double *zOut = new double[nData];
    for(int k = 0; k < nData; k++)
        z[k] = ptos[k];
    filt->Apply(z, nData, zOut);
    QList<double> ptosOut;
    ptosOut.reserve(nData);
    for(int k = 0; k < nData; k++)
    {
        double pto = zOut[k];
        ptosOut << pto;
    }
    return ptosOut;
}
