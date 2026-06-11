#include "CircleFit2.h"

#include <02-AuxFunctions/algor_svd.h>
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
#include "iostream"
#include "stdio.h"
#include <math.h>
#include <QDebug>
#include <QVector3D>
#include "MinMaxCircleFitting.h"
#include "Common.h"

#define NR_END 1
#define FREE_ARG char*


CircleFit2::CircleFit2(int reserve)
{
    xVec.reserve(reserve);
    yVec.reserve(reserve);
}

void CircleFit2::Clear()
{
    xVec.clear();
    yVec.clear();
}

void CircleFit2::Append(realValueNrUtil new_x, realValueNrUtil new_y)
{
    xVec << new_x;
    yVec << new_y;
}

bool CircleFit2::Calculate(methodEnum method)
{
    switch (method)
    {
    case FIT_LINEAR_LEAST_SQUARES:
        return CalculateLeastSquares();
    case FIT_TAUBIN:
        return CalculateTaubin();
    case FIT_LEV_MARQ_FULL:
        return CalculateLevMarqFull();
    case FIT_SMALLEST_ENCLOSED:
        return CalculateSmallestEnclosed();
    case FIT_LARGEST_INNER:
        return CalculateLargestInner();
    default:
        return false;
    }
}

bool CircleFit2::CalculateLeastSquares()
{
    int nPuntos=xVec.count();
    realValueNrUtil** A,*B,*X;
    realValueNrUtil *w,**v;
    int i;

    A=matrix(1,nPuntos,1,3);
    B=vect_recipes(1,nPuntos);
    X=vect_recipes(1,3);
    w=vect_recipes(1,3);
    v=matrix(1,3,1,3);

    for (i=1;i<=nPuntos;i++)
    {
        A[i][1]=1;
        A[i][2]=2*xVec[i-1];
        A[i][3]=2*yVec[i-1];
        B[i]=xVec[i-1]*xVec[i-1]+yVec[i-1]*yVec[i-1];
    }

    svdcmp(A,nPuntos,3,w,v);
    svbksb(A,w,v,nPuntos,3,B,X);

    c.cX=X[2];
    c.cY=X[3];
    c.radius=sqrt(X[1]+c.cX*c.cX+c.cY*c.cY);

    c.err=0;
    for (int i=0;i<nPuntos;i++)
    {
        c.err+=fabs(sqrt(SQR(xVec[i-1]-c.cX)+SQR(yVec[i-1]-c.cY))-c.radius);
    }
    c.err/=nPuntos;

    free_matrix(A,1,nPuntos,1,3);
    free_vect_recipes(B,1,nPuntos);
    free_vect_recipes(X,1,3);
    free_vect_recipes(w,1,3);
    free_matrix(v,1,3,1,3);
    return true;
}

