/********************************************************************
============================================================================
 Name        : QVector3Ddd.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 07/1/2018
 Copyright   : 2018 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2018, DSI+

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

#include "QVector3Dd.h"

#include "qvector2d.h"
#include "QVector2Dd.h"
#include "qvector3d.h"
#include "qvector4d.h"
#include "QVector4Dd.h"
#include "qmatrix4x4.h"
#include <QtCore/qdatastream.h>
#include <QtCore/qmath.h>
#include <QtCore/qvariant.h>
#include <QtCore/qdebug.h>
#include <QtCore/qrect.h>

QT_BEGIN_NAMESPACE

#ifndef QT_NO_VECTOR3D

/*!
    \class QVector3Dd
    \brief The QVector3Dd class represents a vector or vertex in 3D space.
    \since 4.6
    \ingroup painting-3D
    \inmodule QtGui

    Vectors are one of the main building blocks of 3D representation and
    drawing.  They consist of three coordinates, traditionally called
    x, y, and z.

    The QVector3Dd class can also be used to represent vertices in 3D space.
    We therefore do not need to provide a separate vertex class.

    \sa QVector2D, QVector4D, QQuaternion
*/

/*!
    \fn QVector3Dd::QVector3Dd()

    Constructs a null vector, i.e. with coordinates (0, 0, 0).
*/

/*!
    \fn QVector3Dd::QVector3Dd(Qt::Initialization)
    \since 5.5
    \internal

    Constructs a vector without initializing the contents.
*/

/*!
    \fn QVector3Dd::QVector3Dd(qreal xpos, qreal ypos, qreal zpos)

    Constructs a vector with coordinates (\a xpos, \a ypos, \a zpos).
*/

/*!
    \fn QVector3Dd::QVector3Dd(const QPoint& point)

    Constructs a vector with x and y coordinates from a 2D \a point, and a
    z coordinate of 0.
*/

/*!
    \fn QVector3Dd::QVector3Dd(const QPointF& point)

    Constructs a vector with x and y coordinates from a 2D \a point, and a
    z coordinate of 0.
*/

QVector3Dd::QVector3Dd(const QVector3D& vector)
{
    xp = vector.x();
    yp = vector.y();
    zp = vector.z();
}

QVector3Dd::QVector3Dd(const QVector2Dd& vector)
{
    xp = vector.x();
    yp = vector.y();
    zp = 0.0f;
}

QVector3Dd::QVector3Dd(const QVector2Dd& vector, qreal zpos)
{
    xp = vector.x();
    yp = vector.y();
    zp = zpos;
}

#ifndef QT_NO_VECTOR2D

/*!
    Constructs a 3D vector from the specified 2D \a vector.  The z
    coordinate is set to zero.

    \sa toVector2D()
*/
QVector3Dd::QVector3Dd(const QVector2D& vector)
{
    xp = vector.x();
    yp = vector.y();
    zp = 0.0f;
}

/*!
    Constructs a 3D vector from the specified 2D \a vector.  The z
    coordinate is set to \a zpos.

    \sa toVector2D()
*/
QVector3Dd::QVector3Dd(const QVector2D& vector, qreal zpos)
{
    xp = vector.x();
    yp = vector.y();
    zp = zpos;
}

#endif

#ifndef QT_NO_VECTOR4D

/*!
    Constructs a 3D vector from the specified 4D \a vector.  The w
    coordinate is dropped.

    \sa toVector4D()
*/
QVector3Dd::QVector3Dd(const QVector4D& vector)
{
    xp = vector.x();
    yp = vector.y();
    zp = vector.z();
}

#endif

/*!
    \fn bool QVector3Dd::isNull() const

    Returns \c true if the x, y, and z coordinates are set to 0.0,
    otherwise returns \c false.
*/

/*!
    \fn qreal QVector3Dd::x() const

    Returns the x coordinate of this point.

    \sa setX(), y(), z()
*/

/*!
    \fn qreal QVector3Dd::y() const

    Returns the y coordinate of this point.

    \sa setY(), x(), z()
*/

/*!
    \fn qreal QVector3Dd::z() const

    Returns the z coordinate of this point.

    \sa setZ(), x(), y()
*/

