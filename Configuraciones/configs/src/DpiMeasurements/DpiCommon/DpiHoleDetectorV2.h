#ifndef DPIHOLEDETECTOR_H
#define DPIHOLEDETECTOR_H
#include <opencv2/opencv.hpp>
#include <QObject>

class DpiHoleDetectorV2 : public QObject
{
    Q_OBJECT
        QString mMeasName;
	const cv::Mat mInImg;
	int mHolesFound = 0;

        struct Params
        {

	double  detectionLimit_mm = 0.07;
	bool    invertedDepth = false;
	int     filter_hampelWindow = 5;
	int     filter_hampelSigma = 2;
	int     holesDilatingSize = 150;
	int     holesSecondOpeningSize = 70;
	int		doubleHampel = 0;
	double holesMedianDistance = 2000; //distancia de los puntos del agujero a la media del plano de la superficie
	double holesMinThreshold = 1000;
	int	   holesHorizontalOpening = 100;
	int    holesVerticalOpening  = 100;
	int	   holesHorizontalClosing = 100;
	int    holesVerticalClosing  = 100;
	int	   holesCropSize = 100;


	    // Debug parameters
	    bool debug = false;
	    QString debug_filePath;

	};
	Params mParams;
	cv::Mat mHolesImg;

    public:
    DpiHoleDetectorV2(QString measurementName, const cv::Mat inImg)
	    : mMeasName(measurementName), mInImg(inImg)
	{

	}
        void detect();


	QString debugPath()                               { return mParams.debug_filePath; }
	void setDebugPath(QString path)                   { mParams.debug_filePath = path;}
	void enableDebug(bool enable = true)              { mParams.debug = enable; }
	void disableDebug(bool disable = true)            { mParams.debug = !disable; }

	int foundHoles() { return mHolesFound; }
	cv::Mat finalImg() { return mHolesImg; }
	bool loadFromXml(QString xmlPath);
};

#endif // DPIHOLEDETECTOR_H
