#ifndef COORDINATESTRANSFORM_H
#define COORDINATESTRANSFORM_H
#include <QList>
#include <05-QtUtils/QVector3Dd.h>

class CoordinatesTransform
{
public:
    CoordinatesTransform();
    static QList<QVector3Dd> cart2sph2d(const QList<QVector3Dd>& points);
    static QList<QVector3Dd> sph2cart2d(const QList<QVector3Dd>& points);
    static QList<QVector3Dd> cart2cyl(const QList<QVector3Dd>& points);
    static QList<QVector3Dd> cyl2cart(const QList<QVector3Dd>& points);
};

#endif // COORDINATESTRANSFORM_H
