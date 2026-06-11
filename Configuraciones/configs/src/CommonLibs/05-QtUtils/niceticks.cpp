#include "niceticks.h"

#include <math.h>
#include <stdio.h>

// De "Nice Numbers for Graph Labels", Paul Heckbert
// ftp://ftp-graphics.stanford.edu/pub/Graphics/GraphicsGems/Gems/

#define MAX(x,y) (((x)>=(y)) ? (x) : (y))


/* expt(a,n)=a^n for integer n */

#ifdef POW_NOT_TRUSTWORTHY
/* if roundoff errors in pow cause problems, use this: */

double expt(double a,int n)
{
    double x;

    x = 1.;
    if (n>0) for (; n>0; n--) x *= a;
    else for (; n<0; n++) x /= a;
    return x;
}

#else
#define expt(a, n) pow((a), (double)(n))
#endif

double NNGL_NiceNum(double x,int round)
{
    /*
     * nicenum: find a "nice" number approximately equal to x.
     * Round the number if round=1, take ceiling if round=0
     */

    int expv;				/* exponent of x */
    double f;				/* fractional part of x */
    double nf;				/* nice, rounded fraction */

    expv = floor(log10(x));
    f = x/expt(10., expv);		/* between 1 and 10 */
    if (round)
    if (f<1.5) nf = 1.;
    else if (f<3.) nf = 2.;
    else if (f<7.) nf = 5.;
    else nf = 10.;
    else
    if (f<=1.) nf = 1.;
    else if (f<=2.) nf = 2.;
    else if (f<=5.) nf = 5.;
    else nf = 10.;
    return (nf*expt(10., expv));
}

/*
 * loose_label: demonstrate loose labeling of data range from min to max.
 * (tight method is similar)
 */
void NNGL_LooseLabel(double minIn,double maxIn,int nTicks,double* minOut,double* maxOut,int* nTicksOut,double* incOut,char fmtStr[6],int max_frac)
{
    int nfrac;
    double d;				/* tick mark spacing */
    double range;
    int done;

    /* we expect min!=max */
    range = NNGL_NiceNum(maxIn-minIn, 0);
    for (done=0;! done;)
    {
        d = NNGL_NiceNum(range/(nTicks-1), 1);
        nfrac = MAX(-floor(log10(d)), 0);	/* # of fractional digits to show */
        if (max_frac>=0 && nfrac>max_frac)
        {
            nTicks--;
            continue;
        }
        *minOut = floor(minIn/d)*d;
        *maxOut = ceil(maxIn/d)*d;
     //   printf("graphmin=%g graphmax=%g increment=%g\n", *minOut, *maxOut , d);
        if (*maxOut-*minOut < d*(nTicks-1)*0.9)
        {
            if ((range-d)+*minOut > maxIn)
                range-=d;
            else
                nTicks--;
        }
        else if (*maxOut-*minOut > d*(nTicks-1)*1.1)
        {
            if ((range-d)+*minOut > maxIn)
                range-=d;
            else
                nTicks++;
        }
        else
            done=1;
   }
    if (fmtStr!=NULL)
    {
        if (fabs(*maxOut)>=1e5 || fabs(*minOut)>=1e5)
            sprintf(fmtStr,"%%.2e");
        else if (fabs(*maxOut)<1e-4 && fabs(*minOut)<1e-4)
            sprintf(fmtStr,"%%.2e");
        else
            sprintf(fmtStr, "%%.%df", nfrac);	/* simplest axis labels */
    }
    if (incOut!=NULL)
        *incOut=d;
    if (nTicksOut!=NULL)
        *nTicksOut=nTicks;

    // TODO: comprobar min=negativo, max=positivo
}

