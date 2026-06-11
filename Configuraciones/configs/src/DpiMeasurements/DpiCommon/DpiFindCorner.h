#ifndef DPIFINDCORNER_H
#define DPIFINDCORNER_H
#include <QObject>
#include <opencv2/opencv.hpp>
#include <QVector>
#include <QPoint>

class DpiFindCorner : public QObject
{
	Q_OBJECT
	QString mMeasName;
	const cv::Mat mInData;
	cv::Rect mInRegion;
	QVector<QPoint> mOutPoints;
	cv::Mat mOutColVector;
	cv::Mat mCornerMatrix;
	double mMinValue;
	double mMaxValue;
	QVector<double> mox;
	QVector<double> moy;
	struct Params
	{
		int channel=2;
		int sigma =3;
		int hHalfSize=7;
		int vSize=1;
		int maxCornerDesviation=25;
		bool doubleConv=true;
		bool smoothCorner=true;
		// Debug parameters
		bool debug = false;
		QString debug_filePath;

	};

	Params mParams;
public:
	DpiFindCorner(QString measurementName,const cv::Mat &inData, cv::Rect inRegion, double minValue, double maxValue)
		: mMeasName(measurementName), mInData(inData), mInRegion(inRegion), mMinValue(minValue),mMaxValue(maxValue)
	{

	}
	bool FindCorner();

	static bool FindCorner(const cv::Mat &inData,const cv::Rect &inRegion,double minValue, double maxValue, QVector<QPoint>&outPoints, Params params,cv::Mat &outColVector, cv::Mat* outCornerMatrix=nullptr);
	static bool CalculateGrad(const cv::Mat &inMatrix, cv::Mat &outGrad, int hHalfSize, int vSize);
	static void GetDevKernel(int inHHalfsize, int inVsize, cv::Mat &outKernel);
	static bool getRegion(const cv::Mat &inData, cv::Rect &outRegion, qreal rmin, qreal rmax, qreal zmin, qreal zmax, int step=1000);

	cv::Mat GetCornerMatrix(){return mCornerMatrix;}
	cv::Mat GetOutColVector(){return mOutColVector;}
	QVector<QPoint> GetOutPointsVector(){return mOutPoints;}
	bool GetOutPointsXY(QVector<double> &outx, QVector<double> &outy);
	int GetNPoints(){return mox.length();}
	bool loadFromXml(QString xmlPath);
	void setParams(Params params)					 { mParams = params; }
	void setCornerMatrix(cv::Mat matrix)					 { mCornerMatrix = matrix.clone(); }
	QString debugPath()							   { return mParams.debug_filePath; }
	void setDebugPath(QString path)				   { mParams.debug_filePath = path;}
	void setSmoothing(bool smooth)                 {mParams.smoothCorner = smooth;}
	void enableDebug(bool enable = true)				{ mParams.debug = enable; }
	void disableDebug(bool disable = true)			{ mParams.debug = !disable; }
};

#endif // DPIFINDCORNER_H
