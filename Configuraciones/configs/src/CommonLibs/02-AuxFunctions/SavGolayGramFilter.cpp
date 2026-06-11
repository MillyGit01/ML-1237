#include "SavGolayGramFilter.h"

#include <QDebug>

SavGolayGramFilter::SavGolayGramFilter()
{
	mPolyOrder=3;
	mHalfSizeWindow=3;
	mDerivOrder=0;
	mWeightsTable = ComputeConvolutionWeights(mHalfSizeWindow, mPolyOrder, mDerivOrder);
	mWeightsTableT = mWeightsTable.t();
}

SavGolayGramFilter::SavGolayGramFilter(int filtLength, int poly_order, int deriv_order)
{
	if (filtLength%2==0)
	{
		qDebug() << "El tamaño del filtro tiene que ser impar";
		return;
	}


	mPolyOrder = poly_order;
	mHalfSizeWindow = (filtLength-1)/ 2;
	mDerivOrder = deriv_order;

	mWeightsTable = ComputeConvolutionWeights(mHalfSizeWindow, mPolyOrder, mDerivOrder);
	mWeightsTableT = mWeightsTable.t();
}

void SavGolayGramFilter::Apply(const double *data, int data_length, double *result)
{
	cv::Mat in_data(1,data_length, CV_64F);
	memcpy((double*)in_data.data, data, data_length * sizeof(double));
	cv::Mat out_data(1,data_length, CV_64F);

	Apply(in_data, out_data);

	memcpy(result, (double*)out_data.data, data_length * sizeof(double));

}

void SavGolayGramFilter::Apply(const cv::Mat &in_data, cv::Mat &out_data)
{
	int window = 2*mHalfSizeWindow+1;
	int data_length = in_data.cols;

	cv::Mat kernel = mWeightsTableT.row(mHalfSizeWindow);
	cv::filter2D(in_data, out_data, CV_64F, kernel);

	for(int i = 0; i < mHalfSizeWindow; i++)
	{
		kernel = mWeightsTableT.row(i);
		cv::Mat aux = in_data(cv::Range::all(), cv::Range(0,window));
		cv::Mat result = kernel * aux.t();
		for(int j=0; j<result.cols; j++)
			out_data.at<double>(j,i) = result.at<double>(0,j);
	}

	for(int i = mHalfSizeWindow; i > 0; i--)
	{
		kernel = mWeightsTableT.row(mWeightsTable.rows - i);
		cv::Mat aux = in_data(cv::Range::all(), cv::Range(data_length - window, data_length));
		cv::Mat result = kernel * aux.t();
		for(int j=0; j<result.cols; j++)
			out_data.at<double>(j,data_length-i) = result.at<double>(0,j);
	}

}

cv::Mat SavGolayGramFilter::ComputeConvolutionWeights(int halfSizeWindow, int polyOrder, int derivOrder)
{
	cv::Mat out(2*halfSizeWindow+1, 2*halfSizeWindow+1, CV_64F);

	for(int i = -halfSizeWindow; i <= halfSizeWindow; i++)
		for(int t = -halfSizeWindow; t <= halfSizeWindow; t++)
			out.at<double>(i + halfSizeWindow, t + halfSizeWindow) = Weight(i, t, halfSizeWindow, polyOrder, derivOrder);

	return out;
}

double SavGolayGramFilter::Weight(int i, int t, int halfSizeWindow, int polyOrder, int derivOrder)
{
	double w = 0;
	for(int k = 0; k <= polyOrder; k++)
		w = w + (2*k+1) * double(GenFact(2*halfSizeWindow,k) / double(GenFact(2*halfSizeWindow+k+1,k+1))) *
					GramPoly(i,halfSizeWindow,k,0)*GramPoly(t,halfSizeWindow,k,derivOrder);

	return w;
}

int SavGolayGramFilter::GenFact(int a, int b)
{
	int gf = 1;
	for(int j=a-b+1; j <= a; j++)
		gf = gf * j;

	return gf;
}

double SavGolayGramFilter::GramPoly(int i, int halfSizeWindow, int polyOrder, int derivOrder)
{
	if(polyOrder > 0)
	{
		return double(4*polyOrder-2)/double(polyOrder*(2*halfSizeWindow-polyOrder+1))*
				(i*GramPoly(i,halfSizeWindow,polyOrder-1,derivOrder) +
				derivOrder * GramPoly(i,halfSizeWindow,polyOrder-1,derivOrder-1)) -
				double((polyOrder-1)*(2*halfSizeWindow+polyOrder))/double(polyOrder*(2*halfSizeWindow-polyOrder+1)) * GramPoly(i,halfSizeWindow,polyOrder-2,derivOrder);
	}
	else if(polyOrder==0 && derivOrder == 0)
		return 1;
	else
		return 0;
}
