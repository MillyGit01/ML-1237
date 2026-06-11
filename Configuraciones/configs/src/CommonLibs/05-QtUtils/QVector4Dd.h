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

#ifndef QVector4Dd_H
#define QVector4Dd_H

#include <QtGui/qtguiglobal.h>
#include <QtCore/qpoint.h>
#include <QtCore/qmetatype.h>

QT_BEGIN_NAMESPACE


class QMatrix4x4;
class QVector2Dd;
class QVector3Dd;
class QVector4D;

#ifndef QT_NO_VECTOR4D

class Q_GUI_EXPORT QVector4Dd
{
public:
    Q_DECL_CONSTEXPR QVector4Dd();
    explicit QVector4Dd(Qt::Initialization) {}
    Q_DECL_CONSTEXPR QVector4Dd(qreal xpos, qreal ypos, qreal zpos, qreal wpos);
    Q_DECL_CONSTEXPR explicit QVector4Dd(const QPoint& point);
    Q_DECL_CONSTEXPR explicit QVector4Dd(const QPointF& point);
    explicit QVector4Dd(const QVector4D& vector);
#ifndef QT_NO_VECTOR2D
    QVector4Dd(const QVector2Dd& vector);
    QVector4Dd(const QVector2Dd& vector, qreal zpos, qreal wpos);
#endif
#ifndef QT_NO_VECTOR3D
    QVector4Dd(const QVector3Dd& vector);
    QVector4Dd(const QVector3Dd& vector, qreal wpos);
#endif

    bool isNull() const;

    Q_DECL_CONSTEXPR qreal x() const;
    Q_DECL_CONSTEXPR qreal y() const;
    Q_DECL_CONSTEXPR qreal z() const;
    Q_DECL_CONSTEXPR qreal w() const;

    void setX(qreal x);
    void setY(qreal y);
    void setZ(qreal z);
    void setW(qreal w);

    qreal &operator[](int i);
    qreal operator[](int i) const;

    qreal length() const;
    qreal lengthSquared() const; //In Qt 6 convert to inline and constexpr

    Q_REQUIRED_RESULT QVector4Dd normalized() const;
    void normalize();

    QVector4Dd &operator+=(const QVector4Dd &vector);
    QVector4Dd &operator-=(const QVector4Dd &vector);
    QVector4Dd &operator*=(qreal factor);
    QVector4Dd &operator*=(const QVector4Dd &vector);
    QVector4Dd &operator/=(qreal divisor);
    inline QVector4Dd &operator/=(const QVector4Dd &vector);

    static qreal dotProduct(const QVector4Dd& v1, const QVector4Dd& v2); //In Qt 6 convert to inline and constexpr

