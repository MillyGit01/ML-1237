#ifndef HAMPELFILTER_H
#define HAMPELFILTER_H

#include "Filter.h"

class HampelFilter : public Filter
{  
    // https://es.mathworks.com/help/signal/ref/hampel.html
    // Limit: 1.4826 * MAD

    //Implementación del filtro de Hampel.
public:
    HampelFilter();
    HampelFilter(int halfSize, double nsigma = 3);
    void SetHalfSize(int halfSizeIn) {mHalfSize = halfSizeIn;}

    virtual void Apply(const double* data,int data_length,double* result);
    static void hampelFilter(const double *data, double *result, int data_length, int halfSize, double nsigma = 1.4826);

private:
    static void absDiff(const double *in1, const double *in2, double* out, int n_samples);

private:
    int mHalfSize;
    int mNSigma;
};

#endif // HAMPELFILTER_H
