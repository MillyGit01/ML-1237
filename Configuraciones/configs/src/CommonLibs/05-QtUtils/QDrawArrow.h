#ifndef QDRAWARROW_H
#define QDRAWARROW_H

class QPainter;
class QPointF;

class QDrawArrow
{
private:
    static void Rotate(QPointF* point,float angle_rad);
    static void Translate(QPointF* point,const QPointF& move);
public:
    static void Draw(QPainter* p,const QPointF& endPoint,const QPointF& startPoint,float length,float base);
    static void Draw(QPainter* p,const QPointF& endPoint,float angle_rad,float length,float base);
};

#endif // QDRAWARROW_H
