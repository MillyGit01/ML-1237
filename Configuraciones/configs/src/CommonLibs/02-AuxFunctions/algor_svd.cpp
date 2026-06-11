/*****************************************************************
 *
 * Archivo:		algor_svd.cpp
 * Descripcion:	funciones de mínimos cuadrados
 *
 *****************************************************************/

#include "stdlib.h"
#include <math.h>
#include "algor_svd.h"
#include "iostream"
#include "stdio.h"

#define NR_END 1
#define FREE_ARG char*

void PolyFit(realValueNrUtil* puntosX,realValueNrUtil* puntosY,int nPuntos,int orden,realValueNrUtil* pol)
{
    realValueNrUtil** A,*B, *X;
    realValueNrUtil *w,**v;
	int i,j;


    A=matrix(1,nPuntos,1,orden+1);
    B=vect_recipes(1,nPuntos);
    X=pol-1;
    w=vect_recipes(1,orden+1);
    v=matrix(1,orden+1,1,orden+1);
	
	for (i=1;i<=nPuntos;i++)
	{
		A[i][orden+1]=1;
		for (j=orden;j>=1;j--)
			A[i][j]=A[i][j+1]*puntosX[i-1];
		B[i]=puntosY[i-1];
	}

	svdcmp(A,nPuntos,orden+1,w,v);
	svbksb(A,w,v,nPuntos,orden+1,B,X);

    free_matrix(A,1,nPuntos,1,orden+1);
    free_vect_recipes(B,1,nPuntos);
    free_vect_recipes(w,1,orden+1);
    free_matrix(v,1,orden+1,1,orden+1);
}

/*
  Cálculo de la derivada de un polinomio, los coeficientes del polinomio están ordenados de mayor grado a menor grado.
*/
void PolyDer(realValueNrUtil * polinomio, int orden, realValueNrUtil *derivada)
{
  for(int i = 0; i  < orden; i++){
    derivada[i] = polinomio[i] * (orden-i);
  }
}  

/**
  Cálculo de la raiz de un polinomio de orden 2
*/
realValueNrUtil RootsPol2(realValueNrUtil * polinomio)
{
  realValueNrUtil raiz;
  realValueNrUtil der[2];
  PolyDer(polinomio, 2, der);
  raiz = -der[1]/der[0];
  return raiz;
}

void svbksb(realValueNrUtil** u,realValueNrUtil w[],realValueNrUtil** v,int m,int n,realValueNrUtil b[],realValueNrUtil x[])
{
	int jj,j,i;
    realValueNrUtil s,*tmp;

    tmp=vect_recipes(1,n);
    for (j=1;j<=n;j++)
	{
		s=0.0;
		if (w[j])
		{
            for (i=1;i<=m;i++)
				s+=u[i][j]*b[i];
			s/=w[j];
		}
		tmp[j]=s;
	}
    for (j=1;j<=n;j++)
	{
		s=0.0;
        for (jj=1;jj<=n;jj++)
			s+=v[j][jj]*tmp[jj];
        x[j]=s;
	}
    free_vect_recipes(tmp,1,n);
}

/**
 * Evalua un polinomio para los puntos X pasados como parámetros en el vector "puntosX"
 * El polinomio tiene "orden+1" valores, el valor adicional, posición 0, es el correspondiente a la constante.
*/
void PolyVal(realValueNrUtil* puntosX, int nPuntos, realValueNrUtil *puntosY, int orden, realValueNrUtil *polinomio)
{
  int k, p;
  double w;
  for(int n = 0; n < nPuntos; n++, puntosX++, puntosY++)
  {
    *puntosY = polinomio[orden];
    for(k=orden; k > 0; k--)
    {
      w = (*puntosX);
      for(p = k-1; p > 0; p--) w *= (*puntosX);
      *puntosY += (polinomio[orden-k]*w);
    }
  }
}

