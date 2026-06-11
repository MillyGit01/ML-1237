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

#ifndef QVector2Dd_H
#define QVector2Dd_H

#include <QtGui/qtguiglobal.h>
#include <QtCore/qpoint.h>
#include <QtCore/qmetatype.h>

QT_BEGIN_NAMESPACE


class QVector3D;
class QVector4D;
class QVariant;

#ifndef QT_NO_VECTOR2D

class Q_GUI_EXPORT QVector2Dd
{
public:
    Q_DECL_CONSTEXPR QVector2Dd();
    explicit QVector2Dd(Qt::Initialization) {}
    Q_DECL_CONSTEXPR QVector2Dd(qreal xpos, qreal ypos);
    Q_DECL_CONSTEXPR explicit QVector2Dd(const QPoint& point);
    Q_DECL_CONSTEXPR explicit QVector2Dd(const QPointF& point);
#ifndef QT_NO_VECTOR3D
    explicit QVector2Dd(const QVector3D& vector);
#endif
#ifndef QT_NO_VECTOR4D
    explicit QVector2Dd(const QVector4D& vector);
#endif

    bool isNull() const;

    Q_DECL_CONSTEXPR qreal x() const;
    Q_DECL_CONSTEXPR qreal y() const;

    void setX(qreal x);
    void setY(qreal y);

    qreal &operator[](int i);
    qreal operator[](int i) const;

    qreal length() const;
    qreal lengthSquared() const; //In Qt 6 convert to inline and constexpr

    Q_REQUIRED_RESULT QVector2Dd normalized() const;
    void normalize();

    qreal distanceToPoint(const QVector2Dd &point) const;
    qreal distanceToLine(const QVector2Dd& point, const QVector2Dd& direction) const;

    QVector2Dd &operator+=(const QVector2Dd &vector);
    QVector2Dd &operator-=(const QVector2Dd &vector);
    QVector2Dd &operator*=(qreal factor);
    QVector2Dd &operator*=(const QVector2Dd &vector);
    QVector2Dd &operator/=(qreal divisor);
    inline QVector2Dd &operator/=(const QVector2Dd &vector);

    static qreal dotProduct(const QVector2Dd& v1, const QVector2Dd& v2); //In Qt 6 convert to inline and constexpr

