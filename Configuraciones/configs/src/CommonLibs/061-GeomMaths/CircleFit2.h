#ifndef CIRCLEFIT_H
#define CIRCLEFIT_H

#include <QVector>
#include <QList>
#include <QVector4D>
#include <QMap>
#include <02-AuxFunctions/Nrutil.h>

// FROM http://people.cas.uab.edu/~mosya/cl/CPPcircle.html

class Circle
{
    friend class CircleFit2;
private:
    realValueNrUtil radius;
    realValueNrUtil cX,cY;
    realValueNrUtil err;
};

class CircleFit2
{
public:
    typedef enum { FIT_LINEAR_LEAST_SQUARES,FIT_TAUBIN,FIT_LEV_MARQ_FULL,FIT_LEV_MARQ_REDUCED, FIT_SMALLEST_ENCLOSED, FIT_LARGEST_INNER } methodEnum;
private:
    QVector<realValueNrUtil> xVec,yVec;
    QMap<QString, QString> params;
    Circle c;
private:
    bool CalculateLeastSquares();
    bool CalculateTaubin();
    bool CalculateLevMarqFull();
    bool CalculateSmallestEnclosed();
    bool CalculateLargestInner();

    realValueNrUtil Sigma();
    realValueNrUtil Sigma(const Circle& other);
    void SortPoints(QVector2D referenceCenter);
public:
    CircleFit2(int reserve=10000);
    void SetParams(QMap<QString, QString> paramsIn){this->params = paramsIn;}
    void Clear();
    void Append(realValueNrUtil new_x,realValueNrUtil new_y);
    bool Calculate(methodEnum method);
    double GetErr() const { return c.err; }

    const QVector<realValueNrUtil>& GetX() { return xVec; }
    const QVector<realValueNrUtil>& GetY() { return yVec; }

    double GetRadius() const { return c.radius; }
    double GetCenterX() const { return c.cX; }
    double GetCenterY() const { return c.cY; }
    double GetDiameter() const { return c.radius*2; }
};


#endif // CIRCLEFIT_H
