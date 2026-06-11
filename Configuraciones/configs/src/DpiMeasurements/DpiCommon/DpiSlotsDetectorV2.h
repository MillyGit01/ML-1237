#ifndef DPISLOTSDETECTORV2_H
#define DPISLOTSDETECTORV2_H
#include <QObject>
#include <opencv2/opencv.hpp>
#include "Blobs.h"

class DpiSlotsDetectorV2 : public QObject
{
		Q_OBJECT

		struct Imgs
		{
			cv::Mat beginImg;
			cv::Mat gaussianImg;
			cv::Mat thresholdImg;
			cv::Mat cannyImg;
			cv::Mat closingImg;
			cv::Mat cleanedImg;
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
			int   doThresholing = 1;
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

            double mRmaxCorner = 147;//149;//147;
            double mRminCorner = 144;//146.5;//144;
            double mZmaxCorner = 44.5;//38;//44.5;
            double mZminCorner = 40.5;//33;//42.5;
            double mGradMaxValue = 18;
            double mGradMinValue = 8;
            double slotDiffMaxLimit = 10;
            double slotDiffMinLimit = 1;
            double mMedianLimit = 25;

			int middlePosition = 245;
			int windowSeparation = 112;
			int windowSize = 25;
			int minBlobSize = 100;
			int minSlotSize = 150;
			int overlap = 500;

			int candidatesMaxGap = 150;
			int maxLinesDesviation = 50;

			int slotVerticalOffset = 90;
			int slotHorizontalOffset = 10;
			int	diffPixelOffset = -40;
			int diffPixelOffset2 = 30;
			int maxPixelDistance = 30;
		int slotClearance = 100;
		int slotTolerance = 80;
			double zMinSlot =  32;
			double zMaxSlot = 36.5;
			bool cropSlot = false;
			int SlotMinWidth = 30;
		int slotChannel = 0;

			// Debug parameters
			bool debug = false;
			QString debug_filePath;
			bool depthDebug = true;
		};
		Params mParams;
		Imgs mImgs;
		QString mMeasurementName;
		const cv::Mat mData;
		bool ftestMode = false;

	public:
		DpiSlotsDetectorV2(QString measurementName, cv::Mat img);
		bool loadParamsFromXml(QString xmlPath);
		static Params LoadParamsFromXml(QString xmlPath, bool *ok = nullptr);
		QList<cv::Rect> detect();
		bool candidatesSelection(cv::Mat channel0, QVector<int> contour, QList<cv::Rect> &foundSlots, int verticalOffset, int pixelOffset);
		void setParams(Params params)				{ mParams = params; }
		QString debugPath()							{ return mParams.debug_filePath; }
		void setDebugPath(QString path)				{ mParams.debug_filePath = path;}
		void enableDebug(bool enable = true)		{ mParams.debug = enable; }
		void disableDebug(bool disable = true)		{ mParams.debug = !disable; }
		QList<cv::Rect> cropSlot(QList<cv::Rect> foundSlots);
		friend class DpiSlotsDetectorUI;
};

#endif // DPISLOTSDETECTORV2_H
 
