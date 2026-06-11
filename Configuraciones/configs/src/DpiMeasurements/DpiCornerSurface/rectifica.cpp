#include <02-AuxFunctions/SavGolayFilter.h> //incluir en el nuevo dpicornerpore
#include <QElapsedTimer>
#include <02-AuxFunctions/MathUtil.h>
#include "DpiMeasurements/DpiCommon/Blobs.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <02-AuxFunctions/MedianFilter1D.h>

void Rectifica_Imagen(cv::Mat &mz, cv::Mat &mx,int invert_plano,cv::Mat &outz,cv::Mat &outx, int pixel_inicio_busqueda_arista)
{

    cv::Mat distancias;
    cv::sqrt(mz.mul(mz)+mx.mul(mx),distancias);
    //busqueda de mayores cambios en las distancias:
    cv::Mat grad1(mz.rows,mz.cols,CV_64F);
    cv::Mat grad21(mz.rows,mz.cols,CV_64F);
    QVector<double>Kernel1{-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,1,1,1,1,1,1,1,1,1,1,1,1};
    bool ret11 = convolve1D((double*)mz.ptr(),(double*)grad1.ptr(),mz.cols*mz.rows,Kernel1.data(),Kernel1.length());
    bool ret111 = convolve1D((double*)grad1.ptr(),(double*)grad21.ptr(),grad1.cols*grad1.rows,Kernel1.data(),Kernel1.length());


    //calculo de matriz de distancias candidato a franja central
    cv::Mat a(grad1.rows,grad1.cols,CV_8U);
    a=abs(grad1)>100*0x01;
    //ReadWriteMatRaw::WriteMatRaw("/home/rosana/prueba_outliers/a.raw",'w',a);
    //limpieza matriz candidatos: quitamos zonas pequeñas y ruido
    cv::Size  ksize1=cv::Size(5,5);
    cv::Mat kernel1=cv::getStructuringElement(cv::MORPH_RECT,ksize1);
    cv::morphologyEx(a,a,cv::MORPH_OPEN,kernel1);
    //ReadWriteMatRaw::WriteMatRaw("/home/rosana/prueba_outliers/a.raw",'w',a);
    //dilatamos la matriz resultante para que no haya ningún punto de la arista sin unir.
    ksize1=cv::Size(5,35);
    kernel1=cv::getStructuringElement(cv::MORPH_RECT,ksize1);
    cv::morphologyEx(a,a,cv::MORPH_DILATE,kernel1);

    //calculo de la arista que pasa por la franja central del disco
    QVector<double> ventilado(grad1.rows);
    //ReadWriteMatRaw::WriteMatRaw("/home/rosana/prueba_outliers/a.raw",'w',a);
    //tomamos primer punto encontrado de cada fila
    for (int i=0;i<grad1.rows;i++)
    {
        for (int k = pixel_inicio_busqueda_arista; k <grad1.cols; k++)
        {
            if (a.at<uchar>(i,k)>0)
            {
                ventilado[i]=k;
                break;
            }
        }
    }




    //suavizamos la arista obtenida
    QVector<double> ventilado_s(ventilado.length());
    SavGolayFilter<double> golfventilado(1001,3);
    golfventilado.Apply(ventilado.data(),ventilado.length(),ventilado_s.data());
    //modificamos los mapas para que el disco esté rectificado:
    for(int i =0; i<outz.rows;i++)
    {
        memcpy((double*)outz.ptr(i),(double*)mz.ptr(i)+(int)ventilado_s[i]-700,sizeof (double)*outz.cols);
        memcpy((double*)outx.ptr(i),(double*)mx.ptr(i)+(int)ventilado_s[i]-700,sizeof (double)*outx.cols);

    }

}
