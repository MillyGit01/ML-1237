#include "PlaneFit.h"

#include "algor_svd.h"
#include "iostream"
#include "stdio.h"
#include <math.h>
#include <QDebug>



#define NR_END 1
#define FREE_ARG char*

PlaneFit::PlaneFit(int reserve)
{
    x.reserve(reserve);
    y.reserve(reserve);
    z.reserve(reserve);
}

void PlaneFit::Clear()
{
    x.clear();
    y.clear();
    z.clear();
}

void PlaneFit::Append(const realValueNrUtil* ptXYZ)
{
    x << ptXYZ[0];
    y << ptXYZ[1];
    z << ptXYZ[2];
}

bool PlaneFit::Calculate()
{
    int nPuntos=x.count();
    realValueNrUtil** A,*B,*X;
    realValueNrUtil *w,**v;
    int i;

    A=matrix(1,nPuntos,1,3);
    B=vect_recipes(1,nPuntos);
    X=vect_recipes(1,3);
    w=vect_recipes(1,3);
    v=matrix(1,3,1,3);

    centroid[0]=centroid[1]=centroid[2]=0;

    for (i=1;i<=nPuntos;i++)
    {
        centroid[0]+=A[i][1]=x[i-1];
        centroid[1]+=A[i][2]=y[i-1];;
        centroid[2]+=A[i][3]=z[i-1];
        B[i]=1;
    }

    svdcmp(A,nPuntos,3,w,v);
    svbksb(A,w,v,nPuntos,3,B,X);

    abcd[0]=X[1];
    abcd[1]=X[2];
    abcd[2]=X[3];
    abcd[3]=1.0;

    centroid[0]/=nPuntos;
    centroid[1]/=nPuntos;
    centroid[2]/=nPuntos;

    double sum=sqrt(X[1]*X[1]+X[2]*X[2]+X[3]*X[3]);
    normal[0]=X[1]/sum;
    normal[1]=X[2]/sum;
    normal[2]=X[3]/sum;

    free_matrix(A,1,nPuntos,1,3);
    free_vect_recipes(B,1,nPuntos);
    free_vect_recipes(X,1,3);
    free_vect_recipes(w,1,3);
    free_matrix(v,1,3,1,3);
    return true;
}

void PlaneFit::DebugPoints()
{
    for (int i=0;i<x.count();i++)
    {
        qDebug() << x[i] << " " << y[i] << " " << z[i];
    }
}
