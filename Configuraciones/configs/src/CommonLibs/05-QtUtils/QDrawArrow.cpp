#include "QDrawArrow.h"

#include <QPainter>
#include <QPointF>
#include <QPolygonF>
#include <math.h>

void QDrawArrow::Rotate(QPointF *point, float angle_rad)
{
    QPointF r;
    r.setX(point->x()*cos(angle_rad)+point->y()*sin(angle_rad));
    r.setY(-point->x()*sin(angle_rad)+point->y()*cos(angle_rad));

    *point=r;
}

void QDrawArrow::Translate(QPointF *point, const QPointF &move)
{
    *point += move;
}

void QDrawArrow::Draw(QPainter *p, const QPointF &endPoint, const QPointF &startPoint, float length, float base)
{

}

void QDrawArrow::Draw(QPainter *p, const QPointF &endPoint, float angle_rad, float length, float base)
{
    QPolygonF points(3);
    points[0]=QPointF(0,0);
    points[1]=QPointF(length,base/2);
    points[2]=QPointF(length,-base/2);
    Rotate(&points[1],angle_rad);
    Rotate(&points[2],angle_rad);
    for (int i=0;i<3;i++)
        Translate(&points[i],endPoint);

    p->drawConvexPolygon(points);
}
