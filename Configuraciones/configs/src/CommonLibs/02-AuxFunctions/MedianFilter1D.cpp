#include "MedianFilter1D.h"
#include <QVector>
#include <QList>
#include <algorithm>
#include <MediatorClass.h>

MedianFilter1D::MedianFilter1D() : Filter()
{
    this->fullSize = 3;
}

MedianFilter1D::MedianFilter1D(int fullSizeIn) : Filter()
{
    this->fullSize = fullSizeIn;
}

void MedianFilter1D::Apply(const double *data, int data_length, double *result)
{
    MedianFilter1D::Median(data, data_length, this->fullSize, result);
}

void MedianFilter1D::Median(const double *in_array, int in_length, int median_full_length, double *out_array)
{
    int median_half_length=median_full_length/2;
    int i;
    for (i=0;i<median_half_length;i++)
        out_array[i]=Median(in_array,i+median_half_length+1);
    for (;i<in_length-median_half_length;i++)
        out_array[i]=Median(in_array+i-median_half_length,median_full_length);
    for (;i<in_length;i++)
        out_array[i]=Median(in_array+i-median_half_length,in_length-(i-median_half_length));
}

void MedianFilter1D::MedianOrderedVector(const double *in, double *out, int n_samples, int window_size)
{
    QList<double> ventana;
    int median_half_lenght = window_size/2;

    // Inicializar ventana
    for(int j=0; j<median_half_lenght; j++)
        ventana.push_back(in[j]);
    std::sort(ventana.begin(), ventana.end());

    int i=0;
    // Borde izquierdo
    for(; i < median_half_lenght +1 ; i++)
    {
        double go_in = in[i+median_half_lenght];
        QList<double>::iterator it = std::upper_bound(ventana.begin(), ventana.end(), go_in);
        ventana.insert(it, go_in);
        out[i] = (ventana[ventana.count()/2]);

    }

    // Zona central
    for(; i <n_samples - median_half_lenght; i++)
    {
        double go_in = in[i+median_half_lenght];
        double go_out = in[i-median_half_lenght-1];

        QList<double>::iterator it_fuera = std::upper_bound(ventana.begin(), ventana.end(), go_out);
        ventana.erase(it_fuera-1);
        QList<double>::iterator it_dentro = std::upper_bound(ventana.begin(), ventana.end(), go_in);
        ventana.insert(it_dentro, go_in);

        out[i] = (ventana[ventana.count()/2]);
    }

    //Borde derecho
    for (; i < n_samples; i++)
    {      
        double go_out = in[i - median_half_lenght - 1];
        QList<double>::iterator it_fuera = std::upper_bound(ventana.begin(), ventana.end(), go_out);
        ventana.erase(it_fuera-1);

        out[i] = (ventana[ventana.count()/2]);
    }
}

void MedianFilter1D::MedianDoubleTree(const double *in, double *out, int n_samples, int window_size)
{
        int median_half_lenght = window_size/2;
        MediatorClass<double> m(window_size);
        for(int j=0; j<median_half_lenght; j++)
        {
            m.insert(in[j]);
        }

        int i;
        for(i=0; i < n_samples - median_half_lenght ; i++)
        {
            m.insert(in[i+median_half_lenght]);
            out[i] = m.getMedian();
        }

        for (; i < n_samples; i++)
        {
            m.remove();
            out[i] = m.getMedian();
        }

}

/**
 * @brief MedianFilter1D::MedMadDoubleTree Método para el cálculo del filtro de mediana que también calcula el MAD(Median Absolute Deviation) del vector.
 * @param in Array de entrada
 * @param out_med Array de salida en el que se vuelcan los valores tras el filtrado
 * @param out_mad Array de salida en el que se vuelcan los valores del MAD (@link https://en.wikipedia.org/wiki/Median_absolute_deviation )
 * @param n_samples Tamaño de los arrays
 * @param window_size Tamaño de la ventana
 */
void MedianFilter1D::MedMadDoubleTree(const double *in, double *out_med, double *out_mad, int n_samples, int window_size)
{
    int median_half_lenght = window_size/2;
    MediatorClass<double> m(window_size);
    double ventana_mad[window_size];
    // Inicializar ventana
    for(int j=0; j<median_half_lenght; j++)
    {
        m.insert(in[j]);
    }

    int i;
    // Borde izquierdo y zona central
    for(i=0; i < n_samples - median_half_lenght ; i++)
    {
        m.insert(in[i+median_half_lenght]);
        double window_median=m.getMedian();
        out_med[i] = window_median;
        //Mad
        double* window_ptr=m.getWindow();
        for (int k=0; k<window_size; k++)
        {
            ventana_mad[k]=std::abs(window_ptr[k]-window_median);
        }
        double window_mad=Median(ventana_mad,window_size);
        out_mad[i]=(window_mad);
    }
    //Borde derecho
    for (; i < n_samples; i++)
    {
        m.remove();
        out_med[i] = m.getMedian();
    }

}