/**
 * Elimina la tendencia de una matriz de puntos en la dirección de las filas, toma los datos en grupos nPuntosY (columnas) y calcula el polinomio según el
 * grado indicado en el parámetro "orden" luego lo resta al grupo de datos de entrada y se escribe en el array puntosYout. Esta operación la repite
 * nPuntosX veces, número de filas de la matriz de entrada.
 * \param puntosY puntero a la imagen a la que se elimina la tendencia según el polinomio por filas.
 * \param nPuntosX número de filas de la imagen.
 * \param nPuntosY número de columnas de la imagen, se aplica el polinomio según esta dirección.
 * \param orden orden del polinomio a aplicar.
 * \param puntosYout puntero a una zona de memoria en la que se escribe el resultado, puede ser el mismo que el de entrada.
*/
void Detrend2d(realValueNrUtil* puntosY, int nPuntosX, int nPuntosY, int orden, realValueNrUtil *puntosYout)
{
  int nFila, nColumna;
  realValueNrUtil *polinomio = (realValueNrUtil*)malloc((orden+1)*sizeof(realValueNrUtil));
  realValueNrUtil *puntosX = (realValueNrUtil*)malloc(nPuntosY*sizeof(realValueNrUtil));
  realValueNrUtil *puntosPoly = (realValueNrUtil*)malloc(nPuntosY*sizeof(realValueNrUtil));
  realValueNrUtil *puntosPolyTmp;
  for(int k = 0; k < nPuntosY; k++) puntosX[k] = k*1.0f;
  for(nFila = 0; nFila < nPuntosX; nFila++)
  {
    PolyFit(puntosX,puntosY,nPuntosY,orden, polinomio);
//printf("Polinomio: y=%f+%f*X+%f*X?\n", polinomio[2], polinomio[1],polinomio[0]);
    PolyVal(puntosX,nPuntosY,puntosPoly,orden,polinomio);
    puntosPolyTmp = puntosPoly;
    for(nColumna = 0; nColumna < nPuntosY; nColumna++, puntosY++, puntosYout++, puntosPolyTmp++)
      *puntosYout = *puntosY - *puntosPolyTmp;
  }
  free(polinomio);
  free(puntosX);
  free(puntosPoly);
}

/* ---------------------------------------------- */
/* La funcion svdcmp es el algoritmo para construir la descomposición en
   valores singulares de cualquier matriz. */

