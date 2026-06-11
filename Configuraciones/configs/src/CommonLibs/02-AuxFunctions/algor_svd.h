#ifndef _INC_SVDCMP_H
#define _INC_SVDCMP_H

#include "Nrutil.h"

//typedef double realValueNrUtil;

void Detrend2d(realValueNrUtil* puntosY, int nPuntosX, int nPuntosY, int orden, realValueNrUtil *puntosYout);
void PolyFit(realValueNrUtil* puntosX,realValueNrUtil* puntosY,int nPuntos,int orden,realValueNrUtil* pol);
void PolyDer(realValueNrUtil * polinomio, int orden, realValueNrUtil *derivada);
void PolyVal(realValueNrUtil* puntosX, int nPuntos, realValueNrUtil *puntosY, int orden, realValueNrUtil *polinomio);
realValueNrUtil RootsPol2(realValueNrUtil * polinomio); //Raiz del polinomio de orden 2.
void svdcmp (realValueNrUtil **a, int m, int n, realValueNrUtil w[], realValueNrUtil **v);
void svbksb(realValueNrUtil** u,realValueNrUtil w[],realValueNrUtil** v,int m,int n,realValueNrUtil b[], realValueNrUtil x[]);
#endif