#define ELEM_SWAP(a,b) { swap_aux=(a);(a)=(b);(b)=swap_aux; }

double MedianFilter1D::Median(const double *in, int n)
{
    QVector<double> copy(n);
    double* arr=copy.data();
    memcpy(arr,in,n*sizeof(double));

    double swap_aux;
    int low, high ;
    int median;
    int middle, ll, hh;
    low = 0 ; high = n-1 ; median = (low + high) / 2;
    for (;;)
    {
        if (high <= low) /* One element only */
        {
            return arr[median] ;
        }
        if (high == low + 1)
        { /* Two elements only */
            if (arr[low] > arr[high])
                ELEM_SWAP(arr[low], arr[high]) ;
            return arr[median] ;
        }
        /* Find median of low, middle and high items; swap into position low */
        middle = (low + high) / 2;
        if (arr[middle] > arr[high])
            ELEM_SWAP(arr[middle], arr[high]) ;
        if (arr[low] > arr[high])
            ELEM_SWAP(arr[low], arr[high]) ;
        if (arr[middle] > arr[low])
            ELEM_SWAP(arr[middle], arr[low]) ;
        /* Swap low item (now in position middle) into position (low+1) */
        ELEM_SWAP(arr[middle], arr[low+1]) ;
        /* Nibble from each end towards middle, swapping items when stuck */
        ll = low + 1;
        hh = high;
        for (;;)
        {
            do ll++; while (arr[low] > arr[ll]) ;
            do hh--; while (arr[hh] > arr[low]) ;
            if (hh < ll)
                break;
            ELEM_SWAP(arr[ll], arr[hh]) ;
        }
        /* Swap middle item (in position low) back into correct position */
        ELEM_SWAP(arr[low], arr[hh]) ;
        /* Re-set active partition */
        if (hh <= median)
            low = ll;

        if (hh >= median)
            high = hh - 1;
    }
    return -1.0;
}


template<typename T>
T MedianFilter1D::Median(const T *in, int n)
{
    QVector<T> copy(n);
    T* arr=copy.data();
    memcpy(arr,in,n*sizeof(T));

    T swap_aux;
    int low, high ;
    int median;
    int middle, ll, hh;
    low = 0 ; high = n-1 ; median = (low + high) / 2;
    for (;;)
    {
        if (high <= low) /* One element only */
        {
            return arr[median] ;
        }
        if (high == low + 1)
        { /* Two elements only */
            if (arr[low] > arr[high])
                ELEM_SWAP(arr[low], arr[high]) ;
            return arr[median] ;
        }
        /* Find median of low, middle and high items; swap into position low */
        middle = (low + high) / 2;
        if (arr[middle] > arr[high])
            ELEM_SWAP(arr[middle], arr[high]) ;
        if (arr[low] > arr[high])
            ELEM_SWAP(arr[low], arr[high]) ;
        if (arr[middle] > arr[low])
            ELEM_SWAP(arr[middle], arr[low]) ;
        /* Swap low item (now in position middle) into position (low+1) */
        ELEM_SWAP(arr[middle], arr[low+1]) ;
        /* Nibble from each end towards middle, swapping items when stuck */
        ll = low + 1;
        hh = high;
        for (;;)
        {
            do ll++; while (arr[low] > arr[ll]) ;
            do hh--; while (arr[hh] > arr[low]) ;
            if (hh < ll)
                break;
            ELEM_SWAP(arr[ll], arr[hh]) ;
        }
        /* Swap middle item (in position low) back into correct position */
        ELEM_SWAP(arr[low], arr[hh]) ;
        /* Re-set active partition */
        if (hh <= median)
            low = ll;

        if (hh >= median)
            high = hh - 1;
    }
    return (T) -1.0;

}

template float MedianFilter1D::Median(const float* in,int n);
template int MedianFilter1D::Median(const int* in,int n);
template short MedianFilter1D::Median(const short* in,int n);

#undef ELEM_SWAP


