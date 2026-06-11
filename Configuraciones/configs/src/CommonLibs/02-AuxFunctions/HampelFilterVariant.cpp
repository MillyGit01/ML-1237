#include "HampelFilterVariant.h"
#include <QVector>
#include <QtMath>
#include "MedianFilter1D.h"
#include <immintrin.h>

#define MEDIAN_DOUBLE_TREE

HampelFilterVariant::HampelFilterVariant()
{
    mHalfSize = 3;
}

HampelFilterVariant::HampelFilterVariant(int in_halfSize, double nsigma)
{
    mHalfSize = in_halfSize;
    mNSigma = nsigma;
}

void HampelFilterVariant::Apply(const double *data, int data_length, double *result)
{
    hampelFilter(data, result, data_length, mHalfSize, mNSigma);
}

void HampelFilterVariant::hampelFilter(const double *data, double *result, int data_length, int halfSize, double nsigma)
{
    QVector<double> abs_deviation(data_length);
    QVector<double> in_median(data_length);
    QVector<double> MAD(data_length);

#ifdef MEDIAN_DOUBLE_TREE
    MedianFilter1D::MedianDoubleTree(data, in_median.data(), data_length, 2*halfSize+1);
    absDiff(data, in_median.data(), abs_deviation.data(), data_length);
    MedianFilter1D::MedianDoubleTree(abs_deviation.data(), MAD.data(), data_length, 2*halfSize+1);
#else
    MedianFilter1D::MedianOrderedVector(data, in_median.data(), data_length, 2*halfSize+1);
    absDiff(data, in_median.data(), abs_deviation.data(), data_length);
    MedianFilter1D::MedianOrderedVector(abs_deviation.data(), MAD.data(), data_length, 2*halfSize+1);
#endif
    for(int i = 0; i < data_length; i++)
    {
        if(qFabs(abs_deviation[i] - in_median[i]) < MAD[i] * 1.4826 * nsigma)
            result[i] = data[i];
        else
            result[i] = in_median[i];
    }
}

void HampelFilterVariant::absDiff(const double *in1, const double *in2, double *out, int n_samples)
{
#ifdef AVX
    for (int i=0; i <= n_samples-4; i+=4)
    {
//        // Intrinsic AVX syntax
        __m256d x = _mm256_loadu_pd(in1+i); // Load two x elements
        __m256d y = _mm256_loadu_pd(in2+i); // Load two y elements
        __m256d sum = _mm256_sub_pd(x, y); // Compute two sum elements

        __m256d sign_bit = _mm256_set1_pd(-0.0f);
        __m256d sum_abs = _mm256_andnot_pd(sign_bit, sum);

        _mm256_storeu_pd(out+i, sum_abs); // Store two sum elements
    }

    for (int i=n_samples-4+1; i < n_samples; i++)
            out[i] = qFabs(in1[i] - in2[i]);
#else
    for (int i=0; i < n_samples; i++)
    {
        out[i] = qFabs(in1[i] - in2[i]);
    }
#endif
}

