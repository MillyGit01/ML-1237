/********************************************************************
============================================================================
 Name        : ../include/EntityLocation.h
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
#ifndef ENTITYLOCATION_H
#define ENTITYLOCATION_H

#include <QVector3D>
#include <QQuaternion>

/**
 * \ingroup smartmeasurementcam
 * @brief The EntityLocation class Esta clase contiene la información de localización de las entidades, offset, rotación CAD, rotación corrección, simetría, ...
 *
 * Es una clase básica para el traspaso de las traslaciones y rotaciones, tanto originales de CAD a coordenadas de mesa como de corrección calculadas durante el posicionamiento
 * inicial. Proporciona funcionalidades para convertir un punto o un vector a las coordenadas de la mesa aplicando secuencialmente las transformaciones. Las rotaciones siempre se
 * expresan en grados.
 */
class EntityLocation
{
public:
    EntityLocation();

    void SetOffsetCad(QVector3D const &offsetCadIn);
    void SetOffsetCorrection(QVector3D const &offsetCorrectionIn);
    void SetRotationCad(QVector3D const &rotationCadIn);
    void SetRotationCorrection(QVector3D const &rotationCorrectionIn);
    void SetSimetryAxis(QVector3D const &simetryAxisIn){this->simetryAxis = simetryAxisIn;}
    void SetPartBox(QVector3D const &partBoxIn);
    void SetCadCenter(QVector3D const &cadCenterIn);
    void SetName(QString const &nameIn){this->name = nameIn;}

    QVector3D GetOffsetCad() const {return this->offsetCad;}
    QVector3D GetOffsetCorrection() const {return this->offsetCorrection;}
    QVector3D GetRotationCad() const {return this->rotationCad;}
    QVector3D GetRotationCorrection() const {return this->rotationCorrection;}
    QVector3D GetSimetryAxis() const {return this->simetryAxis;}
    QString GetName() const {return this->name;}

    QVector3D CorrectPoint(QVector3D pto, QVector3D referencePoint = QVector3D(0,0,0)) const;
    QList<QVector3D> CorrectPoints(QList<QVector3D> const &ptos, QVector3D referencePoint = QVector3D(0,0,0)) const;
    QVector3D CorrectDir(QVector3D dir) const;
    QVector3D InvertCorrectedDir(QVector3D dir) const;
    QVector3D InvertCorrectedPoint(QVector3D pto, QVector3D referencePoint = QVector3D(0,0,0)) const;
    QList<QVector3D> InvertCorrectedPoints(QList<QVector3D> const &pto, QVector3D referencePoint = QVector3D(0,0,0)) const;
    QVector3D ApplySimetry(QVector3D v, bool isVector = false) const;
private:
    QVector3D offsetCad;       //!< Offset de la entidad
    QVector3D rotationCad;  //!< Rotación teórica de la entidad para pasar del CAD a coordenadas mesa.
    QVector3D offsetCorrection; //!< Offset de corrección de la entidad, debe aplicarse después de aplicar la corrección.
    QVector3D rotationCorrection;  //!< Rotación de corrección de la entidad aplicada sobre su punto inicial o central, o cualquier referencia elegida.
    QVector3D simetryAxis;  //!< Eje de simetría
    ///Variables precalculadas de uso interno para reducir los tiempos de cálculo
    QQuaternion rotationCadQ;
    QQuaternion rotationCorrectionQ;
    QVector3D offsetComplete;
    QString name;
    QVector3D partBox;
    QVector3D cadCenter;
};

#endif // ENTITYLOCATION_H
