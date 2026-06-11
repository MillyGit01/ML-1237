#ifndef NICETICKS
#define NICETICKS

/*
 * NiceNumbersForGraphLabels.h
 *
 *  Created on: 06/06/2012
 *      Author: developer
 */

double NNGL_NiceNum(double x,int round);
void NNGL_LooseLabel(double minIn,double maxIn,int nTicks,double* minOut,double* maxOut,int* nTicksOut,double* incOut,char fmtStr[6],int max_frac=-1);


#endif // NICETICKS

