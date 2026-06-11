#ifndef DPISLOTSDETECTOR_H
#define DPISLOTSDETECTOR_H
#include <QObject>
#include <opencv2/opencv.hpp>
#include "Blobs.h"

class DpiSlotsDetector : public QObject
{
		Q_OBJECT

		struct Imgs
		{
			cv::Mat beginImg;
			cv::Mat gaussianImg;
			cv::Mat thresholdImg;
			cv::Mat cannyImg;
			cv::Mat closingImg;
			cv::Mat finalFilteredImg;
			cv::Mat debugImg;
			QString beginImgPath;
			QString gaussianImgPath;
			QString thresholdImgPath;
			QString cannyImgPath;
			QString closingImgPath;
			QString finalFilteredImgPath;
			QString debugImgPath;
		};

		struct Params
		{
			double minRadius = 140;
			double maxRadius = 150;
			double minZ = 0;
			double maxZ = 1000;
			double radiusThreshold = 0.5;

			int   doThresholing = 1;
			int miniSlot = 0;
			int threshold = 190;
			int maxThresholdValue = 50;
			int minCannyThreshold = 50;
			int maxCannyThreshold = 450;
			int gaussianKernel = 15;
			double gaussianSigmaX = 15;
			double gaussianSigmaY = 1;
			int closingKernel = 15;
			int closingIterations = 1;
			double houghLinesRho = 1;
			double houghLinesTheta = 0.04;
			double houghLinesThreshold = 10;
			double houghLinesMinLine= 5;
			double houghLinesMaxGap = 20;
			int finishHoriDilate = 3;


			double mRminCorner = 146.5;
			double mRmaxCorner = 149;
			double mZmaxCorner = 37;
			double mZminCorner = 33;
			double mGradMinValue = 10;
			double mGradMaxValue = 80;


			int middlePosition = 245;
			int windowSeparation = 112;
			int windowSize = 25;
			int minBlobSize = 100;
			int minSlotSize = 150;
			int overlap = 500;

			int candidatesMaxGap = 150;
			int maxLinesDesviation = 50;

			int slotVerticalOffset = 10;
			int slotHorizontalOffset = 10;

			int minNumSlots = 0;
			int maxNumSlots = 10;


			// Debug parameters
			bool debug = false;
			QString debug_filePath;
			bool depthDebug = true;
			bool second_search = false;
		};
		Params mParams;
		Imgs mImgs;
		QString mMeasurementName;
		const cv::Mat mData;
		bool ftestMode = false;
		//infomative variables
		bool mNumSlotsCorrect;


	public:
		DpiSlotsDetector(QString measurementName, cv::Mat img);
		bool loadParamsFromXml(QString xmlPath);
		static Params LoadParamsFromXml(QString xmlPath, bool *ok = nullptr);
		QList<cv::Rect> detect();
		QList<cv::Rect> detect(bool &ok);
		void setParams(Params params)				{ mParams = params; }
		QString debugPath()							{ return mParams.debug_filePath; }
		void setDebugPath(QString path)				{ mParams.debug_filePath = path;}
		void enableDebug(bool enable = true)		{ mParams.debug = enable; }
		void disableDebug(bool disable = true)		{ mParams.debug = !disable; }
		Imgs getDebugImgs() const					{ return mImgs; }
		bool numSlotsIsCorrect	()							{return mNumSlotsCorrect;}
		void setFilteredImg(cv::Mat img)			{ mImgs.finalFilteredImg = img; ftestMode = true; }
		QString generateXml(QString measurement, QString type);
		QString generateXml(QString measurement, QString type, int zone_id);

	private:
		bool filterImg(QPoint* cropPoint = nullptr);
		bool filterImgMicroSlot(QPoint* cropPointOut = nullptr);
		QList<BlobStats> sortBlobs(QList<BlobStats> in);
		QList<cv::Rect> joinBlobs(QList<BlobStats> in, int maxGap);
		QList<cv::Rect> pairWindows(QList<cv::Rect> alist, QList<cv::Rect> blist, int maxGap, int minBlobSize, int minSlotSize);
		QList<cv::Rect> expandRects(QList<cv::Rect> inslots, int width2expand, int height2expand, int maxImgWidth, int maxImgHeight);
		QList<cv::Rect> selectRects(QList<cv::Rect> inslots);


		friend class DpiSlotsDetectorUI;
};

#endif // DPISLOTSDETECTOR_H
