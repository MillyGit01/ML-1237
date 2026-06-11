#ifndef MEDIANFILTER1D_H
#define MEDIANFILTER1D_H

#include "Filter.h"

class MedianFilter1D : public Filter
{
public:
    MedianFilter1D();
    MedianFilter1D(int fullSize);
    void SetSize(int fullSizeIn) {this->fullSize = fullSizeIn;}
    virtual void Apply(const double* data,int data_length,double* result);
public:
    static void Median(const double* in_array,int in_length,int median_full_length,double* out_array);
    static void MedianOrderedVector(const double *in, double *out, int n_samples, int window_size);
    static void MedianDoubleTree(const double *in, double *out, int n_samples, int window_size);
    static void MedMadDoubleTree(const double *in, double *out_med, double *out_mad, int n_samples, int window_size);
    static double Median(const double *in, int n);
    template<typename T> static T Median(const T *in, int n);
private:
    int fullSize;
};

#endif // MEDIANFILTER1D_H
