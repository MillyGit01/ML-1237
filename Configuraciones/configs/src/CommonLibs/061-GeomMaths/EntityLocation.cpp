/********************************************************************
============================================================================
 Name        : EntityLocation.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 2017-08-23
 Copyright   : 2017 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) %YEAR%, DSI+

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
#include "EntityLocation.h"
#include <03-DSIplusUtil/AuxFn.h>

EntityLocation::EntityLocation()
{
    this->SetOffsetCad(QVector3D(0,0,0));
    this->SetOffsetCorrection(QVector3D(0,0,0));
    this->SetRotationCad(QVector3D(0,0,0));
    this->SetRotationCorrection(QVector3D(0,0,0));
    this->SetSimetryAxis(QVector3D(0,0,0));
}
void EntityLocation::SetOffsetCad(QVector3D const &offsetCadIn)
{
    this->offsetCad = offsetCadIn;
    this->offsetComplete = this->offsetCad + this->offsetCorrection;
}

void EntityLocation::SetOffsetCorrection(QVector3D const &offsetCorrectionIn)
{
    this->offsetCorrection = offsetCorrectionIn;
    this->offsetComplete = this->offsetCad + this->offsetCorrection;
}

void EntityLocation::SetRotationCad(QVector3D const &rotationCadIn)
{
    this->rotationCad = rotationCadIn;
    this->rotationCadQ = QQuaternion::fromEulerAngles(this->rotationCad);
}

void EntityLocation::SetRotationCorrection(QVector3D const &rotationCorrectionIn)
{
    this->rotationCorrection = rotationCorrectionIn;
    ///INI JMJ 2018-04-15
    //this->rotationCadQ = QQuaternion::fromEulerAngles(this->rotationCad + this->rotationCorrection);
    //this->rotationCorrectionQ = QQuaternion();
    this->rotationCorrectionQ = QQuaternion::fromEulerAngles(this->rotationCorrection);
    ///END JMJ 2018-04-15
}

/**
 * @brief EntityLocation::SetPartBox Este método debe llamarse después de establecer la rotación ya que es necesario aplicar esa rotación para corregir la orientación de la caja.
 * @param partBoxIn
 */
void EntityLocation::SetPartBox(QVector3D const &partBoxIn)
{
    this->partBox = this->rotationCadQ.rotatedVector(partBoxIn);
}

/**
 * @brief EntityLocation::SetCadCenter Este método debe llamarse después de establecer la rotación ya que es necesario aplicar esa rotación para corregir la posición del centro de la pieza en el espacio.
 * @param cadCenterIn
 */
void EntityLocation::SetCadCenter(QVector3D const &cadCenterIn)
{
    this->cadCenter = this->rotationCadQ.rotatedVector(cadCenterIn);
}

/**
 * @brief EntityLocation::CorrectPoint Devuelve el punto corregido según los datos de corrección contenidos en la clase. El referncePoint es el punto que se utiliza como base para el cálculo
 * de los puntos o vectores en cada una de las entidades. En primer lugar se aplica la corrección de simetría, el punto se supone que no tiene aplicado aún el offset.
 * @param pto
 * @param referencePoint
 * @return
 */
/*inline*/ QVector3D EntityLocation::CorrectPoint(QVector3D pto, QVector3D referencePoint) const
{
    QVector3D refPointRotated = this->rotationCadQ.rotatedVector(referencePoint);
    QVector3D out = this->rotationCadQ.rotatedVector(pto) - refPointRotated;
    ///INI JMJ 2018-10-12
    QVector3D correccionRotacion = this->rotationCorrectionQ.rotatedVector(out - this->cadCenter) + this->cadCenter;
    out = correccionRotacion + refPointRotated + this->offsetComplete;
    //out = this->rotationCorrectionQ.rotatedVector(out) + refPointRotated + this->offsetComplete;
    ///FIN JMJ 2018-10-12
  //  printf("Punto entrada: %s, Punto corregido: %s\n", PrintVector3D(pto).toStdString().c_str(), PrintVector3D(out).toStdString().c_str());fflush(nullptr);
    return out;
}

