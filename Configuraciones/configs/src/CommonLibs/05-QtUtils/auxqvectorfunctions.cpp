#include <05-QtUtils/auxqvectorfunctions.h>

double meanDiffBetweenVectors(QVector<double> ref, QVector<double> sample)
{
    /*! \brief Devuelve la media de diferencia entre los valores de ambos arrays
     *
     *  Resta ambos arrays y divide la suma absoluta de las diferencias entre el numero de elemntos
     */

    double return_diff=0;

    for (int i=0; i<ref.count(); i++)
        return_diff+=abs(sample.at(i)-ref.at(i));

    return_diff=return_diff/ref.count();

    return return_diff;
}

QVector<double> matRow2QVector(cv::Mat img, int row)
{
    /*! \brief Convierte la fila 'row' de la imagen en un QVector
     */

    QVector<double> return_vec;

    for(int col=0; col<img.cols; col++)
    {
        double pix_debug=img.at<float>(row, col);
        return_vec.push_back(pix_debug);
    }

    return return_vec;
}

int sumQVector(QVector<double> vec)
{
    /*! \brief Devuelve la suma de todos los elementos del QVector
     */

    int return_sum=0;
    for(auto & elem: vec)
        return_sum+=elem;
    return return_sum;
}

bool isQVectorFullOf0s(QVector<double> vec)
{
    /*! \brief Devuelve booleano sobre si todos los elementos del vector son 0
     * /

    for(auto & elem: vec)
    {
        if (elem!=0) return false;
    }
    return true;
}
bool isQVectorFullOf0s(QVector<int> vec)
{
    /*! \brief Devuelve booleano sobre si todos los elementos del vector son 0
     */

    for(auto & elem: vec)
    {
        if (elem!=0) return false;
    }
    return true;
}

bool isQVectorFullOfNs(QVector<int> vec, int n)
{
    /*! \brief Devuelve booleano sobre si todos los elementos del vector son igual al valor n
     */

    for(auto & elem: vec)
    {
        if (elem!=n) return false;
    }
    return true;
}
