#include "FilterIIR.h"

/**
 * @brief FilterIIR::FilterIIR
 * @param b_init
 * @param b_length
 * @param a_init
 * @param a_length
 */
FilterIIR::FilterIIR(const double* b_init,int b_length,const double* a_init,int a_length) : Filter()
{
    b.resize(b_length);
    memcpy(b.data(),b_init,b_length*sizeof(double));
    xk.resize(b_length);
    a.resize(a_length);
    memcpy(a.data(),a_init,a_length*sizeof(double));
    fk.resize(a_length);
}

void FilterIIR::Apply(const double* data,int data_length,double* result)
{
    memset(xk.data(),0,xk.length()*sizeof(double));
    memset(fk.data(),0,fk.length()*sizeof(double));
    for (int i=0;i<data_length;i++)
    {
        DesplazaTabla(xk.data(),xk.length());
        DesplazaTabla(fk.data(),fk.length());
        xk[0]=data[i];
        fk[0]=ProductoEscalar(xk.constData(),b.constData(),b.length()) -
              ProductoEscalar(fk.constData()+1,a.constData()+1,a.length()-1);
        result[i]=fk[0];
    }
}

void FilterIIR::DesplazaTabla(double* t,int n)
{
    for (int i=n-1;i>0;i--)
        t[i]=t[i-1];
}

double FilterIIR::ProductoEscalar(const double* t1,const double* t2,int n)
{
    double sum=0;
    for (int i=0;i<n;i++)
        sum+=t1[i]*t2[i];
    return sum;
}
