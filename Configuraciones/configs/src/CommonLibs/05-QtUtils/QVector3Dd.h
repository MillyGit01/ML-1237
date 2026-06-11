/********************************************************************
============================================================================
 Name        : QVectpr3Dd.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 06/10/2018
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
#ifndef QVector3Ddd_H
#define QVector3Ddd_H

#include <QtGui/qtguiglobal.h>
#include <QtCore/qpoint.h>
#include <QtCore/qmetatype.h>

QT_BEGIN_NAMESPACE


class QMatrix4x4;
class QVector2D;
class QVector2Dd;
class QVector3D;
class QVector4D;
class QVector4Dd;
class QRect;

#ifndef QT_NO_VECTOR3D

class Q_GUI_EXPORT QVector3Dd
{
public:
    Q_DECL_CONSTEXPR QVector3Dd();
    explicit QVector3Dd(Qt::Initialization) {}
    Q_DECL_CONSTEXPR QVector3Dd(qreal xpos, qreal ypos, qreal zpos) : xp(xpos), yp(ypos), zp(zpos) {}

    Q_DECL_CONSTEXPR explicit QVector3Dd(const QPoint& point);
    Q_DECL_CONSTEXPR explicit QVector3Dd(const QPointF& point);
    explicit QVector3Dd(const QVector3D& point);
    QVector3Dd(const QVector2Dd& vector);
    QVector3Dd(const QVector2Dd& vector, qreal zpos);
#ifndef QT_NO_VECTOR2D
    QVector3Dd(const QVector2D& vector);
    QVector3Dd(const QVector2D& vector, qreal zpos);
#endif
#ifndef QT_NO_VECTOR4D
    explicit QVector3Dd(const QVector4D& vector);
#endif

    bool isNull() const;

    Q_DECL_CONSTEXPR qreal x() const;
    Q_DECL_CONSTEXPR qreal y() const;
    Q_DECL_CONSTEXPR qreal z() const;

    void setX(qreal x);
    void setY(qreal y);
    void setZ(qreal z);

    qreal &operator[](int i);
    qreal operator[](int i) const;

    qreal length() const;
    qreal lengthSquared() const;

    QVector3Dd normalized() const;
    void normalize();

    QVector3Dd &operator+=(const QVector3Dd &vector);
    QVector3Dd &operator-=(const QVector3Dd &vector);
    QVector3Dd &operator*=(qreal factor);
    QVector3Dd &operator*=(const QVector3Dd& vector);
    QVector3Dd &operator/=(qreal divisor);
    inline QVector3Dd &operator/=(const QVector3Dd &vector);

    static qreal dotProduct(const QVector3Dd& v1, const QVector3Dd& v2); //In Qt 6 convert to inline and constexpr
    static QVector3Dd crossProduct(const QVector3Dd& v1, const QVector3Dd& v2); //in Qt 6 convert to inline and constexpr

    static QVector3Dd normal(const QVector3Dd& v1, const QVector3Dd& v2);
    static QVector3Dd normal
        (const QVector3Dd& v1, const QVector3Dd& v2, const QVector3Dd& v3);

    QVector3Dd project(const QMatrix4x4 &modelView, const QMatrix4x4 &projection, const QRect &viewport) const;
    QVector3Dd unproject(const QMatrix4x4 &modelView, const QMatrix4x4 &projection, const QRect &viewport) const;

    qreal distanceToPoint(const QVector3Dd& point) const;
    qreal distanceToPlane(const QVector3Dd& plane, const QVector3Dd& normal) const;
    qreal distanceToPlane(const QVector3Dd& plane1, const QVector3Dd& plane2, const QVector3Dd& plane3) const;
    qreal distanceToLine(const QVector3Dd& point, const QVector3Dd& direction) const;

    Q_DECL_CONSTEXPR friend inline bool operator==(const QVector3Dd &v1, const QVector3Dd &v2);
    Q_DECL_CONSTEXPR friend inline bool operator!=(const QVector3Dd &v1, const QVector3Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector3Dd operator+(const QVector3Dd &v1, const QVector3Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector3Dd operator-(const QVector3Dd &v1, const QVector3Dd &v2);
    Q_DECL_CONSTEXPR friend inline const QVector3Dd operator*(qreal factor, const QVector3Dd &vector);
    Q_DECL_CONSTEXPR friend inline const QVector3Dd operator*(const QVector3Dd &vector, qreal factor);
    Q_DECL_CONSTEXPR friend const QVector3Dd operator*(const QVector3Dd &v1, const QVector3Dd& v2);
    Q_DECL_CONSTEXPR friend inline const QVector3Dd operator-(const QVector3Dd &vector);
    Q_DECL_CONSTEXPR friend inline const QVector3Dd operator/(const QVector3Dd &vector, qreal divisor);
    Q_DECL_CONSTEXPR friend inline const QVector3Dd operator/(const QVector3Dd &vector, const QVector3Dd &divisor);

    Q_DECL_CONSTEXPR friend inline bool qFuzzyCompare(const QVector3Dd& v1, const QVector3Dd& v2);

    QVector2Dd toVector2Dd() const;

    QVector3D toVector3D() const;
#ifndef QT_NO_VECTOR2D
    QVector2D toVector2D() const;
#endif
#ifndef QT_NO_VECTOR4D
    QVector4D toVector4D() const;
#endif

    Q_DECL_CONSTEXPR QPoint toPoint() const;
    Q_DECL_CONSTEXPR QPointF toPointF() const;

    operator QVariant() const;

private:
    qreal xp, yp, zp;

    friend class QVector2D;
    friend class QVector4D;
#ifndef QT_NO_MATRIX4X4
    friend QVector3Dd operator*(const QVector3Dd& vector, const QMatrix4x4& matrix);
    friend QVector3Dd operator*(const QMatrix4x4& matrix, const QVector3Dd& vector);
#endif
};

Q_DECLARE_TYPEINFO(QVector3Dd, Q_PRIMITIVE_TYPE);

Q_DECL_CONSTEXPR inline QVector3Dd::QVector3Dd() : xp(0.0f), yp(0.0f), zp(0.0f) {}

Q_DECL_CONSTEXPR inline QVector3Dd::QVector3Dd(const QPoint& point) : xp(point.x()), yp(point.y()), zp(0.0f) {}

Q_DECL_CONSTEXPR inline QVector3Dd::QVector3Dd(const QPointF& point) : xp(point.x()), yp(point.y()), zp(0.0f) {}

inline bool QVector3Dd::isNull() const
{
    return qIsNull(xp) && qIsNull(yp) && qIsNull(zp);
}

Q_DECL_CONSTEXPR inline qreal QVector3Dd::x() const { return xp; }
Q_DECL_CONSTEXPR inline qreal QVector3Dd::y() const { return yp; }
Q_DECL_CONSTEXPR inline qreal QVector3Dd::z() const { return zp; }

inline void QVector3Dd::setX(qreal aX) { xp = aX; }
inline void QVector3Dd::setY(qreal aY) { yp = aY; }
inline void QVector3Dd::setZ(qreal aZ) { zp = aZ; }

inline qreal &QVector3Dd::operator[](int i)
{
    Q_ASSERT(uint(i) < 3u);
    return *(&xp + i);
}

inline qreal QVector3Dd::operator[](int i) const
{
    Q_ASSERT(uint(i) < 3u);
    return *(&xp + i);
}

inline QVector3Dd &QVector3Dd::operator+=(const QVector3Dd &vector)
{
    xp += vector.xp;
    yp += vector.yp;
    zp += vector.zp;
    return *this;
}

inline QVector3Dd &QVector3Dd::operator-=(const QVector3Dd &vector)
{
    xp -= vector.xp;
    yp -= vector.yp;
    zp -= vector.zp;
    return *this;
}

inline QVector3Dd &QVector3Dd::operator*=(qreal factor)
{
    xp *= factor;
    yp *= factor;
    zp *= factor;
    return *this;
}

inline QVector3Dd &QVector3Dd::operator*=(const QVector3Dd& vector)
{
    xp *= vector.xp;
    yp *= vector.yp;
    zp *= vector.zp;
    return *this;
}

inline QVector3Dd &QVector3Dd::operator/=(qreal divisor)
{
    xp /= divisor;
    yp /= divisor;
    zp /= divisor;
    return *this;
}

inline QVector3Dd &QVector3Dd::operator/=(const QVector3Dd &vector)
{
    xp /= vector.xp;
    yp /= vector.yp;
    zp /= vector.zp;
    return *this;
}

QT_WARNING_PUSH
QT_WARNING_DISABLE_CLANG("-Wqreal-equal")
//QT_WARNING_DISABLE_GCC("-Wqreal-equal")
Q_DECL_CONSTEXPR inline bool operator==(const QVector3Dd &v1, const QVector3Dd &v2)
{
    return v1.xp == v2.xp && v1.yp == v2.yp && v1.zp == v2.zp;
}

Q_DECL_CONSTEXPR inline bool operator!=(const QVector3Dd &v1, const QVector3Dd &v2)
{
    return v1.xp != v2.xp || v1.yp != v2.yp || v1.zp != v2.zp;
}
QT_WARNING_POP

Q_DECL_CONSTEXPR inline const QVector3Dd operator+(const QVector3Dd &v1, const QVector3Dd &v2)
{
    return QVector3Dd(v1.xp + v2.xp, v1.yp + v2.yp, v1.zp + v2.zp);
}

Q_DECL_CONSTEXPR inline const QVector3Dd operator-(const QVector3Dd &v1, const QVector3Dd &v2)
{
    return QVector3Dd(v1.xp - v2.xp, v1.yp - v2.yp, v1.zp - v2.zp);
}

Q_DECL_CONSTEXPR inline const QVector3Dd operator*(qreal factor, const QVector3Dd &vector)
{
    return QVector3Dd(vector.xp * factor, vector.yp * factor, vector.zp * factor);
}

Q_DECL_CONSTEXPR inline const QVector3Dd operator*(const QVector3Dd &vector, qreal factor)
{
    return QVector3Dd(vector.xp * factor, vector.yp * factor, vector.zp * factor);
}

Q_DECL_CONSTEXPR inline const QVector3Dd operator*(const QVector3Dd &v1, const QVector3Dd& v2)
{
    return QVector3Dd(v1.xp * v2.xp, v1.yp * v2.yp, v1.zp * v2.zp);
}

Q_DECL_CONSTEXPR inline const QVector3Dd operator-(const QVector3Dd &vector)
{
    return QVector3Dd(-vector.xp, -vector.yp, -vector.zp);
}

Q_DECL_CONSTEXPR inline const QVector3Dd operator/(const QVector3Dd &vector, qreal divisor)
{
    return QVector3Dd(vector.xp / divisor, vector.yp / divisor, vector.zp / divisor);
}

Q_DECL_CONSTEXPR inline const QVector3Dd operator/(const QVector3Dd &vector, const QVector3Dd &divisor)
{
    return QVector3Dd(vector.xp / divisor.xp, vector.yp / divisor.yp, vector.zp / divisor.zp);
}

Q_DECL_CONSTEXPR inline bool qFuzzyCompare(const QVector3Dd& v1, const QVector3Dd& v2)
{
    return qFuzzyCompare(v1.xp, v2.xp) &&
           qFuzzyCompare(v1.yp, v2.yp) &&
           qFuzzyCompare(v1.zp, v2.zp);
}

Q_DECL_CONSTEXPR inline QPoint QVector3Dd::toPoint() const
{
    return QPoint(qRound(xp), qRound(yp));
}

Q_DECL_CONSTEXPR inline QPointF QVector3Dd::toPointF() const
{
    return QPointF(qreal(xp), qreal(yp));
}

#ifndef QT_NO_DEBUG_STREAM
Q_GUI_EXPORT QDebug operator<<(QDebug dbg, const QVector3Dd &vector);
#endif

#ifndef QT_NO_DATASTREAM
Q_GUI_EXPORT QDataStream &operator<<(QDataStream &, const QVector3Dd &);
Q_GUI_EXPORT QDataStream &operator>>(QDataStream &, QVector3Dd &);
#endif

#endif

QT_END_NAMESPACE

#endif // QVector3Ddd_H