/**
 * @brief EntityLocation::InvertCorrectedPoint Invierte la corrección de posición del punto aplicando la inversa de las rotaciones y las traslaciones.
 * @param pto
 * @param referencePoint
 * @return
 */
QVector3D EntityLocation::InvertCorrectedPoint(QVector3D pto, QVector3D referencePoint) const
{
    QVector3D referencePointRotated = this->rotationCadQ.inverted().rotatedVector(referencePoint);
    QVector3D out = pto + referencePointRotated - this->offsetComplete;
    out = this->rotationCadQ.inverted().rotatedVector(pto);
    out = this->rotationCorrectionQ.inverted().rotatedVector(out);
    return out;
}

/**
 * @brief EntityLocation::CorrectPoints Hace los mismo que el método CorrectPoint pero para un conjunto de puntos.
 * @param ptos
 * @param referencePoint
 * @return
 */
QList<QVector3D> EntityLocation::CorrectPoints(const QList<QVector3D> &ptos, QVector3D referencePoint) const
{
    QList<QVector3D> outs;
    QVector3D refPointRotated = this->rotationCadQ.rotatedVector(referencePoint);
    for(QVector3D pto : ptos)
    {
        pto = this->rotationCadQ.rotatedVector(pto) - refPointRotated;
        ///INI JMJ 2018-10-12
        QVector3D correccionRotacion = this->rotationCorrectionQ.rotatedVector(pto - this->cadCenter) + this->cadCenter;
        outs << correccionRotacion + refPointRotated + this->offsetComplete;
        //outs << this->rotationCorrectionQ.rotatedVector(pto) + refPointRotated + this->offsetComplete;
        ///FIN JMJ 2018-10-12
    }
    return outs;
}

/**
 * @brief EntityLocation::InvertCorrectedPoints Hace lo mismo que InvertCorrectedPoint pero sobre un conjunto de puntos.
 * @param ptos
 * @param referencePoint
 * @return
 */
QList<QVector3D> EntityLocation::InvertCorrectedPoints(const QList<QVector3D> &ptos, QVector3D referencePoint) const
{
    QList<QVector3D> outs;
    QVector3D referencePointRotated = this->rotationCadQ.inverted().rotatedVector(referencePoint);
    for(QVector3D pto : ptos)
    {
        pto = pto + referencePointRotated - this->offsetComplete;
        pto = this->rotationCadQ.inverted().rotatedVector(pto);
        outs << this->rotationCorrectionQ.inverted().rotatedVector(pto);
    }
    return outs;
}

/**
 * @brief EntityLocation::CorrectDir este método devuelve el vector dirección corregido, primero girado respesto del cambio CAD y luego respecto a la corrección
 * @param dir Vector dirección para corregir.
 * @return
 */
/*inline*/ QVector3D EntityLocation::CorrectDir(QVector3D dir) const
{
    QVector3D out = this->rotationCadQ.rotatedVector(dir);
    out = this->rotationCorrectionQ.rotatedVector(out);
    return out;
}

/**
 * @brief EntityLocation::InvertCorrectedDir Invierte la corrección de la dirección de un vector aplicando la inversa de las rotaciones.
 * @param dir
 * @return
 */
QVector3D EntityLocation::InvertCorrectedDir(QVector3D dir) const
{
    QVector3D out = this->rotationCadQ.inverted().rotatedVector(dir);
    out = this->rotationCorrectionQ.inverted().rotatedVector(out);
    return out;
}

QVector3D EntityLocation::ApplySimetry(QVector3D v, bool isVector) const
{
    if(!qFuzzyCompare(this->simetryAxis.x(), 0.0f))
    {
        if(isVector)
            v.setY(-v.y());
        else
        {
            float midY = this->partBox.y();// / 2.0;
            v.setY(midY-v.y());
        }
    }
    if(!qFuzzyCompare(this->simetryAxis.y(), 0.0f))
    {
        if(isVector)
            v.setX(-v.x());
        else
        {
            float midX = this->partBox.x();// /2.0;
            v.setX(midX-v.x());
        }
    }
    return v;
}
