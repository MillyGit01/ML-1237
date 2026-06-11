/********************************************************************
============================================================================
 Name        : include/CustomFilters.h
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
#ifndef CUSTOMFILTERS_H
#define CUSTOMFILTERS_H

#include <QObject>
#include <QList>
#include <QPair>
#include <02-AuxFunctions/Filter.h>
#include <QVector3D>

/**
 * \ingroup smartmeasurementmeasurement
 * @brief The CustomFilters class Esta clase implementa algunos filtros que son utilizados en varias partes de la aplicación. Se trata de filtros especiales y específicos
 * para el tratamiento de datos en 3D lineales que no están documentados fuera de esta aplicación. Todos los métodos son estáticos
 */
class CustomFilters : public QObject
{
    Q_OBJECT
public:
    static QList<QVector3D> PointsToLineMaxStd(QList<QVector3D> const&, double maxStd, float inc);
    static QList<QVector3D> BlobFilter(QList<QVector3D> const &scan, float gapMaximo);
    static QList<QVector3D>::const_iterator FindPointAtDistance(QList<QVector3D>::const_iterator it1, QList<QVector3D>::const_iterator fin, float paso);
    static double CalculateStdLine(QList<QVector3D>::const_iterator it1, QList<QVector3D>::const_iterator fin);
    static QList<QVector3D> FindPointsLinealScanArc(QList<QVector3D> &scan, QVector3D normal);
    static QList<QVector3D> PointsToLineSlopeChange(QList<QVector3D> const&, float maxSlopeChange, float inc);
    static QList<QVector3D> PointsToArcMaxStd(QList<QVector3D> const&, double maxStd, QVector3D normal);
    static QList<QVector3D> RemoveDuplicated(QList<QVector3D> const &ptos);

    static QList<QVector3D> FilterSpiralGrooves(const QList<QVector3D>& ptos, qreal beginRadius, qreal endRadius, int turnResolution, bool envelopeUp, qreal angleCorrection, bool mean, int maxEmptySection = 10
            );

    static QVector3D Mean(QList<QVector3D> const &ptos);
    static QVector3D Mean(QList<QVector3D> const &ptos, QList<QVector3D>::const_iterator itCenter, float sideLength);

    static bool qFuzzyCompare3D(QVector3D, QVector3D);

    static void InsertSorted(QList<double> &io, double data);
    static QPair<QVector3D, QVector3D> GetBounds(QList<QVector3D> const &ptos);

    static QList<QVector3D> FilterZ(Filter *filt, QList<QVector3D> const &ptos);
    static QList<double> FilterZ(Filter *filt, const QList<double> &ptos);
};

#endif // CUSTOMFILTERS_H