    Q_DECL_CONSTEXPR friend inline bool operator==(const QVector2Dd &v1, const QVector2Dd &v2);
    Q_DECL_CONSTEXPR friend inline bool operator!=(const QVector2Dd &v1, const QVector2Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector2Dd operator+(const QVector2Dd &v1, const QVector2Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector2Dd operator-(const QVector2Dd &v1, const QVector2Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector2Dd operator*(qreal factor, const QVector2Dd &vector);
    Q_DECL_CONSTEXPR friend inline const QVector2Dd operator*(const QVector2Dd &vector, qreal factor);
    Q_DECL_CONSTEXPR friend inline const QVector2Dd operator*(const QVector2Dd &v1, const QVector2Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector2Dd operator-(const QVector2Dd &vector);
    Q_DECL_CONSTEXPR friend inline const QVector2Dd operator/(const QVector2Dd &vector, qreal divisor);
    Q_DECL_CONSTEXPR friend inline const QVector2Dd operator/(const QVector2Dd &vector, const QVector2Dd &divisor);

    Q_DECL_CONSTEXPR friend inline bool qFuzzyCompare(const QVector2Dd& v1, const QVector2Dd& v2);

#ifndef QT_NO_VECTOR3D
    QVector3D toVector3D() const;
#endif
#ifndef QT_NO_VECTOR4D
    QVector4D toVector4D() const;
#endif

    Q_DECL_CONSTEXPR QPoint toPoint() const;
    Q_DECL_CONSTEXPR QPointF toPointF() const;

    operator QVariant() const;

private:
    qreal xp, yp;

    friend class QVector3D;
    friend class QVector4D;
};

Q_DECLARE_TYPEINFO(QVector2Dd, Q_PRIMITIVE_TYPE);

Q_DECL_CONSTEXPR inline QVector2Dd::QVector2Dd() : xp(0.0f), yp(0.0f) {}

Q_DECL_CONSTEXPR inline QVector2Dd::QVector2Dd(qreal xpos, qreal ypos) : xp(xpos), yp(ypos) {}

Q_DECL_CONSTEXPR inline QVector2Dd::QVector2Dd(const QPoint& point) : xp(point.x()), yp(point.y()) {}

Q_DECL_CONSTEXPR inline QVector2Dd::QVector2Dd(const QPointF& point) : xp(point.x()), yp(point.y()) {}

inline bool QVector2Dd::isNull() const
{
    return qIsNull(xp) && qIsNull(yp);
}

Q_DECL_CONSTEXPR inline qreal QVector2Dd::x() const { return xp; }
Q_DECL_CONSTEXPR inline qreal QVector2Dd::y() const { return yp; }

inline void QVector2Dd::setX(qreal aX) { xp = aX; }
inline void QVector2Dd::setY(qreal aY) { yp = aY; }

inline qreal &QVector2Dd::operator[](int i)
{
    Q_ASSERT(uint(i) < 2u);
    return *(&xp + i);
}

inline qreal QVector2Dd::operator[](int i) const
{
    Q_ASSERT(uint(i) < 2u);
    return *(&xp + i);
}

inline QVector2Dd &QVector2Dd::operator+=(const QVector2Dd &vector)
{
    xp += vector.xp;
    yp += vector.yp;
    return *this;
}

inline QVector2Dd &QVector2Dd::operator-=(const QVector2Dd &vector)
{
    xp -= vector.xp;
    yp -= vector.yp;
    return *this;
}

inline QVector2Dd &QVector2Dd::operator*=(qreal factor)
{
    xp *= factor;
    yp *= factor;
    return *this;
}

inline QVector2Dd &QVector2Dd::operator*=(const QVector2Dd &vector)
{
    xp *= vector.xp;
    yp *= vector.yp;
    return *this;
}

inline QVector2Dd &QVector2Dd::operator/=(qreal divisor)
{
    xp /= divisor;
    yp /= divisor;
    return *this;
}

inline QVector2Dd &QVector2Dd::operator/=(const QVector2Dd &vector)
{
    xp /= vector.xp;
    yp /= vector.yp;
    return *this;
}

QT_WARNING_PUSH
QT_WARNING_DISABLE_CLANG("-Wqreal-equal")
//QT_WARNING_DISABLE_GCC("-Wqreal-equal")
Q_DECL_CONSTEXPR inline bool operator==(const QVector2Dd &v1, const QVector2Dd &v2)
{
    return v1.xp == v2.xp && v1.yp == v2.yp;
}

Q_DECL_CONSTEXPR inline bool operator!=(const QVector2Dd &v1, const QVector2Dd &v2)
{
    return v1.xp != v2.xp || v1.yp != v2.yp;
}
QT_WARNING_POP

Q_DECL_CONSTEXPR inline const QVector2Dd operator+(const QVector2Dd &v1, const QVector2Dd &v2)
{
    return QVector2Dd(v1.xp + v2.xp, v1.yp + v2.yp);
}

Q_DECL_CONSTEXPR inline const QVector2Dd operator-(const QVector2Dd &v1, const QVector2Dd &v2)
{
    return QVector2Dd(v1.xp - v2.xp, v1.yp - v2.yp);
}

Q_DECL_CONSTEXPR inline const QVector2Dd operator*(qreal factor, const QVector2Dd &vector)
{
    return QVector2Dd(vector.xp * factor, vector.yp * factor);
}

Q_DECL_CONSTEXPR inline const QVector2Dd operator*(const QVector2Dd &vector, qreal factor)
{
    return QVector2Dd(vector.xp * factor, vector.yp * factor);
}

Q_DECL_CONSTEXPR inline const QVector2Dd operator*(const QVector2Dd &v1, const QVector2Dd &v2)
{
    return QVector2Dd(v1.xp * v2.xp, v1.yp * v2.yp);
}

Q_DECL_CONSTEXPR inline const QVector2Dd operator-(const QVector2Dd &vector)
{
    return QVector2Dd(-vector.xp, -vector.yp);
}

Q_DECL_CONSTEXPR inline const QVector2Dd operator/(const QVector2Dd &vector, qreal divisor)
{
    return QVector2Dd(vector.xp / divisor, vector.yp / divisor);
}

Q_DECL_CONSTEXPR inline const QVector2Dd operator/(const QVector2Dd &vector, const QVector2Dd &divisor)
{
    return QVector2Dd(vector.xp / divisor.xp, vector.yp / divisor.yp);
}

Q_DECL_CONSTEXPR inline bool qFuzzyCompare(const QVector2Dd& v1, const QVector2Dd& v2)
{
    return qFuzzyCompare(v1.xp, v2.xp) && qFuzzyCompare(v1.yp, v2.yp);
}

Q_DECL_CONSTEXPR inline QPoint QVector2Dd::toPoint() const
{
    return QPoint(qRound(xp), qRound(yp));
}

Q_DECL_CONSTEXPR inline QPointF QVector2Dd::toPointF() const
{
    return QPointF(qreal(xp), qreal(yp));
}

#ifndef QT_NO_DEBUG_STREAM
Q_GUI_EXPORT QDebug operator<<(QDebug dbg, const QVector2Dd &vector);
#endif

#ifndef QT_NO_DATASTREAM
Q_GUI_EXPORT QDataStream &operator<<(QDataStream &, const QVector2Dd &);
Q_GUI_EXPORT QDataStream &operator>>(QDataStream &, QVector2Dd &);
#endif

#endif

QT_END_NAMESPACE

#endif