bool CircleFit2::CalculateTaubin()
/*
      Circle fit to a given set of data points (in 2D)

      This is an algebraic fit, due to Taubin, based on the journal article

      G. Taubin, "Estimation Of Planar Curves, Surfaces And Nonplanar
                  Space Curves Defined By Implicit Equations, With
                  Applications To Edge And Range Image Segmentation",
                  IEEE Trans. PAMI, Vol. 13, pages 1115-1138, (1991)

     The method is based on the minimization of the function

                  sum [(x-a)^2 + (y-b)^2 - R^2]^2
              F = -------------------------------
                      sum [(x-a)^2 + (y-b)^2]

     This method is more balanced than the simple Kasa fit.

     It works well whether data points are sampled along an entire circle or
     along a small arc.

     It still has a small bias and its statistical accuracy is slightly
     lower than that of the geometric fit (minimizing geometric distances),
     but slightly higher than that of the very similar Pratt fit.
     Besides, the Taubin fit is slightly simpler than the Pratt fit

     It provides a very good initial guess for a subsequent geometric fit.

       Nikolai Chernov  (September 2012)
*/
{
    int i,n,iter,IterMAX=99;

    realValueNrUtil Xi,Yi,Zi;
    realValueNrUtil Mz,Mxy,Mxx,Myy,Mxz,Myz,Mzz,Cov_xy,Var_z;
    realValueNrUtil A0,A1,A2,A22,A3,A33;
    realValueNrUtil Dy,xnew,x,ynew,y;
    realValueNrUtil DET,Xcenter,Ycenter;

    realValueNrUtil meanX,meanY;
    int nPtos = xVec.count();
    for (i=0,meanX=0,meanY=0,n=nPtos;i<n;i++)
    {
        meanX+=xVec[i];
        meanY+=yVec[i];
    }

    if (n<=0)
        return false;

    meanX/=n;
    meanY/=n;

//     computing moments

    Mxx=Myy=Mxy=Mxz=Myz=Mzz=0.;

    for (i=0; i<n; i++)
    {
        Xi = xVec[i] - meanX;   //  centered x-coordinates
        Yi = yVec[i] - meanY;   //  centered y-coordinates
        Zi = Xi*Xi + Yi*Yi;

        Mxy += Xi*Yi;
        Mxx += Xi*Xi;
        Myy += Yi*Yi;
        Mxz += Xi*Zi;
        Myz += Yi*Zi;
        Mzz += Zi*Zi;
    }
    Mxx /= n;
    Myy /= n;
    Mxy /= n;
    Mxz /= n;
    Myz /= n;
    Mzz /= n;

//      computing coefficients of the characteristic polynomial

    Mz = Mxx + Myy;
    Cov_xy = Mxx*Myy - Mxy*Mxy;
    Var_z = Mzz - Mz*Mz;
    A3 = 4.0*Mz;
    A2 = -3.0*Mz*Mz - Mzz;
    A1 = Var_z*Mz + 4.0*Cov_xy*Mz - Mxz*Mxz - Myz*Myz;
    A0 = Mxz*(Mxz*Myy - Myz*Mxy) + Myz*(Myz*Mxx - Mxz*Mxy) - Var_z*Cov_xy;
    A22 = A2 + A2;
    A33 = A3 + A3 + A3;

//    finding the root of the characteristic polynomial
//    using Newton's method starting at x=0
//     (it is guaranteed to converge to the right root)

//    qDebug() << "Ai" << A0 << "," << A1 << "," << A2 << "," << A3 << "," << A22 << "," << A33 ;

    for (x=0.,y=A0,iter=0; iter<IterMAX; iter++)  // usually, 4-6 iterations are enough
    {
            Dy = A1 + x*(A22 + A33*x);
        xnew = x - y/Dy;
        if ((qFuzzyCompare(xnew, x))||(!std::isfinite(xnew))) break;
        ynew = A0 + xnew*(A1 + xnew*(A2 + xnew*A3));
        if (fabs(ynew)>=fabs(y))  break;
        x = xnew;  y = ynew;
//        qDebug() << "It" << iter << "," << x << "," << y << "," << Dy;
    }

//       computing paramters of the fitting circle

    DET = x*x - x*Mz + Cov_xy;
    Xcenter = (Mxz*(Myy - x) - Myz*Mxy)/DET/2.0;
    Ycenter = (Myz*(Mxx - x) - Mxz*Mxy)/DET/2.0;

//       assembling the output

    c.cX = Xcenter + meanX;
    c.cY = Ycenter + meanY;
    c.radius = sqrt(Xcenter*Xcenter + Ycenter*Ycenter + Mz);
    c.err = Sigma();

//    qDebug() << cX << "," << cY << "," << 2*radius << "," << err;

    return true;
}

