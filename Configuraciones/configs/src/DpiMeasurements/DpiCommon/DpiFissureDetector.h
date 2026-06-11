#ifndef DPIFISSUREDETECTOR_H
#define DPIFISSUREDETECTOR_H

#include <opencv2/opencv.hpp>
#include <QVector>
#include <QPoint>
#include <QObject>
#include <DpiCommon/DpiPore.h>
#define GRAD 0
#define HAM 1

class DpiFissureDetector : public QObject
{
	Q_OBJECT
	QString mMeasName;
	const cv::Mat mInData;
	cv::Mat mDepthCoord;
	cv::Mat mRadiusCoord;
	cv::Mat mAngleCoord;
	cv::Mat mSensorCoord;
	cv::Mat mFilteredData;
	cv::Rect mROI;
	QList<cv::Rect> mIgnorePoints;
	struct Params
	{
		DpiPore::Criterion poreCriterion;
		int infLimit=35; ////numero de pixeles desde la arista hasta el límite inferior (positivo o negativo). Ej: 3 pixeles sobre la arista
		int supLimit=70;	//// numero de pixeles desde la arista hasta el límite superior (positivo o negativo). Ej: 10 pixeles sobre la arista
		int	fissureOnly = 0; /////Calcular solo faltas de material
		int method=GRAD; //// metodo de binarización de la imagen (implementado gradiente (GRAD) y hampel (HAM)
		int minBlobSize=10;
		int maxBlobSize=100000;
		int gradKernelSize=10;
		int hampelWindow=150;
		int hampelSigma=3;
		double rminCorner = 146.5;
		double rmaxCorner = 149;
		double zmaxCorner = 37;
		double zminCorner = 33;
		double gradMinValue = 10;
		double gradMaxValue = 80;
		double binGradThreshole = 10;
		double binHamThreshole = 0.5;
		bool filtSmallMass = true;
		bool ignorePoints = true;
		// Debug parameters
		bool debug = true;
		QString debug_filePath;
	};
	Params mParams;
private:
	QList<DpiPore> mGreenPores;
	QList<DpiPore> mRedDefects;
	QList<DpiPore> mOrangeDefects;

public:
	DpiFissureDetector(QString measurementName, const cv::Mat &inData)
	: mMeasName(measurementName), mInData(inData)
	{

	}
	//calculate
	bool detect();
	bool splitFilterData();
	void searchFissuresExec();
	QStringList getRedResults();
	QStringList getOrangeResults();
	//loading parameters
	bool loadFromXml(QString xmlPath);
	void setParams(Params params){mParams = params;}
	//debug
	void enableDebug(bool enable = true)				{ mParams.debug = enable; }
	void disableDebug(bool disable = true)			{ mParams.debug = !disable; }
	QString debugPath()							   { return mParams.debug_filePath; }
	void setDebugPath(QString path)				   { mParams.debug_filePath = path;}
	void setIgnorePoints(QList<cv::Rect> ignorePoints)		{mIgnorePoints = ignorePoints; mParams.ignorePoints = true;}
	int getFissureOnly()							{return mParams.fissureOnly;}
};

#endif // DPIFISSUREDETECTOR_H
