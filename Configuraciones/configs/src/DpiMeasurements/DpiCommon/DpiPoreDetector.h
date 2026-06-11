#ifndef DPISEARCHPORES_H
#define DPISEARCHPORES_H

#include <opencv2/opencv.hpp>
#include "DpiPore.h"
#include "DpiNebula.h"

class DpiPoreDetector : public QObject
{
		Q_OBJECT
	public:
		struct Params
		{
			double  detectionLimit_mm = 0.07;
			bool	invertedDepth = false;
			double  depth_ratio = 1;
			double  diameter_ratio = 1;
			double  depth_offset = 0;
			double  diameter_offset = 0;
			double nebulaPoresDistance = 35;
			bool mCalculateNebula = false;

			// Hampel parameters
			int	 filter_hampelWindow = 150;
			int	 filter_hampelSigma = 3;
			int	 filter_closingRatio = 5;
			double	filter_crop_size = 0;
			int	doubleHampel = 0;

			// Detection parameters
			DpiPore::Criterion poreCriterion;
			double filter_min_width = 0.1;
			double filter_min_height = 0.1;
			int	 detection_minBlobSize = 5;
			int	 detection_maxBlobSize = 40000;
			int	 detection_planeRegionPixelOffset = 5;
			QString detection_planeAlgorithm = "DirectSVD";
			int	 detection_planeIterations = 3;
			double  detection_planeDistanceTimes = 2;
		qreal maxInertia =10;
			//find blobs parameters
			qreal xmin=0;
			qreal xmax=0;
			qreal zmin=0;
			qreal zmax=0;
			qreal ymin=0;
			qreal ymax=0;

			// Debug parameters
			bool debug = false;
			QString debug_filePath;
	};

	public:
		QString mName;

	private:
		const cv::Mat mHorizontalCoord;
		const cv::Mat mVerticalCoord;
		const cv::Mat mDepthCoord;
		const cv::Mat mSensorCoord;

		cv::Mat mFilteredData;
		cv::Mat mValidCoords;
		cv::Rect mROI;
		cv::Mat mMask;
		Params mParams;

		QList<DpiPore> mGreenPores;
		QList<DpiPore> mRedDefects;
		QList<DpiPore> mOrangeDefects;
		QList<DpiPore> mNebulaCandidates;
		QList<DpiPore> mLimitControlDefects;
		QList<DpiNebula> mNebulaPores;


	public:
		DpiPoreDetector(QString name, const cv::Mat hcoord, const cv::Mat vcoord, const cv::Mat dcoord, const cv::Mat scoord);
		bool loadFromXml(QString xmlPath);
		void setParams(Params params)					 { mParams = params; }
		void detect(bool filter = true);

		QString debugPath()							   { return mParams.debug_filePath; }
		void setDebugPath(QString path)				   { mParams.debug_filePath = path;}
        void enableDebug(bool enable = true)			  { mParams.debug = enable; }
		void disableDebug(bool disable = true)			{ mParams.debug = !disable; }

		const QList<DpiPore>& getDefects()				{ return mRedDefects; }
		QStringList getRedResults();
		QStringList getOrangeResults();
		QStringList getNebulaResults();
		void setFilteredData(cv::Mat m)	 { mFilteredData = m; }
		void setMask(cv::Mat mask) { mMask = mask; }

	private:
		void filterDataExec(bool skip = false);
		void searchNebulaExec();
		void searchPoresExec();
	   qreal calculatePoreDepthPlane(DpiPore &pore);

};

#endif // DPISEARCHPORES_H