bool CircleFit2::CalculateLevMarqFull()
/*                                     <------------------ Input ------------------->  <-- Output -->

       Geometric circle fit to a given set of data points (in 2D)


           circle - parameters of the fitting circle ("best fit")

           circle.a - the X-coordinate of the center of the fitting circle
           circle.b - the Y-coordinate of the center of the fitting circle
           circle.r - the radius of the fitting circle
           circle.s - the root mean square error (the estimate of sigma)
           circle.i - the total number of outer iterations (updating the parameters)
           circle.j - the total number of inner iterations (adjusting lambda)

       Algorithm:  Levenberg-Marquardt running over the full parameter space (a,b,r)

       See a detailed description in Section 4.5 of the book by Nikolai Chernov:
       "Circular and linear regression: Fitting circles and lines by least squares"
       Chapman & Hall/CRC, Monographs on Statistics and Applied Probability, volume 117, 2010.

        Nikolai Chernov,  February 2014
*/
{
    realValueNrUtil LambdaIni=1.0e-3;
    int code,i,iter,inner,IterMAX=99;

    realValueNrUtil factorUp=10.,factorDown=0.04,lambda,ParLimit=1.e+6;
    realValueNrUtil dx,dy,ri,u,v;
    realValueNrUtil Mu,Mv,Muu,Mvv,Muv,Mr,UUl,VVl,Nl,F1,F2,F3,dX,dY,dR;
    realValueNrUtil epsilon=3.e-8;
    realValueNrUtil G11,G22,G33,G12,G13,G23,D1,D2,D3;
    realValueNrUtil meanX,meanY;
    int n=xVec.count();

    Circle Old,New;

//       starting with the given initial circle (initial guess)
    CalculateTaubin();
    New = c;

//       compute the root-mean-square error via function Sigma; see Utilities.cpp

    New.err = Sigma(New);

//       initializing lambda, iteration counters, and the exit code

    lambda = LambdaIni;
    iter = inner = code = 0;

    for (i=0,meanX=0,meanY=0,n=xVec.count();i<n;i++)
    {
        meanX+=xVec[i];
        meanY+=yVec[i];
    }

    if (n<=0)
        return false;

    meanX/=n;
    meanY/=n;

    bool enough=false;

    for (iter=0;iter<IterMAX && !enough;iter++)
    {
        Old=New;
        Mu=Mv=Muu=Mvv=Muv=Mr=0.;

        //       computing moments
        for (i=0; i<n; i++)
        {
            dx = xVec[i] - Old.cX;
            dy = yVec[i] - Old.cY;
            ri = sqrt(dx*dx + dy*dy);
            u = dx/ri;
            v = dy/ri;
            Mu += u;
            Mv += v;
            Muu += u*u;
            Mvv += v*v;
            Muv += u*v;
            Mr += ri;
        }
        Mu /= n;
        Mv /= n;
        Muu /= n;
        Mvv /= n;
        Muv /= n;
        Mr /= n;

        //       computing matrices
        F1 = Old.cX + Old.radius*Mu - meanX;
        F2 = Old.cY + Old.radius*Mv - meanY;
        F3 = Old.radius - Mr;
        //New_g = sqrt(F1*F1 + F2*F2 + F3*F3);

        for (bool try_again=true;try_again;)
        {
            UUl = Muu + lambda;
            VVl = Mvv + lambda;
            Nl = 1.0 + lambda;

        //         Cholesly decomposition

            G11 = sqrt(UUl);
            G12 = Muv/G11;
            G13 = Mu/G11;
            G22 = sqrt(VVl - G12*G12);
            G23 = (Mv - G12*G13)/G22;
            G33 = sqrt(Nl - G13*G13 - G23*G23);

            D1 = F1/G11;
            D2 = (F2 - G12*D1)/G22;
            D3 = (F3 - G13*D1 - G23*D2)/G33;

            dR = D3/G33;
            dY = (D2 - G23*dR)/G22;
            dX = (D1 - G12*dY - G13*dR)/G11;

            if ((abs(dR)+abs(dX)+abs(dY))/(1.0+Old.radius) < epsilon)
            {
                code=0;
                enough=true;
                break;
            }
            New.cX = Old.cX - dX;
            New.cY = Old.cY - dY;
            if (abs(New.cX)>ParLimit || abs(New.cY)>ParLimit)
            {
                code = 3;
                enough=true;
                break;
            }
            New.radius = Old.radius - dR;
            if (New.radius <= 0.)
            {
                lambda *= factorUp;
                if (++inner > IterMAX)
                {
                    code = 2;
                    break;
                }
            }
            New.err = Sigma(New);
            if (New.err < Old.err)    //   yes, improvement
            {
                lambda *= factorDown;
                try_again=false;
            }
            else
            {
                if (++inner > IterMAX)
                {
                    code = 2;
                    enough=true;
                    break;
                }
                lambda *= factorUp;
            }
        }
    }

    c = Old;

    return code==0;

}

/**
 * @brief CircleFit2::CalculateLargestInner Si está definido el parámetro "Gauss" se hace un primer cálculo y se eliminan los puntos más cercanos al centro calculado hasta quedarnos con
 * el 90% de los mismos. Gauss toma valores entre 0 y 1, siendo 1 el 100% de los puntos, es decir no se elimina ninguno y 0 el 0%, se eliminan todos los puntos.
 * @return
 */