void svdcmp (realValueNrUtil **a, int m, int n, realValueNrUtil w[], realValueNrUtil **v)
   /* dada una matriz a[1..m][1..n], esta rutina calcula su descomposición
      SVD, A=U.W.Vt. La matriz U se escribe sobre la matriz "a" en la
      salida del algoritmo. La matriz diagonal de valores singulares W se
      da como un vector w1..n]. La matriz V (no confundirla con su
      traspuesta Vt) se de como v[1..n][1..n] */

      {
      realValueNrUtil pythag (realValueNrUtil a, realValueNrUtil b);

      int flag, i, its, j, jj, k, l, nm;
      realValueNrUtil anorm, c, f, g, h, s, scale, x,y, z, *rv1;

      realValueNrUtil scaleInv,hInv,auxInv;


      rv1=vect_recipes(1,n);
      g=scale=anorm=0.0;  /* reducción Householder a forma bidiagonal */
      for (i=1;i<=n;i++)
          {
          l=i+1;
          rv1[i]=scale*g;
          g=s=scale=0.0;
          if (i<=m)
             {
             for (k=i;k<=m;k++) scale += fabs (a[k][i]);
             if (scale)
                {
                for (k=i,scaleInv=1/scale;k<=m;k++)
                    {
                    a[k][i]*=scaleInv;
                    s += a[k][i]*a[k][i];
                    }
                f=a[i][i];
                g= (-SIGN(sqrt(s),f));
                h=f*g-s;
                a[i][i]=f-g;
                for (j=l,hInv=1/h;j<=n;j++)
                    {
                    for (s=0.0,k=i;k<=m;k++) s += (a[k][i]*a[k][j]);
                    f= (s*hInv);
                    for (k=i;k<=m;k++) a[k][j] += f*a[k][i];
                    }
                    for (k=i;k<=m;k++) a[k][i] *= scale;
                }
             }
             w[i]= scale *g;
             g=s=scale=0.0;
             if (i<= m && i!= n)
                {
                for (k=l;k<=n;k++) scale += (fabs (a[i][k]));
                if (scale)
                   {
                   for (k=l,scaleInv=1/scale;k<=n;k++)
                       {
                       a[i][k] *= scaleInv;
                       s += a[i][k] * a[i][k];
                       }
                   f=a[i][l];
                   g= (-SIGN (sqrt(s),f));
                   h=f*g-s;
                   a[i][l]=f-g;
                   for (k=l,hInv=1/h;k<=n;k++) rv1[k]=a[i][k]*hInv;
                   for (j=l;j<=m;j++)
                       {
                       for (s=0.0,k=l;k<=n;k++) s += (a[j][k]*a[i][k]);
                       for (k=l;k<=n;k++) a[j][k] += s*rv1[k];
                       }
                    for (k=l;k<=n;k++) a[i][k] *= scale;
                 }
              }
              anorm=FMAX( anorm, ( fabs(w[i])+fabs(rv1[i]) )  );
           }
           for (i=n;i>=1;i--)
               {
               if (i<n)
                  {
                  if (g)
                     {
                     for (j=l,auxInv=1/(a[i][l]*g);j<=n;j++)
                         v[j][i]=a[i][j]*auxInv;
                     for (j=l;j<=n;j++)
                         {
                         for (s=0.0,k=l;k<=n;k++) s += a[i][k]*v[k][j];
                         for (k=l;k<=n;k++) v[k][j] += s*v[k][i];
                         }
                     }
                     for (j=l;j<=n;j++) v[i][j]=v[j][i]=0.0;
                   }
                   v[i][i]=1.0;
                   g=rv1[i];
                   l=i;
                }
                for (i=IMIN(m,n);i>=1;i--)
                    {
                    l=i+1;
                    g=w[i];
                    for (j=l;j<=n;j++) a[i][j]=0.0;
                    if(g)
                      {
                      g=1.0/g;
                      for (j=l;j<=n;j++)
                          {
                          for (s=0.0,k=l;k<=m;k++) s += a[k][i]*a[k][j];
                          f=(s/a[i][i])*g;
                          for (k=i;k<=m;k++) a[k][j] += f* a[k][i];
                          }
                          for (j=i;j<=m;j++) a[j][i] *= g;
                       }
                     else for (j=i;j<=m;j++) a[j][i]=0.0;
                     ++a[i][i];
                     }
                 for (k=n;k>=1;k--)
                     {
                     for (its=1;its<=30;its++)
                         {
                         flag=1;
                         for (l=k;l>=1;l--)
                             {
                             nm=l-1;
                             if ((fabs(rv1[l])+anorm) == anorm)
                                {
                                flag=0;
                                break;
                                }
                              if ((fabs(w[nm])+anorm) == anorm) break;
                              }
                           if (flag)
                              {
                              c=0.0;
                              s=1.0;
                              for (i=l;i<=k;i++)
                                  {
                                  f=s*rv1[i];
                                  rv1[i]=c*rv1[i];
                                  if ((fabs(f)+anorm) == anorm) break;
                                  g=w[i];
                                  h=pythag(f,g);
                                  w[i]=h;
                                  h=1.0/h;
                                  c=g*h;
                                  s= -f*h;
                                  for (j=1;j<=m;j++)
                                      {
                                      y=a[j][nm];
                                      z=a[j][i];
                                      a[j][nm]=y*c+z*s;
                                      a[j][i]=z*c-y*s;
                                      }
                                  }
                               }
                               z=w[k];
                               if (l == k)
                                  {
                                  if (z<0.0)
                                     {
                                     w[k]= -z;
                                     for (j=1;j<=n;j++) v[j][k]= -v[j][k];
                                     }
                                     break;
                                  }
                               if (its == 30) return; //nrerror ("no converge en 30 iteraciones svdcmp");
                               x=w[l];
                               nm=k-1;
                               y=w[nm];
                               g=rv1[nm];
                               h=rv1[k];
                               f=((y-z)*(y+z)+(g-h)*(g+h))/(2.0*h*y);
                               g=pythag(f,1.0);
                               f=((x-z)*(x+z)+h*((y/(f+SIGN(g,f)))-h))/x;
                               c=s=1.0;
                               for (j=l;j<=nm;j++)
                                   {
                                   i=j+1;
                                   g=rv1[i];
                                   y=w[i];
                                   h=s*g;
                                   g=c*g;
                                   z=pythag(f,h);
                                   rv1[j]=z;
                                   c=f/z;
                                   s=h/z;
                                   f=x*c+g*s;
                                   g=g*c-x*s;
                                   h=y*s;
                                   y *= c;
                                   for (jj=1;jj<=n;jj++)
                                       {
                                       x=v[jj][j];
                                       z=v[jj][i];
                                       v[jj][j]=x*c+z*s;
                                       v[jj][i]=z*c-x*s;
                                       }
                                    z=pythag(f,h);
                                    w[j]=z;
                                    if (z)
                                       {
                                       z=1.0/z;
                                       c=f*z;
                                       s=h*z;
                                       }
                                    f=c*g+s*y;
                                    x=c*y-s*g;
                                    for (jj=1;jj<=m;jj++)
                                        {
                                        y=a[jj][j];
                                        z=a[jj][i];
                                        a[jj][j]=y*c+z*s;
                                        a[jj][i]=z*c-y*s;
                                        }
                                     }
                                     rv1[l]=0.0;
                                     rv1[k]=f;
                                     w[k]=x;
                                    }
                                  }
                                  free_vect_recipes(rv1,1,n);
                               }
