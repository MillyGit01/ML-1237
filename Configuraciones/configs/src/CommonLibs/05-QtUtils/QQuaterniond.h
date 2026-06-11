/****************************************************************************
**
** Copyright (C) 2016 The Qt Company Ltd.
** Contact: https://www.qt.io/licensing/
**
** This file is part of the QtGui module of the Qt Toolkit.
**
** $QT_BEGIN_LICENSE:LGPL$
** Commercial License Usage
** Licensees holding valid commercial Qt licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The Qt Company. For licensing terms
** and conditions see https://www.qt.io/terms-conditions. For further
** information use the contact form at https://www.qt.io/contact-us.
**
** GNU Lesser General Public License Usage
** Alternatively, this file may be used under the terms of the GNU Lesser
** General Public License version 3 as published by the Free Software
** Foundation and appearing in the file LICENSE.LGPL3 included in the
** packaging of this file. Please review the following information to
** ensure the GNU Lesser General Public License version 3 requirements
** will be met: https://www.gnu.org/licenses/lgpl-3.0.html.
**
** GNU General Public License Usage
** Alternatively, this file may be used under the terms of the GNU
** General Public License version 2.0 or (at your option) the GNU General
** Public license version 3 or any later version approved by the KDE Free
** Qt Foundation. The licenses are as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL2 and LICENSE.GPL3
** included in the packaging of this file. Please review the following
** information to ensure the GNU General Public License requirements will
** be met: https://www.gnu.org/licenses/gpl-2.0.html and
** https://www.gnu.org/licenses/gpl-3.0.html.
**
** $QT_END_LICENSE$
**
****************************************************************************/

#ifndef QQuaterniond_H
#define QQuaterniond_H

#include <QtGui/qtguiglobal.h>
#include <QtGui/qgenericmatrix.h>
#include "QVector3Dd.h"
#include "QVector4Dd.h"

QT_BEGIN_NAMESPACE


#ifndef QT_NO_QUATERNION

class QMatrix4x4;
class QVariant;

class Q_GUI_EXPORT QQuaterniond
{
public:
    QQuaterniond();
    explicit QQuaterniond(Qt::Initialization) {}
    QQuaterniond(qreal scalar, qreal xpos, qreal ypos, qreal zpos);
#ifndef QT_NO_VECTOR3D
    QQuaterniond(qreal scalar, const QVector3Dd& vector);
#endif
#ifndef QT_NO_VECTOR4D
    explicit QQuaterniond(const QVector4Dd& vector);
#endif

    bool isNull() const;
    bool isIdentity() const;

#ifndef QT_NO_VECTOR3D
    QVector3Dd vector() const;
    void setVector(const QVector3Dd& vector);
#endif
    void setVector(qreal x, qreal y, qreal z);

    qreal x() const;
    qreal y() const;
    qreal z() const;
    qreal scalar() const;

    void setX(qreal x);
    void setY(qreal y);
    void setZ(qreal z);
    void setScalar(qreal scalar);

    Q_DECL_CONSTEXPR static inline qreal dotProduct(const QQuaterniond &q1, const QQuaterniond &q2);

    qreal length() const;
    qreal lengthSquared() const;

    Q_REQUIRED_RESULT QQuaterniond normalized() const;
    void normalize();

    inline QQuaterniond inverted() const;

    Q_REQUIRED_RESULT QQuaterniond conjugated() const;
#if QT_DEPRECATED_SINCE(5, 5)
    Q_REQUIRED_RESULT QT_DEPRECATED QQuaterniond conjugate() const;
#endif

    QVector3Dd rotatedVector(const QVector3Dd& vector) const;

    QQuaterniond &operator+=(const QQuaterniond &quaternion);
    QQuaterniond &operator-=(const QQuaterniond &quaternion);
    QQuaterniond &operator*=(qreal factor);
    QQuaterniond &operator*=(const QQuaterniond &quaternion);
    QQuaterniond &operator/=(qreal divisor);

