#ifndef COORDINATESTRANSFORM_H
#define COORDINATESTRANSFORM_H
#include <QList>
#include <QVector3D>

class CoordinatesTransform
{
public:
    CoordinatesTransform();
    static QList<QVector3D> cart2sph2d(const QList<QVector3D>& points);
    static QList<QVector3D> sph2cart2d(const QList<QVector3D>& points);
    static QList<QVector3D> cart2cyl(const QList<QVector3D>& points);
    static QList<QVector3D> cyl2cart(const QList<QVector3D>& points);
};

#endif // COORDINATESTRANSFORM_H
