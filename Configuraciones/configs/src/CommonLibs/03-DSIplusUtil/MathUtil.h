/********************************************************************
============================================================================
 Name        : MathUtil.h
 Author      : Jorge Marina Juárez (DSI+)
 Version     : 1.0
 Date		 : 02/06/2011
 Copyright   : 2011 DSI+
 WEB		 : http://www.dsiplus.es
 Description : Diversas funciones matemáticas útiles.
============================================================================
http://www.dsiplus.es

Copyright (c) 2011, DSI+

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

#ifndef MATHUTIL_H_
#define MATHUTIL_H_

#define ERR_ZERO_DIVISION		-60		//!<Indica una división por 0.
#define ERR_OUT_BOUNDS			-61		//!<Indica que se han excedido los límites del array
#define ERR_NOT_ENOUGH_POINTS	-62

/**
 * \ingroup dsiplusutil
 *
 */
float MinF(float *, int nData);

/**
 * \ingroup dsiplusutil
 *
 */
double MinD(double *, int nData);

/**
 * \ingroup dsiplusutil
 *
 */
float MaxF(float *, int nData);

/**
 * \ingroup dsiplusutil
 *
 */
double MaxD(double *, int nData);

/**
 * \ingroup dsiplusutil
 *
 */
void MinMaxF(float *, int nData, float *min, float *max);

/**
 * \ingroup dsiplusutil
 *
 */
void MinMaxD(double *, int nData, double *min, double *max);

/**
 * \ingroup dsiplusutil
 *
 */
int CalcularRecta(float *x_perfil, float *y_perfil, int nPuntos, float *polinomio);
/**
 * \ingroup dsiplusutil
 *
 */
int CalculaIndice(float *x_perfil, int nDatos, float x, int *indice);

//Funciones estadísticas
/**
 * \ingroup dsiplusutil
 *
 */
double MeanD(double *nums, int nDatos);
/**
 * \ingroup dsiplusutil
 *
 */
double StdDevD(double *nums, int nDatos);
/**
 * \ingroup dsiplusutil
 *
 */
float MeanF(float *nums, int nDatos);
/**
 * \ingroup dsiplusutil
 *
 */
float StdDevF(float *nums, int nDatos, float *mean);

/**
 * \ingroup dsiplusutil
 * 1D convolution /////////////////////////////////////////////////////////////
 * We assume input and kernel signal start from t=0. (The first element of
 * kernel and input signal is at t=0)
 * it returns false if parameters are not valid.
 */


double Median(const double *in, int n);
double MedianStd(double *nums, int nDatos);
bool convolve1D(float* in, float* out, int size, float* kernel, int kernelSize);
bool convolve1D(double* in, double* out, int size, double* kernel, int kernelSize);


/**
 * \ingroup dsiplusutil
 * 2D convolution (No Optimization) ///////////////////////////////////////////
 * Simplest 2D convolution routine. It is easy to understand how convolution
 * works, but is very slow, because of no optimization.
 */
bool convolve2DSlow(unsigned char* in, unsigned char* out, int sizeX, int sizeY, float* kernel, int kSizeX, int kSizeY);



/**
 * \ingroup dsiplusutil
 * 2D convolution /////////////////////////////////////////////////////////////
 * 2D data are usually stored as contiguous 1D array in computer memory.
 * So, we are using 1D array for 2D data.
 * 2D convolution assumes the kernel is center originated, which means, if
 * kernel size 3 then, k[-1], k[0], k[1]. The middle of index is always 0.
 * The following programming logics are somewhat complicated because of using
 * pointer indexing in order to minimize the number of multiplications.
 * It returns false if parameters are not valid.
 */
bool convolve2D(unsigned char* in, unsigned char* out, int sizeX, int sizeY, float* kernel, int kSizeX, int kSizeY);
bool convolve2D(unsigned short* in, unsigned short* out, int sizeX, int sizeY, float* kernel, int kSizeX, int kSizeY);
bool convolve2D(int* in, int* out, int sizeX, int sizeY, float* kernel, int kSizeX, int kSizeY);
bool convolve2D(float* in, float* out, int sizeX, int sizeY, float* kernel, int kSizeX, int kSizeY);
bool convolve2D(double* in, double* out, int sizeX, int sizeY, double* kernel, int kSizeX, int kSizeY);



/**
 * \ingroup dsiplusutil
 * 2D separable convolution ///////////////////////////////////////////////////
 * If the MxN kernel can be separable to (Mx1) and (1xN) matrices, the
 * multiplication can be reduced to M+N comapred to MxN in normal convolution.
 * It does not check the output is excceded max for performance reason. And we
 * assume the kernel contains good(valid) data, therefore, the result cannot be
 * larger than max.
 * It returns false if parameters are not valid.
 */
bool convolve2DSeparable(unsigned char* in, unsigned char* out, int sizeX, int sizeY, float* xKernel, int kSizeX, float* yKernel, int kSizeY);
bool convolve2DSeparable(unsigned short* in, unsigned short* out, int sizeX, int sizeY, float* xKernel, int kSizeX, float* yKernel, int kSizeY);
bool convolve2DSeparable(int* in, int* out, int sizeX, int sizeY, float* xKernel, int kSizeX, float* yKernel, int kSizeY);
bool convolve2DSeparable(float* in, float* out, int sizeX, int sizeY, float* xKernel, int kSizeX, float* yKernel, int kSizeY);
bool convolve2DSeparable(double* in, double* out, int sizeX, int sizeY, double* xKernel, int kSizeX, double* yKernel, int kSizeY);



/**
 * \ingroup dsiplusutil
 * 2D convolution Fast ////////////////////////////////////////////////////////
 * In order to improve the performance, this function uses multple cursors of
 * input signal. It avoids indexing input array during convolution. And, the
 * input signal is partitioned to 9 different sections, so we don't need to
 * check the boundary for every samples.
 */
bool convolve2DFast(unsigned char* in, unsigned char* out, int sizeX, int sizeY, float* kernel, int kSizeX, int kSizeY);
bool convolve2DFast2(unsigned char* in, unsigned char* out, int sizeX, int sizeY, int* kernel, float factor, int kSizeX, int kSizeY);

///Funciones para operaciones con matrices.
/**
 * Estructura que define una matriz de flotantes.
 */
typedef struct
{
	int rows,cols;
	float** data;
} matrizStr;

matrizStr CreaMatriz(int fi,int co);
void BorraMatriz(matrizStr* m);
void EscribeMatriz(matrizStr m);
matrizStr CreaVandermonde(int iMin,int iMax,int deg);
matrizStr Transpuesta(matrizStr m);
matrizStr Producto(matrizStr m1,matrizStr m2);
matrizStr Adjunta(matrizStr m,int row,int col);
float Determinante(matrizStr m);
matrizStr Inversa(matrizStr m);

/**
 * \ingroup dsiplusutil
 * Filtro de Savitzky-Golay.
 */
float* SavGolayGetFilter(int filtLength,int filtDeg);
/**
 * \ingroup dsiplusutil
 * Aplicación de un filtro de Savitzky-Golay sobre un array de datos pasado como parámetro.
 */
int SavGolayRunFilter(const float* data,float* results,int n,const float* filter,int filtLength);

#endif /* MATHUTIL_H_ */