    friend inline bool operator==(const QQuaterniond &q1, const QQuaterniond &q2);
    friend inline bool operator!=(const QQuaterniond &q1, const QQuaterniond &q2);
    friend inline const QQuaterniond operator+(const QQuaterniond &q1, const QQuaterniond &q2);
    friend inline const QQuaterniond operator-(const QQuaterniond &q1, const QQuaterniond &q2);
    friend inline const QQuaterniond operator*(qreal factor, const QQuaterniond &quaternion);
    friend inline const QQuaterniond operator*(const QQuaterniond &quaternion, qreal factor);
    friend inline const QQuaterniond operator*(const QQuaterniond &q1, const QQuaterniond& q2);
    friend inline const QQuaterniond operator-(const QQuaterniond &quaternion);
    friend inline const QQuaterniond operator/(const QQuaterniond &quaternion, qreal divisor);

    friend inline bool qFuzzyCompare(const QQuaterniond& q1, const QQuaterniond& q2);

#ifndef QT_NO_VECTOR4D
    QVector4Dd toVector4D() const;
#endif

    operator QVariant() const;

#ifndef QT_NO_VECTOR3D
    inline void getAxisAndAngle(QVector3Dd *axis, qreal *angle) const;
    static QQuaterniond fromAxisAndAngle(const QVector3Dd& axis, qreal angle);
#endif
    void getAxisAndAngle(qreal *x, qreal *y, qreal *z, qreal *angle) const;
    static QQuaterniond fromAxisAndAngle
            (qreal x, qreal y, qreal z, qreal angle);

#ifndef QT_NO_VECTOR3D
    inline QVector3Dd toEulerAngles() const;
    static inline QQuaterniond fromEulerAngles(const QVector3Dd &eulerAngles);
#endif
    void getEulerAngles(qreal *pitch, qreal *yaw, qreal *roll) const;
    static QQuaterniond fromEulerAngles(qreal pitch, qreal yaw, qreal roll);

    QMatrix3x3 toRotationMatrix() const;
    static QQuaterniond fromRotationMatrix(const QMatrix3x3 &rot3x3);

#ifndef QT_NO_VECTOR3D
    void getAxes(QVector3Dd *xAxis, QVector3Dd *yAxis, QVector3Dd *zAxis) const;
    static QQuaterniond fromAxes(const QVector3Dd &xAxis, const QVector3Dd &yAxis, const QVector3Dd &zAxis);

    static QQuaterniond fromDirection(const QVector3Dd &direction, const QVector3Dd &up);

    static QQuaterniond rotationTo(const QVector3Dd &from, const QVector3Dd &to);
#endif

    static QQuaterniond slerp
        (const QQuaterniond& q1, const QQuaterniond& q2, qreal t);
    static QQuaterniond nlerp
        (const QQuaterniond& q1, const QQuaterniond& q2, qreal t);

private:
    qreal wp, xp, yp, zp;
};

Q_DECLARE_TYPEINFO(QQuaterniond, Q_MOVABLE_TYPE);

inline QQuaterniond::QQuaterniond() : wp(1.0), xp(0.0), yp(0.0), zp(0.0) {}

inline QQuaterniond::QQuaterniond(qreal aScalar, qreal xpos, qreal ypos, qreal zpos) : wp(aScalar), xp(xpos), yp(ypos), zp(zpos) {}

QT_WARNING_PUSH
QT_WARNING_DISABLE_CLANG("-Wqreal-equal")
//QT_WARNING_DISABLE_GCC("-Wqreal-equal")
inline bool QQuaterniond::isNull() const
{
    return wp == 0.0 && xp == 0.0 && yp == 0.0 && zp == 0.0;
}

inline bool QQuaterniond::isIdentity() const
{
    return wp == 1.0 && xp == 0.0 && yp == 0.0 && zp == 0.0;
}

inline bool operator==(const QQuaterniond &q1, const QQuaterniond &q2)
{
    return q1.wp == q2.wp && q1.xp == q2.xp && q1.yp == q2.yp && q1.zp == q2.zp;
}
QT_WARNING_POP