/* ----------------------------------------- */
realValueNrUtil pythag(realValueNrUtil a, realValueNrUtil b)
/* calcula (a^2+b^2)^(1/2) sin underflow ni overflow */
{
realValueNrUtil absa,absb;

absa=fabs(a);
absb=fabs(b);
if (absa>absb) return (absa*sqrt(1.0+SQR(absb/absa)));
else return (absb == 0.0 ? 0.0 : (absb*sqrt(1.0+SQR(absa/absb))));
}
/* ------------------------------------------ */
void nrerror (const char error_text[])
/* Numerical Recipes standard error handler */
{
fprintf(stderr, "Numerical Recipes run-time error...\n");
fprintf(stderr,"%s\n",error_text);
fprintf(stderr,"...now exiting to system...\n");
exit(1);
}
/* ------------------------------------------ */
realValueNrUtil *vect_recipes(long nl, long nh)
/* allocate a realValueNrUtil vector with subscript range v[nl..nh] */
{
realValueNrUtil *v;

v=(realValueNrUtil *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(realValueNrUtil)));
if (!v) nrerror("allocation failure in vector()");
return v-nl+NR_END;
}
/* ------------------------------------------ */
int *ivect_recipes(long nl, long nh)
/* allocate an int vector with subscript range v[nl..nh] */
{
int *v;

v=(int *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(int)));
if (!v) nrerror("allocation failure in ivector()");
return v-nl+NR_END;
}
/* ------------------------------------------ */
unsigned char *cvect_recipes(long nl, long nh)
/* allocate an unsigned char vector with subscript range v[nl..nh] */
{
unsigned char *v;

v=(unsigned char *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(unsigned char)));
if (!v) nrerror("allocation failure in cvector()");
return v-nl+NR_END;
}
/* ------------------------------------------ */
unsigned long *lvect_recipes(long nl, long nh)
/* allocate an unsigned long vector with subscript range v[nl..nh] */
{
unsigned long *v;

v=(unsigned long *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(long)));
if (!v) nrerror("allocation failure in lvector()");
return v-nl+NR_END;
}
/* ------------------------------------------ */
realValueNrUtil *dvect_recipes(long nl, long nh)
/* allocate a realValueNrUtil vector with subscript range v[nl..nh] */
{
realValueNrUtil *v;

v=(realValueNrUtil *)malloc((size_t) ((nh-nl+1+NR_END)*sizeof(realValueNrUtil)));
if (!v) nrerror("allocation failure in dvector()");
return v-nl+NR_END;
}

/* ------------------------------------------ */
realValueNrUtil **matrix(long nrl, long nrh, long ncl, long nch)
/* allocate a realValueNrUtil matrix with subscript range m[nrl..nrh][ncl..nch] */
{
long i, nrow=nrh-nrl+1, ncol=nch-ncl+1;
realValueNrUtil **m;

/* allocate pointers to rows */
m=(realValueNrUtil **)malloc((size_t) ((nrow+NR_END)*sizeof(realValueNrUtil*)));
if (!m) nrerror("allocation failure 1 in matrix()");
m += NR_END;
m -= nrl;

/* allocate rows and set pointers to them */
m[nrl]=(realValueNrUtil *) malloc((size_t)((nrow*ncol+NR_END)*sizeof(realValueNrUtil)));
if (!m[nrl]) nrerror("allocation failure 2 in matrix()");
m[nrl] += NR_END;
m[nrl] -= ncl;

for (i=nrl+1;i<=nrh;i++) m[i]=m[i-1]+ncol;

/* return pointer to array of pointers to rows */
return m;
}
/* ------------------------------------------ */

