#include "EllipseFit.h"

#include <02-AuxFunctions/algor_svd.h>
#include "iostream"
#include "stdio.h"
#include <math.h>
#include <QDebug>

#define NR_END 1
#define FREE_ARG char*


EllipseFit::EllipseFit(int reserve)
{
    xVec.reserve(reserve);
    yVec.reserve(reserve);
}

void EllipseFit::Clear()
{
    xVec.clear();
    yVec.clear();
}

void EllipseFit::Append(realValueNrUtil new_x, realValueNrUtil new_y)
{
    xVec << new_x;
    yVec << new_y;
}

void EllipseFit::Append(const QVector<realValueNrUtil> &xIn, const QVector<realValueNrUtil> &yIn)
{
    xVec << xIn;
    yVec << yIn;
}

bool EllipseFit::Calculate(methodEnum method)
{
    switch (method)
    {
    case FIT_LINEAR_LEAST_SQUARES:
        return CalculateLeastSquares();
    }
    return false;
}

bool EllipseFit::ReCalculate(methodEnum method, double sigmaThreshold, int maxRemove,bool debug)
{
//    realValueNrUtil dx,dy,err;
//    QVector<double> xVecCopy(xVec),yVecCopy(yVec);
//    int n=xVecCopy.count();
//    xVec.resize(0);
//    yVec.resize(0);
//    for (int i=0,removeCount=0; i<n && removeCount<maxRemove; i++)
//        {
//            dx = xVecCopy[i] - c.cX;
//            dy = yVecCopy[i] - c.cY;
//            err=fabs(sqrt(dx*dx+dy*dy) - c.radius);
//            if (debug)
//                fprintf(stderr,"%8.3lf %8.3lf %8.4lf\n",(double) dx,(double) dy,(double) err);
//            if (err<=sigmaThreshold)
//            {
//                xVec << xVecCopy[i];
//                yVec << yVecCopy[i];
//            }
//            else
//            {
//                removeCount++;
//            }
//        }
//    if (debug)
//        fflush(stderr);
    return Calculate(method);
}

bool EllipseFit::CalculateLeastSquares()
{
    int nPuntos=xVec.count();
    realValueNrUtil** A,*B,*X;
    realValueNrUtil *w,**v;
    int i,j;

    A=matrix(1,nPuntos,1,5);
    B=vect_recipes(1,nPuntos);
    X=vect_recipes(1,5);
    w=vect_recipes(1,5);
    v=matrix(1,5,1,5);

    for (i=1;i<=nPuntos;i++)
    {
        A[i][1]=xVec[i-1]*xVec[i-1];
        A[i][2]=2*xVec[i-1]*yVec[i-1];
        A[i][3]=yVec[i-1]*yVec[i-1];
        A[i][4]=xVec[i-1];
        A[i][5]=yVec[i-1];
        B[i]=1;
    }

    svdcmp(A,nPuntos,5,w,v);
    svbksb(A,w,v,nPuntos,5,B,X);

    e.a11=X[1];	e.a12=X[2];	e.a22=X[3];	e.b1=X[4]; e.b2=X[5]; e.c=-1;
    e.cX=(e.a22*e.b1-e.a12*e.b2)/(2*(e.a12*e.a12-e.a11*e.a22));
    e.cY=(e.a11*e.b2-e.a12*e.b1)/(2*(e.a12*e.a12-e.a11*e.a22));

    realValueNrUtil mu=1/(e.a11*e.cX*e.cX+2*e.a12*e.cX*e.cY+e.a22*e.cY*e.cY-e.c);
    realValueNrUtil m11=mu*e.a11,m12=mu*e.a12,m22=mu*e.a22;
    realValueNrUtil lambda1=((m11+m22)+sqrt((m11-m22)*(m11-m22)+4*m12*m12))/2;
    realValueNrUtil semiejes1=1/sqrt(lambda1);
    realValueNrUtil lambda2=((m11+m22)-sqrt((m11-m22)*(m11-m22)+4*m12*m12))/2;
    realValueNrUtil semiejes2=1/sqrt(lambda2);

    realValueNrUtil angsemi1=atan2(m12,lambda1-m22);
    realValueNrUtil angsemi2=atan2(lambda1-m22,-m12);

    if (semiejes1>=semiejes2)
    {
        e.semiAxis[Ellipse::SEMI_AXIS_LARGE]=semiejes1;
        e.semiAxis[Ellipse::SEMI_AXIS_SMALL]=semiejes2;
        e.angleAxisRad[Ellipse::SEMI_AXIS_LARGE]=angsemi1;
        e.angleAxisRad[Ellipse::SEMI_AXIS_SMALL]=angsemi2;
    }
    else
    {
        e.semiAxis[Ellipse::SEMI_AXIS_LARGE]=semiejes2;
        e.semiAxis[Ellipse::SEMI_AXIS_SMALL]=semiejes1;
        e.angleAxisRad[Ellipse::SEMI_AXIS_LARGE]=angsemi2;
        e.angleAxisRad[Ellipse::SEMI_AXIS_SMALL]=angsemi1;
    }

    e.mRot11=cos(e.angleAxisRad[Ellipse::SEMI_AXIS_LARGE]);
    e.mRot12=sin(e.angleAxisRad[Ellipse::SEMI_AXIS_LARGE]);
    e.mRot21=-sin(e.angleAxisRad[Ellipse::SEMI_AXIS_LARGE]);
    e.mRot22=cos(e.angleAxisRad[Ellipse::SEMI_AXIS_LARGE]);

    e.err=Sigma();

    free_matrix(A,1,nPuntos,1,5);
    free_vect_recipes(B,1,nPuntos);
    free_vect_recipes(X,1,5);
    free_vect_recipes(w,1,5);
    free_matrix(v,1,5,1,5);
	return true;
}

realValueNrUtil EllipseFit::Sigma()
{
    return -1;
}
