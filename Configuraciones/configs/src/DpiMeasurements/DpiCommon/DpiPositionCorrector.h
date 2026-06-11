#ifndef DPIPOSITIONCORRECTOR_H
#define DPIPOSITIONCORRECTOR_H
#include <QObject>
#include <QVector3D>
#include <opencv2/opencv.hpp>

class DpiPositionCorrector : public QObject
{
		Q_OBJECT

		QString mMeasurementName;
		const cv::Mat mImg;
		struct Params
		{
			double zAnchor = 32;
			QVector3D normalAnchor = QVector3D(0,0,1);
			double minRadius = 140;
			double maxRadius = 150;
			double minZ = 0;
			double maxZ = 0;
			double offsetToFix = 0.15;

			int		detection_planeRegionPixelOffset = 5;
			QString detection_planeAlgorithm = "DirectSVD";
			int		detection_planeIterations = 3;
			double  detection_planeDistanceTimes = 2;

			// Debug parameters
			bool debug = false;
			QString debug_filePath;
			bool depthDebug = true;
		};
		Params mParams;
		qreal mZcorrection = 0;
		QVector3D mNormalcorrection;
		bool fCalculated = false;

	public:
		explicit DpiPositionCorrector(QString name, const cv::Mat img)
			: mMeasurementName(name), mImg(img)		{ }
		bool loadParamsFromXml(QString xmlPath);
		bool loadFromMeasurementOptions(QMap<QString,QString> options);
		bool calculateCorrection();
		bool fixData(const cv::Mat indata, cv::Mat &outData);
		void setParams(Params params)						{ mParams = params; }
		bool isCalculated() const							{ return fCalculated; }
		QString debugPath()									{ return mParams.debug_filePath; }
		void setDebugPath(QString path)						{ mParams.debug_filePath = path;}
		void enableDebug(bool enable = true)				{ mParams.debug = enable; }
		void disableDebug(bool disable = true)				{ mParams.debug = !disable; }

};

#endif // DPIPOSITIONCORRECTOR_H