realValueNrUtil **dmatrix(long nrl, long nrh, long ncl, long nch)
/* allocate a realValueNrUtil matrix with subscript range m[nrl..nrh][ncl..nch] */
{
long i, nrow=nrh-nrl+1, ncol=nch-ncl+1;
realValueNrUtil **m;

/* allocate pointers to rows */
m=(realValueNrUtil **)malloc((size_t) ((nrow+NR_END)*sizeof(realValueNrUtil*)));
if (!m) nrerror("allocation failure 1 in matrix()");
m += NR_END;
m -= nrl;

/* allocate rows and set pointers to them */
m[nrl]=(realValueNrUtil *) malloc((size_t)((nrow*ncol+NR_END)*sizeof(realValueNrUtil)));
if (!m[nrl]) nrerror("allocation failure 2 in matrix()");
m[nrl] += NR_END;
m[nrl] -= ncl;

for (i=nrl+1;i<=nrh;i++) m[i]=m[i-1]+ncol;

/* return pointer to array of pointers to rows */
return m;
}
/* ------------------------------------------ */
int **imatrix(long nrl, long nrh, long ncl, long nch)
/* allocate a int matrix with subscript range m[nrl..nrh][ncl..nch] */
{
long i, nrow=nrh-nrl+1, ncol=nch-ncl+1;
int **m;

/* allocate pointers to rows */
m=(int **)malloc((size_t) ((nrow+NR_END)*sizeof(int*)));
if (!m) nrerror("allocation failure 1 in matrix()");
m += NR_END;
m -= nrl;

/* allocate rows and set pointers to them */
m[nrl]=(int *) malloc((size_t)((nrow*ncol+NR_END)*sizeof(int)));
if (!m[nrl]) nrerror("allocation failure 2 in matrix()");
m[nrl] += NR_END;
m[nrl] -= ncl;

for (i=nrl+1;i<=nrh;i++) m[i]=m[i-1]+ncol;

/* return pointer to array of pointers to rows */
return m;
}
/* ------------------------------------------ */
realValueNrUtil **submatrix(realValueNrUtil **a, long oldrl, long oldrh, long oldcl, long /*oldch*/, long newrl, long newcl)
/* point a submatrix [newrl..][newcl..] to a [oldrl..oldrh][oldcl..oldch] */
{
long i,j, nrow=oldrh-oldrl+1, ncol=oldcl-newcl;
realValueNrUtil **m;

/* allocate array of pointers to rows */
m=(realValueNrUtil **)malloc((size_t) ((nrow+NR_END)*sizeof(realValueNrUtil*)));
if (!m) nrerror("allocation failure in submatrix()");
m += NR_END;
m -= newrl;

/* set pointers to rows */
for (i=oldrl,j=newrl;i<=oldrh;i++,j++) m[j]=a[i]+ncol;

/* return pointer to array of pointers to rows */
return m;
}
/* ------------------------------------------ */
realValueNrUtil **convert_matrix(realValueNrUtil *a, long nrl, long nrh, long ncl, long nch)
/* allocate a realValueNrUtil matrix m[nrl..nrh][ncl..nch] that points to the matrix
   declared in the standard C manner as a [nrow][ncol], where nrow=nrh-nrl+1
   and ncol=nch-ncl+1. The routine should be called with the address
   &a[0][0] as the first argument */
{
long i,j, nrow=nrh-nrl+1, ncol=nch-ncl+1;
realValueNrUtil **m;

/* allocate pointers to rows */
m=(realValueNrUtil **)malloc((size_t) ((nrow+NR_END)*sizeof(realValueNrUtil*)));
if (!m) nrerror("allocation failure in convert_matrix()");
m += NR_END;
m -= nrl;

/* set pointers to rows */
m[nrl]=a-ncl;
for (i=1,j=nrl+1;i<=nrow;i++,j++) m[j]=m[j-1]+ncol;

/* return pointer to array of pointers to rows */
return m;
}
/* ------------------------------------------ */
realValueNrUtil ***f3tensor(long nrl, long nrh, long ncl, long nch, long ndl, long ndh)
/* allocate a realValueNrUtil 3tensor with range t[nrl..nrh][ncl..nch][ndl..ndh] */
{
long i,j, nrow=nrh-nrl+1, ncol=nch-ncl+1,ndep=ndh-ndl+1;
realValueNrUtil ***t;

/* allocate pointers to pointers to rows */
t=(realValueNrUtil ***)malloc((size_t) ((nrow+NR_END)*sizeof(realValueNrUtil**)));
if (!t) nrerror("allocation failure 1 in f3tensor()");
t += NR_END;
t -= nrl;

/* allocate pointers to rows and set pointers to them */
t[nrl]=(realValueNrUtil **) malloc((size_t)((nrow*ncol+NR_END)*sizeof(realValueNrUtil*)));
if (!t[nrl]) nrerror("allocation failure 2 in f3tensor()");
t[nrl] += NR_END;
t[nrl] -= ncl;

/* allocate rows and set pointers to them */
t[nrl][ncl]=(realValueNrUtil *) malloc((size_t)((nrow*ncol*ndep+NR_END)*sizeof(realValueNrUtil)));
if (!t[nrl][ncl]) nrerror("allocation failure 3 in f3tensor()");
t[nrl][ncl] += NR_END;
t[nrl][ncl] -= ndl;

for (j=ncl+1;j<=nch;j++) t[nrl][j]=t[nrl][j-1]+ndep;
for (i=nrl+1;i<=nrh;i++) {
    t[i]=t[i-1]+ncol;
    t[i][ncl]=t[i-1][ncl]+ncol*ndep;
    for(j=ncl+1;j<=nch;j++) t[i][j]=t[i][j-1]+ndep;
    }

/* return pointer to array of pointers to rows */
return t;
}
/* ------------------------------------------ */
void free_vect_recipes(realValueNrUtil *v, long nl, long /*nh*/)
/* free a realValueNrUtil vector allocated with vector() */
{
free((FREE_ARG) (v+nl-NR_END));
}
/* ------------------------------------------ */

