/********************************************************************
============================================================================
 Name        : Maths/MinMaxCircleFitting.cpp
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 2018-03-25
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
#include "MinMaxCircleFitting.h"
#include "Common.h"
#include <QQuaternion>
#include <QtMath>
#include <CGAL/Exact_predicates_exact_constructions_kernel.h>
#include <CGAL/Min_circle_2.h>
#include <CGAL/Min_circle_2_traits_2.h>
#include <CGAL/Point_2.h>
#include <CGAL/Cartesian.h>
#include <CGAL/Projection_traits_xy_3.h>
#include <CGAL/Delaunay_triangulation_2.h>

typedef CGAL::Exact_predicates_exact_constructions_kernel K;
typedef CGAL::Min_circle_2_traits_2<K>  Traits;
typedef CGAL::Min_circle_2<Traits>      Min_circle;
typedef CGAL::Delaunay_triangulation_2<K> Delaunay;
typedef Delaunay::Face_iterator Face_iterator;

typedef K::Point_2 Point;

MinMaxCircleFitting::MinMaxCircleFitting()
{

}

int MinMaxCircleFitting::CirculoCircunscrito(QVector<realValueNrUtil> &x, QVector<realValueNrUtil> &y, QVector2D &centerIO, double &radiusIO)
{
    /// 2-ROTAR TODOS LOS PUNTOS SEGÚN LA ROTACIÓN ANTERIOR
    int nPtos = x.count();
    Point *ptos = new Point[nPtos];
    realValueNrUtil *xp = x.data();
    realValueNrUtil *yp = y.data();
    Point *ptmp=ptos;
    for(int k = 0; k < nPtos; ptmp++, xp++, yp++, k++)
    {
        (*ptmp) = Point(*xp, *yp);
    }

    Min_circle mc1(ptos, ptos+nPtos, true);
    Point c = mc1.circle().center();
    centerIO = QVector2D(CGAL::to_double(c.x()), CGAL::to_double(c.y()));

    radiusIO = CGAL::to_double(mc1.circle().squared_radius());
    radiusIO = qSqrt(radiusIO);
    delete [] ptos;
    return SIN_ERROR;
}

int MinMaxCircleFitting::CirculoInscrito(QVector<realValueNrUtil> &x, QVector<realValueNrUtil> &y, QVector2D &centerIO, double &radiusIO)
{
    int nPtos = x.count();
    Point *ptos = new Point[nPtos];
    realValueNrUtil *xp = x.data();
    realValueNrUtil *yp = y.data();
    Point *ptmp=ptos;
    for(int k = 0; k < nPtos; ptmp++, xp++, yp++, k++)
    {
        (*ptmp) = Point(*xp, *yp);
    }
    Delaunay dt(ptos, ptos+nPtos);
    Delaunay::Finite_faces_iterator it = dt.finite_faces_begin();
    radiusIO = 0;
    for(; it != dt.finite_faces_end(); it++)
    {
        Point p1 = Point(it->vertex(0)->point().hx(), it->vertex(0)->point().hy());
        Point p2 = Point(it->vertex(1)->point().hx(), it->vertex(1)->point().hy());
        Point p3 = Point(it->vertex(2)->point().hx(), it->vertex(2)->point().hy());
        QVector2D p1q(CGAL::to_double(p1.x()), CGAL::to_double(p1.y()));
        QVector2D p2q(CGAL::to_double(p2.x()), CGAL::to_double(p2.y()));
        QVector2D p3q(CGAL::to_double(p3.x()), CGAL::to_double(p3.y()));
        if(p1q.distanceToPoint(p2q) < 0.5 || p2q.distanceToPoint(p3q) < 0.5 || p3q.distanceToPoint(p1q) < 0.5)  //Si están muy cercanos pueden dar lugar a circunferencias de radio muy grande. Aunque esta solución no es muy buena.
            continue;
        double radio = CGAL::to_double(CGAL::squared_radius(p1, p2, p3));
        if(radio > radiusIO)
        {
            radiusIO = radio;
            Point c = CGAL::circumcenter(p1, p2, p3);
            centerIO = QVector2D(CGAL::to_double(c.x()), CGAL::to_double(c.y()));
        }
    }
    radiusIO = qSqrt(radiusIO);
    delete [] ptos;
    return SIN_ERROR;
}