    Q_DECL_CONSTEXPR friend inline bool operator==(const QVector4Dd &v1, const QVector4Dd &v2);
    Q_DECL_CONSTEXPR friend inline bool operator!=(const QVector4Dd &v1, const QVector4Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector4Dd operator+(const QVector4Dd &v1, const QVector4Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector4Dd operator-(const QVector4Dd &v1, const QVector4Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector4Dd operator*(qreal factor, const QVector4Dd &vector);
    Q_DECL_CONSTEXPR friend inline const QVector4Dd operator*(const QVector4Dd &vector, qreal factor);
    Q_DECL_CONSTEXPR friend inline const QVector4Dd operator*(const QVector4Dd &v1, const QVector4Dd& v2);
    Q_DECL_CONSTEXPR friend inline const QVector4Dd operator-(const QVector4Dd &vector);
    Q_DECL_CONSTEXPR friend inline const QVector4Dd operator/(const QVector4Dd &vector, qreal divisor);
    Q_DECL_CONSTEXPR friend inline const QVector4Dd operator/(const QVector4Dd &vector, const QVector4Dd &divisor);

    Q_DECL_CONSTEXPR friend inline bool qFuzzyCompare(const QVector4Dd& v1, const QVector4Dd& v2);

#ifndef QT_NO_VECTOR2D
    QVector2Dd toVector2D() const;
    QVector2Dd toVector2DAffine() const;
#endif
#ifndef QT_NO_VECTOR3D
    QVector3Dd toVector3D() const;
    QVector3Dd toVector3DAffine() const;
#endif

    Q_DECL_CONSTEXPR QPoint toPoint() const;
    Q_DECL_CONSTEXPR QPointF toPointF() const;

    operator QVariant() const;

private:
    qreal xp, yp, zp, wp;

    friend class QVector2Dd;
    friend class QVector3Dd;
#ifndef QT_NO_MATRIX4X4
    friend QVector4Dd operator*(const QVector4Dd& vector, const QMatrix4x4& matrix);
    friend QVector4Dd operator*(const QMatrix4x4& matrix, const QVector4Dd& vector);
#endif
};

Q_DECLARE_TYPEINFO(QVector4Dd, Q_PRIMITIVE_TYPE);

Q_DECL_CONSTEXPR inline QVector4Dd::QVector4Dd() : xp(0.0f), yp(0.0f), zp(0.0f), wp(0.0f) {}

Q_DECL_CONSTEXPR inline QVector4Dd::QVector4Dd(qreal xpos, qreal ypos, qreal zpos, qreal wpos) : xp(xpos), yp(ypos), zp(zpos), wp(wpos) {}

Q_DECL_CONSTEXPR inline QVector4Dd::QVector4Dd(const QPoint& point) : xp(point.x()), yp(point.y()), zp(0.0f), wp(0.0f) {}

Q_DECL_CONSTEXPR inline QVector4Dd::QVector4Dd(const QPointF& point) : xp(point.x()), yp(point.y()), zp(0.0f), wp(0.0f) {}

inline bool QVector4Dd::isNull() const
{
    return qIsNull(xp) && qIsNull(yp) && qIsNull(zp) && qIsNull(wp);
}

Q_DECL_CONSTEXPR inline qreal QVector4Dd::x() const { return xp; }
Q_DECL_CONSTEXPR inline qreal QVector4Dd::y() const { return yp; }
Q_DECL_CONSTEXPR inline qreal QVector4Dd::z() const { return zp; }
Q_DECL_CONSTEXPR inline qreal QVector4Dd::w() const { return wp; }

inline void QVector4Dd::setX(qreal aX) { xp = aX; }
inline void QVector4Dd::setY(qreal aY) { yp = aY; }
inline void QVector4Dd::setZ(qreal aZ) { zp = aZ; }
inline void QVector4Dd::setW(qreal aW) { wp = aW; }

inline qreal &QVector4Dd::operator[](int i)
{
    Q_ASSERT(uint(i) < 4u);
    return *(&xp + i);
}

inline qreal QVector4Dd::operator[](int i) const
{
    Q_ASSERT(uint(i) < 4u);
    return *(&xp + i);
}

inline QVector4Dd &QVector4Dd::operator+=(const QVector4Dd &vector)
{
    xp += vector.xp;
    yp += vector.yp;
    zp += vector.zp;
    wp += vector.wp;
    return *this;
}

inline QVector4Dd &QVector4Dd::operator-=(const QVector4Dd &vector)
{
    xp -= vector.xp;
    yp -= vector.yp;
    zp -= vector.zp;
    wp -= vector.wp;
    return *this;
}

inline QVector4Dd &QVector4Dd::operator*=(qreal factor)
{
    xp *= factor;
    yp *= factor;
    zp *= factor;
    wp *= factor;
    return *this;
}

inline QVector4Dd &QVector4Dd::operator*=(const QVector4Dd &vector)
{
    xp *= vector.xp;
    yp *= vector.yp;
    zp *= vector.zp;
    wp *= vector.wp;
    return *this;
}

inline QVector4Dd &QVector4Dd::operator/=(qreal divisor)
{
    xp /= divisor;
    yp /= divisor;
    zp /= divisor;
    wp /= divisor;
    return *this;
}

inline QVector4Dd &QVector4Dd::operator/=(const QVector4Dd &vector)
{
    xp /= vector.xp;
    yp /= vector.yp;
    zp /= vector.zp;
    wp /= vector.wp;
    return *this;
}

QT_WARNING_PUSH
QT_WARNING_DISABLE_CLANG("-Wqreal-equal")
//QT_WARNING_DISABLE_GCC("-Wqreal-equal")
Q_DECL_CONSTEXPR inline bool operator==(const QVector4Dd &v1, const QVector4Dd &v2)
{
    return v1.xp == v2.xp && v1.yp == v2.yp && v1.zp == v2.zp && v1.wp == v2.wp;
}

Q_DECL_CONSTEXPR inline bool operator!=(const QVector4Dd &v1, const QVector4Dd &v2)
{
    return v1.xp != v2.xp || v1.yp != v2.yp || v1.zp != v2.zp || v1.wp != v2.wp;
}
QT_WARNING_POP

Q_DECL_CONSTEXPR inline const QVector4Dd operator+(const QVector4Dd &v1, const QVector4Dd &v2)
{
    return QVector4Dd(v1.xp + v2.xp, v1.yp + v2.yp, v1.zp + v2.zp, v1.wp + v2.wp);
}

Q_DECL_CONSTEXPR inline const QVector4Dd operator-(const QVector4Dd &v1, const QVector4Dd &v2)
{
    return QVector4Dd(v1.xp - v2.xp, v1.yp - v2.yp, v1.zp - v2.zp, v1.wp - v2.wp);
}

Q_DECL_CONSTEXPR inline const QVector4Dd operator*(qreal factor, const QVector4Dd &vector)
{
    return QVector4Dd(vector.xp * factor, vector.yp * factor, vector.zp * factor, vector.wp * factor);
}

Q_DECL_CONSTEXPR inline const QVector4Dd operator*(const QVector4Dd &vector, qreal factor)
{
    return QVector4Dd(vector.xp * factor, vector.yp * factor, vector.zp * factor, vector.wp * factor);
}

Q_DECL_CONSTEXPR inline const QVector4Dd operator*(const QVector4Dd &v1, const QVector4Dd& v2)
{
    return QVector4Dd(v1.xp * v2.xp, v1.yp * v2.yp, v1.zp * v2.zp, v1.wp * v2.wp);
}

Q_DECL_CONSTEXPR inline const QVector4Dd operator-(const QVector4Dd &vector)
{
    return QVector4Dd(-vector.xp, -vector.yp, -vector.zp, -vector.wp);
}

Q_DECL_CONSTEXPR inline const QVector4Dd operator/(const QVector4Dd &vector, qreal divisor)
{
    return QVector4Dd(vector.xp / divisor, vector.yp / divisor, vector.zp / divisor, vector.wp / divisor);
}

Q_DECL_CONSTEXPR inline const QVector4Dd operator/(const QVector4Dd &vector, const QVector4Dd &divisor)
{
    return QVector4Dd(vector.xp / divisor.xp, vector.yp / divisor.yp, vector.zp / divisor.zp, vector.wp / divisor.wp);
}

Q_DECL_CONSTEXPR inline bool qFuzzyCompare(const QVector4Dd& v1, const QVector4Dd& v2)
{
    return qFuzzyCompare(v1.xp, v2.xp) &&
           qFuzzyCompare(v1.yp, v2.yp) &&
           qFuzzyCompare(v1.zp, v2.zp) &&
           qFuzzyCompare(v1.wp, v2.wp);
}

Q_DECL_CONSTEXPR inline QPoint QVector4Dd::toPoint() const
{
    return QPoint(qRound(xp), qRound(yp));
}

Q_DECL_CONSTEXPR inline QPointF QVector4Dd::toPointF() const
{
    return QPointF(qreal(xp), qreal(yp));
}

#ifndef QT_NO_DEBUG_STREAM
Q_GUI_EXPORT QDebug operator<<(QDebug dbg, const QVector4Dd &vector);
#endif

#ifndef QT_NO_DATASTREAM
Q_GUI_EXPORT QDataStream &operator<<(QDataStream &, const QVector4Dd &);
Q_GUI_EXPORT QDataStream &operator>>(QDataStream &, QVector4Dd &);
#endif

#endif

QT_END_NAMESPACE

#endif
