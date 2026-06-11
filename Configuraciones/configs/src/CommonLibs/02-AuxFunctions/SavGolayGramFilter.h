#ifndef SAVGOLAYGRAMFILTER_H
#define SAVGOLAYGRAMFILTER_H

#include "Filter.h"
#include <opencv2/imgproc.hpp>

//TODO: extender a 2 dimensiones, hay que sustituir los productos escalares por
//      multiplicación de matrices para aceptar más de un punto

/**
* @brief The SavGolayGramFilter class
*        Implementa el filtro de Savitzky Golay utilizando polinomios de Gram
*        Mejora el funcionamiento del filtro en los bordes del vector
*        P. A. Gorry, “General Least-Squares Smoothing and Differentiation by
*        the Convolution (Savitzky-Golay) Method,” Analytical Chemistry,
*        vol. 62, no. 6, pp. 570–573, 1990, doi: 10.1021/ac00205a007.
*/
class SavGolayGramFilter : public Filter
{
public:
	SavGolayGramFilter();
	SavGolayGramFilter(int filt_length, int poly_order, int deriv_order=0);

	virtual void Apply(const double* data,int data_length,double* result);

	/**
	 * @brief Apply. Con este prototipo acepta una matriz y aplica el filtro fila a fila
	 * @param data
	 * @param out
	 */
	virtual void Apply(const cv::Mat& data, cv::Mat& out);

private:
	cv::Mat ComputeConvolutionWeights(int halfSizeWindow, int polyOrder, int derivOrder);
	double Weight(int i, int t, int halfSizeWindow, int polyOrder, int derivOrder);
	int GenFact(int a,int b);
	double GramPoly(int i, int halfSizeWindow, int polyOrder, int derivOrder);
private:
	int mPolyOrder;
	int mHalfSizeWindow;
	int mDerivOrder;

	cv::Mat mWeightsTable;
	cv::Mat mWeightsTableT;

};

#endif // SAVGOLAYGRAMFILTER_H


