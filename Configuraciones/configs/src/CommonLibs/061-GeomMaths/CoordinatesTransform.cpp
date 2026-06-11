#include "CoordinatesTransform.h"
#include <qmath.h>
CoordinatesTransform::CoordinatesTransform()
{

}

QList<QVector3D> CoordinatesTransform::cart2sph2d(const QList<QVector3D> &points)
{
    QList<QVector3D> out;
    out.reserve(points.count());
    for(QVector3D cartPoint : points)
    {
        QVector3D sphPoint;
        qreal hxy     = hypot(cartPoint.x(), cartPoint.y());
        sphPoint.setX(hypot(hxy, cartPoint.z()));                           // rho -> radial distance
        sphPoint.setY(90.0 - atan2(cartPoint.z(), hxy) * 180 / M_PI);       // theta -> polar angle
        sphPoint.setZ(qAtan2(cartPoint.y(), cartPoint.x()) * 180 / M_PI);   // phi -> acimut angle
        out.append(sphPoint);
    }
    return out;
}

QList<QVector3D> CoordinatesTransform::sph2cart2d(QList<QVector3D> const  &points)
{
    QList<QVector3D> out;
    out.reserve(points.count());
    for(QVector3D sphPoint : points)
    {
        QVector3D cartPoint;
        qreal rz = sphPoint.x() * sin(sphPoint.y() * M_PI / 180);
        cartPoint.setX(rz  * cos(sphPoint.z() * M_PI / 180));
        cartPoint.setY(rz  * sin(sphPoint.z() * M_PI / 180));
        cartPoint.setZ(sphPoint.x() * cos(sphPoint.y() * M_PI / 180));
        out.append(cartPoint);
    }
    return out;
}


QList<QVector3D> CoordinatesTransform::cart2cyl(const QList<QVector3D> &points)
{
    QList<QVector3D> out;
    out.reserve(points.count());
    for(QVector3D cartPoint : points)
    {
        QVector3D cylPoint;
        qreal angle = qAtan2(cartPoint.y(),cartPoint.x()) +2*M_PI ;
        cylPoint.setX(fmod(angle,2 * M_PI));
        cylPoint.setY(hypot(cartPoint.x(),cartPoint.y()));
        cylPoint.setZ(cartPoint.z());
        out.append(cylPoint);
    }
    return out;
}

QList<QVector3D> CoordinatesTransform::cyl2cart(const QList<QVector3D> &points)
{
    QList<QVector3D> out;
    out.reserve(points.count());
    for(QVector3D cylPoint : points)
    {
        QVector3D cartPoint;
        cartPoint.setX(cylPoint.y() * qCos(cylPoint.x()));
        cartPoint.setY(cylPoint.y() * qSin(cylPoint.x()));
        cartPoint.setZ(cylPoint.z());
        out.append(cartPoint);
    }
    return out;
}