/*!
    \fn void QVector3Dd::setX(qreal x)

    Sets the x coordinate of this point to the given \a x coordinate.

    \sa x(), setY(), setZ()
*/

/*!
    \fn void QVector3Dd::setY(qreal y)

    Sets the y coordinate of this point to the given \a y coordinate.

    \sa y(), setX(), setZ()
*/

/*!
    \fn void QVector3Dd::setZ(qreal z)

    Sets the z coordinate of this point to the given \a z coordinate.

    \sa z(), setX(), setY()
*/

/*! \fn qreal &QVector3Dd::operator[](int i)
    \since 5.2

    Returns the component of the vector at index position \a i
    as a modifiable reference.

    \a i must be a valid index position in the vector (i.e., 0 <= \a i
    < 3).
*/

/*! \fn qreal QVector3Dd::operator[](int i) const
    \since 5.2

    Returns the component of the vector at index position \a i.

    \a i must be a valid index position in the vector (i.e., 0 <= \a i
    < 3).
*/

/*!
    Returns the normalized unit vector form of this vector.

    If this vector is null, then a null vector is returned.  If the length
    of the vector is very close to 1, then the vector will be returned as-is.
    Otherwise the normalized form of the vector of length 1 will be returned.

    \sa length(), normalize()
*/
QVector3Dd QVector3Dd::normalized() const
{
    // Need some extra precision if the length is very small.
    double len = double(xp) * double(xp) +
                 double(yp) * double(yp) +
                 double(zp) * double(zp);
    if (qFuzzyIsNull(len - 1.0f)) {
        return *this;
    } else if (!qFuzzyIsNull(len)) {
        double sqrtLen = std::sqrt(len);
        return QVector3Dd(qreal(double(xp) / sqrtLen),
                         qreal(double(yp) / sqrtLen),
                         qreal(double(zp) / sqrtLen));
    } else {
        return QVector3Dd();
    }
}

/*!
    Normalizes the currect vector in place.  Nothing happens if this
    vector is a null vector or the length of the vector is very close to 1.

    \sa length(), normalized()
*/
void QVector3Dd::normalize()
{
    // Need some extra precision if the length is very small.
    double len = double(xp) * double(xp) +
                 double(yp) * double(yp) +
                 double(zp) * double(zp);
    if (qFuzzyIsNull(len - 1.0f) || qFuzzyIsNull(len))
        return;

    len = std::sqrt(len);

    xp = qreal(double(xp) / len);
    yp = qreal(double(yp) / len);
    zp = qreal(double(zp) / len);
}

/*!
    \fn QVector3Dd &QVector3Dd::operator+=(const QVector3Dd &vector)

    Adds the given \a vector to this vector and returns a reference to
    this vector.

    \sa operator-=()
*/

/*!
    \fn QVector3Dd &QVector3Dd::operator-=(const QVector3Dd &vector)

    Subtracts the given \a vector from this vector and returns a reference to
    this vector.

    \sa operator+=()
*/

/*!
    \fn QVector3Dd &QVector3Dd::operator*=(qreal factor)

    Multiplies this vector's coordinates by the given \a factor, and
    returns a reference to this vector.

    \sa operator/=()
*/

/*!
    \fn QVector3Dd &QVector3Dd::operator*=(const QVector3Dd& vector)
    \overload

    Multiplies the components of this vector by the corresponding
    components in \a vector.

    Note: this is not the same as the crossProduct() of this
    vector and \a vector.

    \sa crossProduct()
*/

/*!
    \fn QVector3Dd &QVector3Dd::operator/=(qreal divisor)

    Divides this vector's coordinates by the given \a divisor, and
    returns a reference to this vector.

    \sa operator*=()
*/

/*!
    \fn QVector3Dd &QVector3Dd::operator/=(const QVector3Dd &vector)
    \since 5.5

    Divides the components of this vector by the corresponding
    components in \a vector.

    \sa operator*=()
*/

/*!
    Returns the dot product of \a v1 and \a v2.
*/
qreal QVector3Dd::dotProduct(const QVector3Dd& v1, const QVector3Dd& v2)
{
    return v1.xp * v2.xp + v1.yp * v2.yp + v1.zp * v2.zp;
}