inline qreal QQuaterniond::x() const { return xp; }
inline qreal QQuaterniond::y() const { return yp; }
inline qreal QQuaterniond::z() const { return zp; }
inline qreal QQuaterniond::scalar() const { return wp; }

inline void QQuaterniond::setX(qreal aX) { xp = aX; }
inline void QQuaterniond::setY(qreal aY) { yp = aY; }
inline void QQuaterniond::setZ(qreal aZ) { zp = aZ; }
inline void QQuaterniond::setScalar(qreal aScalar) { wp = aScalar; }

Q_DECL_CONSTEXPR inline qreal QQuaterniond::dotProduct(const QQuaterniond &q1, const QQuaterniond &q2)
{
    return q1.wp * q2.wp + q1.xp * q2.xp + q1.yp * q2.yp + q1.zp * q2.zp;
}

inline QQuaterniond QQuaterniond::inverted() const
{
    // Need some extra precision if the length is very small.
    double len = double(wp) * double(wp) +
                 double(xp) * double(xp) +
                 double(yp) * double(yp) +
                 double(zp) * double(zp);
    if (!qFuzzyIsNull(len))
        return QQuaterniond(double(wp) / len, double(-xp) / len,
                           double(-yp) / len, double(-zp) / len);
    return QQuaterniond(0.0, 0.0, 0.0, 0.0);
}

inline QQuaterniond QQuaterniond::conjugated() const
{
    return QQuaterniond(wp, -xp, -yp, -zp);
}

#if QT_DEPRECATED_SINCE(5, 5)
inline QQuaterniond QQuaterniond::conjugate() const
{
    return conjugated();
}
#endif

inline QQuaterniond &QQuaterniond::operator+=(const QQuaterniond &quaternion)
{
    wp += quaternion.wp;
    xp += quaternion.xp;
    yp += quaternion.yp;
    zp += quaternion.zp;
    return *this;
}

inline QQuaterniond &QQuaterniond::operator-=(const QQuaterniond &quaternion)
{
    wp -= quaternion.wp;
    xp -= quaternion.xp;
    yp -= quaternion.yp;
    zp -= quaternion.zp;
    return *this;
}

inline QQuaterniond &QQuaterniond::operator*=(qreal factor)
{
    wp *= factor;
    xp *= factor;
    yp *= factor;
    zp *= factor;
    return *this;
}

inline const QQuaterniond operator*(const QQuaterniond &q1, const QQuaterniond& q2)
{
    qreal yy = (q1.wp - q1.yp) * (q2.wp + q2.zp);
    qreal zz = (q1.wp + q1.yp) * (q2.wp - q2.zp);
    qreal ww = (q1.zp + q1.xp) * (q2.xp + q2.yp);
    qreal xx = ww + yy + zz;
    qreal qq = 0.5 * (xx + (q1.zp - q1.xp) * (q2.xp - q2.yp));

    qreal w = qq - ww + (q1.zp - q1.yp) * (q2.yp - q2.zp);
    qreal x = qq - xx + (q1.xp + q1.wp) * (q2.xp + q2.wp);
    qreal y = qq - yy + (q1.wp - q1.xp) * (q2.yp + q2.zp);
    qreal z = qq - zz + (q1.zp + q1.yp) * (q2.wp - q2.xp);

    return QQuaterniond(w, x, y, z);
}

inline QQuaterniond &QQuaterniond::operator*=(const QQuaterniond &quaternion)
{
    *this = *this * quaternion;
    return *this;
}

inline QQuaterniond &QQuaterniond::operator/=(qreal divisor)
{
    wp /= divisor;
    xp /= divisor;
    yp /= divisor;
    zp /= divisor;
    return *this;
}

inline bool operator!=(const QQuaterniond &q1, const QQuaterniond &q2)
{
    return !operator==(q1, q2);
}

inline const QQuaterniond operator+(const QQuaterniond &q1, const QQuaterniond &q2)
{
    return QQuaterniond(q1.wp + q2.wp, q1.xp + q2.xp, q1.yp + q2.yp, q1.zp + q2.zp);
}

