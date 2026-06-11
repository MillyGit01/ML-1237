#ifndef SAVGOLAYFILTER_H
#define SAVGOLAYFILTER_H

#include "Matrix.h"
#include "Filter.h"

template <class T>
class SavGolayFilter : public Filter
{
private:
    Matrix<T> sg;
public:
    SavGolayFilter(int filtLength,int filtDeg)
    {
        if (filtLength%2==0)
        {
            sg=Matrix<T>(0,0);
            return;
        }
        Matrix<T> vander=Matrix<T>::CreaVandermonde(-filtLength/2,filtLength/2,filtDeg);
        Matrix<T> transp=vander.Transposed();
        Matrix<T> prod_vt_v=transp*vander;
        Matrix<T> inv_prod=prod_vt_v.Inverted();
        Matrix<T> prod1=vander*inv_prod;
        sg=prod1*transp;
    }
    ~SavGolayFilter()
    {
        return;
    }

    virtual void Apply(const double* data,int data_length,double* result)
    {
        this->Run(data, result, data_length);
    }

    template <class T2>
    bool Run(const T2* data,T2* results,int n) const
    {
        if (n<sg.Rows())
            return false;
        int i,k,halfLength=sg.Rows()/2;
        float sum;
        Matrix<T> subm1=sg.SubMatrix(halfLength+1,sg.Rows()-1,0,sg.Cols()-1);
        Matrix<T> subm1Flip=subm1.FlipUd();
        Matrix<T> x1Flip(sg.Rows(),1);
        for (i=0;i<sg.Rows();i++)
            x1Flip[i][0]=data[sg.Rows()-i-1];
        Matrix<T> r1=subm1Flip*x1Flip;
        Matrix<T> subm2=sg.SubMatrix(0,halfLength-1,0,sg.Cols()-1);
        Matrix<T> subm2Flip=subm2.FlipUd();
        Matrix<T> x2Flip(sg.Rows(),1);
        for (i=0;i<sg.Rows();i++)
            x2Flip[i][0]=data[n-i-1];
        Matrix<T> r2=subm2Flip*x2Flip;

        for (i=0;i<halfLength;i++)
            results[i]=r1[i][0];
        for (;i<n-halfLength;i++)
        {
            for (k=-halfLength,sum=0;k<=halfLength;k++)
                sum+=data[k+i]*sg[halfLength][k+halfLength];
            results[i]=sum;
        }
        for (int i0=i;i<n;i++)
            results[i]=r2[i-i0][0];

        return true;
    }

};

#endif // SAVGOLAYFILTER_H