/*!
    Returns the cross-product of vectors \a v1 and \a v2, which corresponds
    to the normal vector of a plane defined by \a v1 and \a v2.

    \sa normal()
*/
QVector3Dd QVector3Dd::crossProduct(const QVector3Dd& v1, const QVector3Dd& v2)
{
    return QVector3Dd(v1.yp * v2.zp - v1.zp * v2.yp,
                     v1.zp * v2.xp - v1.xp * v2.zp,
                     v1.xp * v2.yp - v1.yp * v2.xp);
}

/*!
    Returns the normal vector of a plane defined by vectors \a v1 and \a v2,
    normalized to be a unit vector.

    Use crossProduct() to compute the cross-product of \a v1 and \a v2 if you
    do not need the result to be normalized to a unit vector.

    \sa crossProduct(), distanceToPlane()
*/
QVector3Dd QVector3Dd::normal(const QVector3Dd& v1, const QVector3Dd& v2)
{
    return crossProduct(v1, v2).normalized();
}

/*!
    \overload

    Returns the normal vector of a plane defined by vectors
    \a v2 - \a v1 and \a v3 - \a v1, normalized to be a unit vector.

    Use crossProduct() to compute the cross-product of \a v2 - \a v1 and
    \a v3 - \a v1 if you do not need the result to be normalized to a
    unit vector.

    \sa crossProduct(), distanceToPlane()
*/
QVector3Dd QVector3Dd::normal
        (const QVector3Dd& v1, const QVector3Dd& v2, const QVector3Dd& v3)
{
    return crossProduct((v2 - v1), (v3 - v1)).normalized();
}

/*!
    \since 5.5

    Returns the window coordinates of this vector initially in object/model
    coordinates using the model view matrix \a modelView, the projection matrix
    \a projection and the viewport dimensions \a viewport.

    When transforming from clip to normalized space, a division by the w
    component on the vector components takes place. To prevent dividing by 0 if
    w equals to 0, it is set to 1.

    \note the returned y coordinates are in OpenGL orientation. OpenGL expects
    the bottom to be 0 whereas for Qt top is 0.

    \sa unproject()
 */
QVector3Dd QVector3Dd::project(const QMatrix4x4 &modelView, const QMatrix4x4 &projection, const QRect &viewport) const
{
    QVector4D tmp(xp, yp, zp, 1.0f);
    tmp = projection * modelView * tmp;
    if (qFuzzyIsNull(tmp.w()))
        tmp.setW(1.0f);
    tmp /= tmp.w();

    tmp = tmp * 0.5f + QVector4D(0.5f, 0.5f, 0.5f, 0.5f);
    tmp.setX(tmp.x() * viewport.width() + viewport.x());
    tmp.setY(tmp.y() * viewport.height() + viewport.y());

    QVector3Dd v(tmp.x(), tmp.y(), tmp.z());
    return v;
}

/*!
    \since 5.5

    Returns the object/model coordinates of this vector initially in window
    coordinates using the model view matrix \a modelView, the projection matrix
    \a projection and the viewport dimensions \a viewport.

    When transforming from clip to normalized space, a division by the w
    component of the vector components takes place. To prevent dividing by 0 if
    w equals to 0, it is set to 1.

    \note y coordinates in \a viewport should use OpenGL orientation. OpenGL
    expects the bottom to be 0 whereas for Qt top is 0.

    \sa project()
 */
QVector3Dd QVector3Dd::unproject(const QMatrix4x4 &modelView, const QMatrix4x4 &projection, const QRect &viewport) const
{
    QMatrix4x4 inverse = QMatrix4x4( projection * modelView ).inverted();

    QVector4D tmp(xp, yp, zp, 1.0f);
    tmp.setX((tmp.x() - qreal(viewport.x())) / qreal(viewport.width()));
    tmp.setY((tmp.y() - qreal(viewport.y())) / qreal(viewport.height()));
    tmp = tmp * 2.0f - QVector4D(1.0f, 1.0f, 1.0f, 1.0f);

    QVector4D obj = inverse * tmp;
    if (qFuzzyIsNull(obj.w()))
        obj.setW(1.0f);
    obj /= obj.w();
    QVector3Dd v(obj.toVector3D());
    return v;
}

/*!
    \since 5.1

    Returns the distance from this vertex to a point defined by
    the vertex \a point.

    \sa distanceToPlane(), distanceToLine()
*/
qreal QVector3Dd::distanceToPoint(const QVector3Dd& point) const
{
    return (*this - point).length();
}

