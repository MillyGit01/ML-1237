#ifndef DPIPORE_H
#define DPIPORE_H

#include <opencv2/opencv.hpp>
#include <QObject>
#include <QPointF>

class DpiPore
{
    public:

        struct Criterion
        {
            double maxDiameter;
            double maxDepth;
            double nebulaThreshold;
            double orangeThreshold;
            double redThreshold;
        };

        enum Clasification
        {
            GREEN,
            NEBULA = 0x01,
            ORANGE = 0x02,
            RED = 0x04
        };

    private:
        int mId = 0;
        cv::Rect mBlobRect;
        cv::Rect mPlaneRect;
        std::vector<cv::Point> mBlobPoints;
        int mBlobPointsCount;
		int mNOrangePoints=0;
		QPointF mCoG;

        Criterion mCriterion;
        Clasification mDiameterClasification = RED;
        double mDiameter = 0.0;
        double mDepth = 0.0;
        double mDiameterOffset = 0.0;
        double mDepthOffset = 0.0;
        Clasification mDepthClasification = RED;

    public:
        DpiPore() { }
        DpiPore(int id, Criterion criterion) :  mId(id), mCriterion(criterion){ }
        ~DpiPore() { }
		std::vector<cv::Point> getBlobPoints()				{	return mBlobPoints;	  }
        void setBlobRect(cv::Rect blobCrop)                 {   mBlobRect = blobCrop; }
        void setPlaneRect(cv::Rect planeCrop)               {   mPlaneRect = planeCrop; }
        void setBlobPoints(std::vector<cv::Point> points)   {   mBlobPoints = points; mBlobPointsCount = mBlobPoints.size(); }
        void setDiameter(double diameter)                   {   mDiameter = diameter;  clasificateDiameter();  }
        void setDepth(double depth)                         {   mDepth = depth;  clasificateDepth();  }
        void setDiameterOffset(double diameter)             {   mDiameterOffset = diameter;  }
        void setDepthOffset(double depth)                   {   mDepthOffset = depth;   }
		void setNumOrangePoints(int nOrangePoints)			{	mNOrangePoints = nOrangePoints; }
		void setCenterOfGravity(QPointF point)				{	mCoG = point;	}

		QPointF getCenterOfGravity()						{	return  mCoG;	}

        int id()                                            {   return mId;}
        double diameter()                                   {   return mDiameter;   }
        double depth()                                      {   return mDepth;  }
		int	   nOrangePoints()								{	return mNOrangePoints;}
        int blobPointsCount()                               {   return mBlobPointsCount;    }
        const std::vector<cv::Point>& blobPoints()          {   return mBlobPoints; }
        Clasification diameterClasification()               {   return mDiameterClasification;  }
        Clasification depthClasification()                  {   return mDepthClasification;     }
        Clasification poreClasification();
        cv::Rect blobRect()                                 { return mBlobRect; }
        cv::Rect planeRect()                                { return mPlaneRect; }
        void drawInImg(cv::Mat img);

		QString generateXml(QString measurement);
		QString generateXml(QString measurement,QString type);

private:
        void clasificateDiameter();
        void clasificateDepth();
};

#endif // DPIPORE_H
