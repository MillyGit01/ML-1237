#ifndef ELLIPSEFIT_H
#define ELLIPSEFIT_H

#include <QVector>
#include <QtMath>
#include <02-AuxFunctions/Nrutil.h>

class Ellipse
{
    friend class EllipseFit;
public:
    typedef enum { SEMI_AXIS_LARGE=0,SEMI_AXIS_SMALL=1 } semiAxisEnum;
    void ValueAtAngleFromSemiaxisLarge(double angle_rad,double* x,double* y) const
    {
        *x=cX+semiAxis[SEMI_AXIS_LARGE]*cos(angle_rad)*mRot11+semiAxis[SEMI_AXIS_SMALL]*sin(angle_rad)*mRot21;
        *y=cY+semiAxis[SEMI_AXIS_LARGE]*cos(angle_rad)*mRot12+semiAxis[SEMI_AXIS_SMALL]*sin(angle_rad)*mRot22;
    }

private:
    realValueNrUtil semiAxis[2],angleAxisRad[2];
    realValueNrUtil cX,cY;
    realValueNrUtil err;
    realValueNrUtil a11,a12,a22,b1,b2,c;        // a11*x^2+a12*x*y+a22*y^2+b1*x+b2*y+c=0
    realValueNrUtil mRot11,mRot12,mRot21,mRot22;
};

class EllipseFit
{
public:
    typedef enum { FIT_LINEAR_LEAST_SQUARES } methodEnum;
private:
    QVector<realValueNrUtil> xVec,yVec;
    Ellipse e;
private:
    realValueNrUtil Sigma();
    bool CalculateLeastSquares();
public:
    EllipseFit(int reserve=10000);
    void Clear();
    void Append(realValueNrUtil new_x,realValueNrUtil new_y);
    void Append(const QVector<realValueNrUtil> &xIn, const QVector<realValueNrUtil> &yIn);
    bool Calculate(methodEnum method);
    bool ReCalculate(methodEnum method,double sigmaThreshold,int maxRemove,bool debug=false);
    double GetErr() const { return e.err; }

    const QVector<realValueNrUtil>& GetX() { return xVec; }
    const QVector<realValueNrUtil>& GetY() { return yVec; }

    double GetSemiAxisLarge() const { return e.semiAxis[Ellipse::SEMI_AXIS_LARGE]; }
    double GetSemiAxisSmall() const { return e.semiAxis[Ellipse::SEMI_AXIS_SMALL]; }
    double GetAngleAxisLarge() const { return e.angleAxisRad[Ellipse::SEMI_AXIS_LARGE]; }
    double GetAngleAxisSmall() const { return e.angleAxisRad[Ellipse::SEMI_AXIS_SMALL]; }
    double GetCenterX() const { return e.cX; }
    double GetCenterY() const { return e.cY; }

    const Ellipse& GetEllipse() const { return e; }
};

#endif // ELLIPSEFIT_H