/*!
    Returns the distance from this vertex to a plane defined by
    the vertex \a plane and a \a normal unit vector.  The \a normal
    parameter is assumed to have been normalized to a unit vector.

    The return value will be negative if the vertex is below the plane,
    or zero if it is on the plane.

    \sa normal(), distanceToLine()
*/
qreal QVector3Dd::distanceToPlane
        (const QVector3Dd& plane, const QVector3Dd& normal) const
{
    return dotProduct(*this - plane, normal);
}

/*!
    \overload

    Returns the distance from this vertex a plane defined by
    the vertices \a plane1, \a plane2 and \a plane3.

    The return value will be negative if the vertex is below the plane,
    or zero if it is on the plane.

    The two vectors that define the plane are \a plane2 - \a plane1
    and \a plane3 - \a plane1.

    \sa normal(), distanceToLine()
*/
qreal QVector3Dd::distanceToPlane
    (const QVector3Dd& plane1, const QVector3Dd& plane2, const QVector3Dd& plane3) const
{
    QVector3Dd n = normal(plane2 - plane1, plane3 - plane1);
    return dotProduct(*this - plane1, n);
}

/*!
    Returns the distance that this vertex is from a line defined
    by \a point and the unit vector \a direction.

    If \a direction is a null vector, then it does not define a line.
    In that case, the distance from \a point to this vertex is returned.

    \sa distanceToPlane()
*/
qreal QVector3Dd::distanceToLine
        (const QVector3Dd& point, const QVector3Dd& direction) const
{
    if (direction.isNull())
        return (*this - point).length();
    QVector3Dd p = point + dotProduct(*this - point, direction) * direction;
    return (*this - p).length();
}

/*!
    \fn bool operator==(const QVector3Dd &v1, const QVector3Dd &v2)
    \relates QVector3Dd

    Returns \c true if \a v1 is equal to \a v2; otherwise returns \c false.
    This operator uses an exact qrealing-point comparison.
*/

/*!
    \fn bool operator!=(const QVector3Dd &v1, const QVector3Dd &v2)
    \relates QVector3Dd

    Returns \c true if \a v1 is not equal to \a v2; otherwise returns \c false.
    This operator uses an exact qrealing-point comparison.
*/

/*!
    \fn const QVector3Dd operator+(const QVector3Dd &v1, const QVector3Dd &v2)
    \relates QVector3Dd

    Returns a QVector3Dd object that is the sum of the given vectors, \a v1
    and \a v2; each component is added separately.

    \sa QVector3Dd::operator+=()
*/

/*!
    \fn const QVector3Dd operator-(const QVector3Dd &v1, const QVector3Dd &v2)
    \relates QVector3Dd

    Returns a QVector3Dd object that is formed by subtracting \a v2 from \a v1;
    each component is subtracted separately.

    \sa QVector3Dd::operator-=()
*/

/*!
    \fn const QVector3Dd operator*(qreal factor, const QVector3Dd &vector)
    \relates QVector3Dd

    Returns a copy of the given \a vector,  multiplied by the given \a factor.

    \sa QVector3Dd::operator*=()
*/

/*!
    \fn const QVector3Dd operator*(const QVector3Dd &vector, qreal factor)
    \relates QVector3Dd

    Returns a copy of the given \a vector,  multiplied by the given \a factor.

    \sa QVector3Dd::operator*=()
*/

/*!
    \fn const QVector3Dd operator*(const QVector3Dd &v1, const QVector3Dd& v2)
    \relates QVector3Dd

    Multiplies the components of \a v1 by the corresponding components in \a v2.

    Note: this is not the same as the crossProduct() of \a v1 and \a v2.

    \sa QVector3Dd::crossProduct()
*/

/*!
    \fn const QVector3Dd operator-(const QVector3Dd &vector)
    \relates QVector3Dd
    \overload

    Returns a QVector3Dd object that is formed by changing the sign of
    all three components of the given \a vector.

    Equivalent to \c {QVector3Dd(0,0,0) - vector}.
*/

/*!
    \fn const QVector3Dd operator/(const QVector3Dd &vector, qreal divisor)
    \relates QVector3Dd

    Returns the QVector3Dd object formed by dividing all three components of
    the given \a vector by the given \a divisor.

    \sa QVector3Dd::operator/=()
*/