inline const QQuaterniond operator-(const QQuaterniond &q1, const QQuaterniond &q2)
{
    return QQuaterniond(q1.wp - q2.wp, q1.xp - q2.xp, q1.yp - q2.yp, q1.zp - q2.zp);
}

inline const QQuaterniond operator*(qreal factor, const QQuaterniond &quaternion)
{
    return QQuaterniond(quaternion.wp * factor, quaternion.xp * factor, quaternion.yp * factor, quaternion.zp * factor);
}

inline const QQuaterniond operator*(const QQuaterniond &quaternion, qreal factor)
{
    return QQuaterniond(quaternion.wp * factor, quaternion.xp * factor, quaternion.yp * factor, quaternion.zp * factor);
}

inline const QQuaterniond operator-(const QQuaterniond &quaternion)
{
    return QQuaterniond(-quaternion.wp, -quaternion.xp, -quaternion.yp, -quaternion.zp);
}

inline const QQuaterniond operator/(const QQuaterniond &quaternion, qreal divisor)
{
    return QQuaterniond(quaternion.wp / divisor, quaternion.xp / divisor, quaternion.yp / divisor, quaternion.zp / divisor);
}

inline bool qFuzzyCompare(const QQuaterniond& q1, const QQuaterniond& q2)
{
    return qFuzzyCompare(q1.wp, q2.wp) &&
           qFuzzyCompare(q1.xp, q2.xp) &&
           qFuzzyCompare(q1.yp, q2.yp) &&
           qFuzzyCompare(q1.zp, q2.zp);
}

#ifndef QT_NO_VECTOR3D

inline QQuaterniond::QQuaterniond(qreal aScalar, const QVector3Dd& aVector)
    : wp(aScalar), xp(aVector.x()), yp(aVector.y()), zp(aVector.z()) {}

inline void QQuaterniond::setVector(const QVector3Dd& aVector)
{
    xp = aVector.x();
    yp = aVector.y();
    zp = aVector.z();
}

inline QVector3Dd QQuaterniond::vector() const
{
    return QVector3Dd(xp, yp, zp);
}

inline QVector3Dd operator*(const QQuaterniond &quaternion, const QVector3Dd &vec)
{
    return quaternion.rotatedVector(vec);
}

inline void QQuaterniond::getAxisAndAngle(QVector3Dd *axis, qreal *angle) const
{
    qreal aX, aY, aZ;
    getAxisAndAngle(&aX, &aY, &aZ, angle);
    *axis = QVector3Dd(aX, aY, aZ);
}

inline QVector3Dd QQuaterniond::toEulerAngles() const
{
    qreal pitch, yaw, roll;
    getEulerAngles(&pitch, &yaw, &roll);
    return QVector3Dd(pitch, yaw, roll);
}

inline QQuaterniond QQuaterniond::fromEulerAngles(const QVector3Dd &eulerAngles)
{
    return QQuaterniond::fromEulerAngles(eulerAngles.x(), eulerAngles.y(), eulerAngles.z());
}

#endif

inline void QQuaterniond::setVector(qreal aX, qreal aY, qreal aZ)
{
    xp = aX;
    yp = aY;
    zp = aZ;
}

#ifndef QT_NO_VECTOR4D

inline QQuaterniond::QQuaterniond(const QVector4Dd& aVector)
    : wp(aVector.w()), xp(aVector.x()), yp(aVector.y()), zp(aVector.z()) {}

inline QVector4Dd QQuaterniond::toVector4D() const
{
    return QVector4Dd(xp, yp, zp, wp);
}

#endif

#ifndef QT_NO_DEBUG_STREAM
Q_GUI_EXPORT QDebug operator<<(QDebug dbg, const QQuaterniond &q);
#endif

#ifndef QT_NO_DATASTREAM
Q_GUI_EXPORT QDataStream &operator<<(QDataStream &, const QQuaterniond &);
Q_GUI_EXPORT QDataStream &operator>>(QDataStream &, QQuaterniond &);
#endif

#endif

QT_END_NAMESPACE

#endif