bool CircleFit2::CalculateSmallestEnclosed()
{
    QVector2D center;
    double radius;
    int ret = MinMaxCircleFitting::CirculoCircunscrito(this->xVec, this->yVec, center, radius);
    c.cX = static_cast<double>(center.x());
    c.cY = static_cast<double>(center.y());
    c.radius = radius;
    if(ret != SIN_ERROR)
        return false;
    if(params.contains("gauss"))
    {
        bool ok;
        double vGauss = params.value("gauss").toDouble(&ok);
        if(!ok || vGauss < 0.0 || vGauss > 1)
        {
            LogManager::factoryLogManager()->EscribirTexto(TR("Invalid Gauss value to filter LargestInner circle data").toStdString(), LogManager::log_warning, true);
            return true;
        }
        int mantener = static_cast<int>((vGauss)*xVec.count());
        this->SortPoints(center);
        xVec = xVec.mid(0, mantener);
        yVec = yVec.mid(0, mantener);
        ret = MinMaxCircleFitting::CirculoCircunscrito(this->xVec, this->yVec, center, radius);
        c.cX = static_cast<double>(center.x());
        c.cY = static_cast<double>(center.y());
        c.radius = radius;
    }
    if(ret == SIN_ERROR)
        return true;
    else
        return false;
}

/**
 * @brief CircleFit2::CalculateLargestInner Si está definido el parámetro "Gauss" se hace un primer cálculo y se eliminan los puntos más cercanos al centro calculado hasta quedarnos con
 * el 90% de los mismos. Gauss toma valores entre 0 y 1, siendo 1 el 100% de los puntos, es decir no se elimina ninguno y 0 el 0%, se eliminan todos los puntos.
 * @return
 */
bool CircleFit2::CalculateLargestInner()
{
    QVector2D center;
    double radius;
    int ret = MinMaxCircleFitting::CirculoInscrito(this->xVec, this->yVec, center, radius);
    c.cX = static_cast<double>(center.x());
    c.cY = static_cast<double>(center.y());
    c.radius = radius;
    if(ret != SIN_ERROR)
        return false;
    if(params.contains("gauss"))
    {
        bool ok;
        double vGauss = params.value("gauss").toDouble(&ok);
        if(!ok || vGauss < 0.0 || vGauss > 1)
        {
            LogManager::factoryLogManager()->EscribirTexto(TR("Invalid Gauss value to filter LargestInner circle data").toStdString(), LogManager::log_warning, true);
            return true;
        }
        int quitar = static_cast<int>((1.0 - vGauss)*xVec.count());
        this->SortPoints(center);
        xVec = xVec.mid(quitar);
        yVec = yVec.mid(quitar);
        ret = MinMaxCircleFitting::CirculoInscrito(this->xVec, this->yVec, center, radius);
        c.cX = static_cast<double>(center.x());
        c.cY = static_cast<double>(center.y());
        c.radius = radius;
    }
    if(ret == SIN_ERROR)
        return true;
    else
        return false;
}

realValueNrUtil CircleFit2::Sigma()
{
    return Sigma(c);
}

realValueNrUtil CircleFit2::Sigma(const Circle &other)
{
    realValueNrUtil sum=0.,dx,dy;
    int n=xVec.count();
    for (int i=0; i<n; i++)
        {
            dx = xVec[i] - other.cX;
            dy = yVec[i] - other.cY;
            sum += SQR(sqrt(dx*dx+dy*dy) - other.radius);
        }
        return sqrt(sum/n);
}

/**
 * @brief CircleFit2::SortPoints Ordena los vectores internos xVec e yVec de forma ascendente según su distancia al centro de referencia.
 * @param referenceCenter
 */
void CircleFit2::SortPoints(QVector2D referenceCenter)
{
    int nPoints = xVec.count();
    if(nPoints < 2)
        return;
    QList<QVector4D> dist;
    for(int k = 0; k < nPoints; k++)
    {
        QVector2D pto = QVector2D(static_cast<float>(xVec.at(k)), static_cast<float>(yVec.at(k)));
        float d = referenceCenter.distanceToPoint(pto);
        dist << QVector4D(pto, 0.0, d);
    }
    QList<QVector4D> distS;
    distS << dist.takeFirst();
    while(dist.count())
    {
        QVector4D p = dist.takeFirst();
        nPoints = distS.count();
        bool inserted = false;
        for(int k = 0; k < nPoints && !inserted; k++)
        {
            if(distS.at(k).w() > p.w())
            {
                distS.insert(k, p);
                inserted = true;
            }
        }
        if(!inserted)
            distS.append(p);
    }
    xVec.clear();
    yVec.clear();
    nPoints = distS.count();
    for(int k = 0; k < nPoints; k++)
    {
        QVector4D pto = distS.at(k);
        xVec << static_cast<double>(pto.x());
        yVec << static_cast<double>(pto.y());
    }
}