/*!
    \fn const QVector3Dd operator/(const QVector3Dd &vector, const QVector3Dd &divisor)
    \relates QVector3Dd
    \since 5.5

    Returns the QVector3Dd object formed by dividing components of the given
    \a vector by a respective components of the given \a divisor.

    \sa QVector3Dd::operator/=()
*/

/*!
    \fn bool qFuzzyCompare(const QVector3Dd& v1, const QVector3Dd& v2)
    \relates QVector3Dd

    Returns \c true if \a v1 and \a v2 are equal, allowing for a small
    fuzziness factor for qrealing-point comparisons; false otherwise.
*/

QVector3D QVector3Dd::toVector3D() const
{
    return QVector3D(xp, yp, zp);
}

QVector2Dd QVector3Dd::toVector2Dd() const
{
    return QVector2Dd(xp, yp);
}

#ifndef QT_NO_VECTOR2D

/*!
    Returns the 2D vector form of this 3D vector, dropping the z coordinate.

    \sa toVector4D(), toPoint()
*/
QVector2D QVector3Dd::toVector2D() const
{
    return QVector2D(xp, yp);
}

#endif

#ifndef QT_NO_VECTOR4D

/*!
    Returns the 4D form of this 3D vector, with the w coordinate set to zero.

    \sa toVector2D(), toPoint()
*/
QVector4D QVector3Dd::toVector4D() const
{
    return QVector4D(xp, yp, zp, 0.0f);
}

#endif

/*!
    \fn QPoint QVector3Dd::toPoint() const

    Returns the QPoint form of this 3D vector. The z coordinate
    is dropped.

    \sa toPointF(), toVector2D()
*/

/*!
    \fn QPointF QVector3Dd::toPointF() const

    Returns the QPointF form of this 3D vector. The z coordinate
    is dropped.

    \sa toPoint(), toVector2D()
*/

/*!
    Returns the 3D vector as a QVariant.
*/
QVector3Dd::operator QVariant() const
{
    return QVariant(QVariant::Vector3D, this);
}

/*!
    Returns the length of the vector from the origin.

    \sa lengthSquared(), normalized()
*/
qreal QVector3Dd::length() const
{
    // Need some extra precision if the length is very small.
    double len = double(xp) * double(xp) +
                 double(yp) * double(yp) +
                 double(zp) * double(zp);
    return qreal(std::sqrt(len));
}

/*!
    Returns the squared length of the vector from the origin.
    This is equivalent to the dot product of the vector with itself.

    \sa length(), dotProduct()
*/
qreal QVector3Dd::lengthSquared() const
{
    return xp * xp + yp * yp + zp * zp;
}

#ifndef QT_NO_DEBUG_STREAM

QDebug operator<<(QDebug dbg, const QVector3Dd &vector)
{
    QDebugStateSaver saver(dbg);
    dbg.nospace() << "QVector3Dd("
        << vector.x() << ", " << vector.y() << ", " << vector.z() << ')';
    return dbg;
}

#endif

#ifndef QT_NO_DATASTREAM

/*!
    \fn QDataStream &operator<<(QDataStream &stream, const QVector3Dd &vector)
    \relates QVector3Dd

    Writes the given \a vector to the given \a stream and returns a
    reference to the stream.

    \sa {Serializing Qt Data Types}
*/

QDataStream &operator<<(QDataStream &stream, const QVector3Dd &vector)
{
    stream << vector.x() << vector.y() << vector.z();
    return stream;
}

/*!
    \fn QDataStream &operator>>(QDataStream &stream, QVector3Dd &vector)
    \relates QVector3Dd

    Reads a 3D vector from the given \a stream into the given \a vector
    and returns a reference to the stream.

    \sa {Serializing Qt Data Types}
*/

QDataStream &operator>>(QDataStream &stream, QVector3Dd &vector)
{
    qreal x, y, z;
    stream >> x;
    stream >> y;
    stream >> z;
    vector.setX(x);
    vector.setY(y);
    vector.setZ(z);
    return stream;
}

#endif // QT_NO_DATASTREAM

#endif // QT_NO_VECTOR3D

QT_END_NAMESPACE