void free_ivect_recipes(int *v, long nl, long /*nh*/)
/* free an int vector allocated with ivector() */
{
free((FREE_ARG) (v+nl-NR_END));
}
/* ------------------------------------------ */
void free_cvect_recipes(unsigned char *v, long nl, long /*nh*/)
/* free an unsigned char vector allocated with cvector() */
{
free((FREE_ARG) (v+nl-NR_END));
}
/* ------------------------------------------ */
void free_lvect_recipes(unsigned long *v, long nl, long /*nh*/)
/* free an unsigned long vector allocated with lvector() */
{
free((FREE_ARG) (v+nl-NR_END));
}
/* ------------------------------------------ */
void free_dvect_recipes(realValueNrUtil *v, long nl, long /*nh*/)
/* free a realValueNrUtil vector allocated with dvector() */
{
free((FREE_ARG) (v+nl-NR_END));
}
/* ------------------------------------------ */
void free_matrix(realValueNrUtil **m, long nrl, long /*nrh*/, long ncl, long /*nch*/)
/* free a realValueNrUtil matrix allocated by matrix() */
{
free((FREE_ARG) (m[nrl]+ncl-NR_END));
free((FREE_ARG) (m+nrl-NR_END));
}
/* ------------------------------------------ */
void free_dmatrix(realValueNrUtil **m, long nrl, long /*nrh*/, long ncl, long /*nch*/)
/* free a realValueNrUtil matrix allocated by dmatrix() */
{
free((FREE_ARG) (m[nrl]+ncl-NR_END));
free((FREE_ARG) (m+nrl-NR_END));
}
/* ------------------------------------------ */
void free_imatrix(int **m, long nrl, long /*nrh*/, long ncl, long /*nch*/)
/* free an int matrix allocated by imatrix() */
{
free((FREE_ARG) (m[nrl]+ncl-NR_END));
free((FREE_ARG) (m+nrl-NR_END));
}
/* ------------------------------------------ */
void free_submatrix(realValueNrUtil **b, long nrl, long /*nrh*/, long /*ncl*/, long /*nch*/)
/* free a submatrix allocated by submatrix() */
{
free((FREE_ARG) (b+nrl-NR_END));
}
/* ------------------------------------------ */
void free_convert_matrix(realValueNrUtil **b, long nrl, long /*nrh*/, long /*ncl*/, long /*nch*/)
/* free a matrix allocated by convert_matrix() */
{
free((FREE_ARG) (b+nrl-NR_END));
}
/* ------------------------------------------ */
void free_f3tensor(realValueNrUtil ***t, long nrl, long /*nrh*/, long ncl, long /*nch*/,long ndl, long /*ndh*/)
/* free a realValueNrUtil f3tensor allocated by f3tensor() */
{
free((FREE_ARG) (t[nrl][ncl]+ndl-NR_END));
free((FREE_ARG) (t[nrl]+ncl-NR_END));
free((FREE_ARG) (t+nrl-NR_END));
}
/* ------------------------------------------ */

