#ifndef _NR_UTILS_H_
#define _NR_UTILS_H_

typedef double realValueNrUtil;

//static realValueNrUtil sqrarg = 0;
//#define SQR(a) ((sqrarg=(a)) == 0.0 ? 0.0 : sqrarg*sqrarg)
inline realValueNrUtil SQR(realValueNrUtil a)
{
	return a == 0.0 ? 0 : a * a;
}

//static realValueNrUtil dsqrarg;
//#define DSQR(a) ((dsqrarg=(a)) == 0.0 ? 0.0 : dsqrarg*dsqrarg)
inline realValueNrUtil DSQR(realValueNrUtil a)
{
	return a == 0.0 ? 0.0 : a * a;
}

//static realValueNrUtil dmaxarg1,dmaxarg2;
//#define DMAX(a,b) (dmaxarg1=(a),dmaxarg2=(b),(dmaxarg1) > (dmaxarg2) ? (dmaxarg1) : (dmaxarg2))
inline realValueNrUtil DMAX(realValueNrUtil a, realValueNrUtil b)
{
	return a > b ? a : b;
}

//static realValueNrUtil dminarg1,dminarg2;
//#define DMIN(a,b) (dminarg1=(a),dminarg2=(b),(dminarg1) < (dminarg2) ? (dminarg1) : (dminarg2))
inline realValueNrUtil DMIN(realValueNrUtil a, realValueNrUtil b)
{
	return a < b ? a : b;
}

//static realValueNrUtil maxarg1,maxarg2;
//#define FMAX(a,b) (maxarg1=(a),maxarg2=(b),(maxarg1) > (maxarg2) ? (maxarg1) : (maxarg2))
inline realValueNrUtil FMAX(realValueNrUtil a, realValueNrUtil b)
{
	return a > b ? a : b;
}

//static realValueNrUtil minarg1,minarg2;
//#define FMIN(a,b) (minarg1=(a),minarg2=(b),(minarg1) < (minarg2) ? (minarg1) : (minarg2))
inline realValueNrUtil FMIN(realValueNrUtil a, realValueNrUtil b)
{
	return a < b ? a : b;
}

//static long lmaxarg1,lmaxarg2;
//#define LMAX(a,b) (lmaxarg1=(a),lmaxarg2=(b),(lmaxarg1) > (lmaxarg2) ? (lmaxarg1) : (lmaxarg2))
inline long LMAX(long a, long b)
{
	return a > b ? a : b;
}

//static long lminarg1,lminarg2;
//#define LMIN(a,b) (lminarg1=(a),lminarg2=(b),(lminarg1) < (lminarg2) ? (lminarg1) : (lminarg2))
inline long LMIN(long a, long b)
{
	return a < b ? a : b;
}

//static int imaxarg1,imaxarg2;
//#define IMAX(a,b) (imaxarg1=(a),imaxarg2=(b),(imaxarg1) > (imaxarg2) ? (imaxarg1) : (imaxarg2))
inline int IMAX(int a, int b)
{
	return a > b ? a : b;
}

//static int iminarg1,iminarg2;
//#define IMIN(a,b) (iminarg1=(a),iminarg2=(b),(iminarg1) < (iminarg2) ? (iminarg1) : (iminarg2))
inline int IMIN(int a, int b)
{
	return a < b ? a : b;
}

#define SIGN(a,b) ((b) >= 0.0 ? fabs(a) : -fabs(a))

void nrerror(const char error_text[]);
realValueNrUtil *vect_recipes(long nl, long nh);
int *ivect_recipes(long nl, long nh);
unsigned char *cvect_recipes(long nl, long nh);
unsigned long *lvect_recipes(long nl, long nh);
realValueNrUtil *dvect_recipes(long nl, long nh);
realValueNrUtil **matrix(long nrl, long nrh, long ncl, long nch);
realValueNrUtil **dmatrix(long nrl, long nrh, long ncl, long nch);
int  **imatrix(long nrl, long nrh, long ncl, long nch);
realValueNrUtil **submatrix(realValueNrUtil **a, long oldrl, long oldrh, long oldcl, long oldch, long newrl, long newcl);
realValueNrUtil **convert_matrix(realValueNrUtil *a, long nrl, long nrh, long ncl, long nch);
realValueNrUtil ***f3tensor(long nrl, long nrh, long ncl, long nch, long ndl, long ndh);
void free_vect_recipes(realValueNrUtil *v, long nl, long nh);
void free_ivect_recipes(int *v, long nl, long nh);
void free_cvect_recipes(unsigned char *v, long nl, long nh);
void free_lvect_recipes(unsigned long *v, long nl, long nh);
void free_dvect_recipes(realValueNrUtil *v, long nl, long nh);
void free_matrix(realValueNrUtil **m, long nrl, long nrh, long ncl, long nch);
void free_dmatrix(realValueNrUtil **m, long nrl, long nrh, long ncl, long nch);
void free_imatrix(int **m, long nrl, long nrh, long ncl, long nch);
void free_submatrix(realValueNrUtil **b, long nrl, long nrh, long ncl, long nch);
void free_convert_matrix(realValueNrUtil **b, long nrl, long nrh, long ncl, long nch);
void free_f3tensor(realValueNrUtil ***t, long nrl, long nrh, long ncl, long nch, long ndl, long ndh);


#endif /* _NR_UTILS_H_ */


