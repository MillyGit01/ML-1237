#include "Blobs.h"
#include <QList>
#include <03-DSIplusUtil/MathUtil.h>

std::vector<cv::Point> Blobs::empty_blob;

Blobs::Blobs(const cv::Mat& img_bin, int min_blob_size, int max_blob_size) : pending(img_bin.rows*img_bin.cols)
{
    img_bin.convertTo(blobs_img,CV_16UC1);

    blob_points.clear();

    ushort label_count = 2; // starts at 2 because 0,1 are used already
    std::vector<cv::Point> new_blob;

    for(int y=0; y < blobs_img.rows; y++)
    {
        for(int x=0; x < blobs_img.cols; x++)
        {
            if (blobs_img.at<ushort>(y,x) != 1)
                continue;
            blobs_img.at<ushort>(y,x)=label_count;

            FloodFill(&blobs_img,cv::Point(x,y),&new_blob);
            if (new_blob.size()<min_blob_size || new_blob.size()>max_blob_size)
            {
                for (int i=0;i<new_blob.size();i++)
                    blobs_img.at<ushort>(new_blob[i])=0;
            }
            else
            {
                blob_points.push_back(new_blob);
                label_count++;
            }

        }
    }

    return;
}

#define IMG_AT(ptr,cols,point) ptr[(point).y*(cols)+(point).x]


void Blobs::FloodFill(cv::Mat* img,cv::Point seed,std::vector<cv::Point>* points)
{
    ushort color=img->at<ushort>(seed);
    ushort* ptr=(ushort*) img->data;

    points->clear();
    if (! (seed.x>=0 && seed.x<img->cols && seed.y>=0 && seed.y<img->rows))
        return;

    //    points.reserve(img->rows*img->cols);
    //    pending.reserve(img->rows*img->cols);
    pending.Clear();
    pending.Append(seed);
    do
    {
        seed=pending.TakeFirst();
        points->push_back(seed);
        for (int i=-1;i<=1;i++)
            for (int j=-1;j<=1;j++)
            {
                if ((seed.x+i>=0 && seed.x+i<img->cols && seed.y+j>=0 && seed.y+j<img->rows))
                {
                    cv::Point test(seed.x+i,seed.y+j);
                    if (IMG_AT(ptr,img->cols,test)==1)
                    {
                        pending.Append(test);
                        IMG_AT(ptr,img->cols,test)=color;
                    }
                }
            }
    } while (! pending.IsEmpty());

}

cv::Mat Blobs::GetBlobImage(const std::vector<bool>& valid_blobs) const
{
    if (valid_blobs.size() != blob_points.size())
        return cv::Mat();
    cv::Mat blobs(blobs_img.size(),CV_16UC1,cv::Scalar(0));
    for (int i=0,blob_number=2;i<valid_blobs.size();i++)
    {
        if (valid_blobs[i])
        {
            for (int j=0;j<blob_points[i].size();j++)
            {
                blobs.at<ushort>(blob_points[i][j])=blob_number;
            }
            blob_number++;
        }
    }
    return blobs;
}

template <typename T> BlobStats Blobs::GetBlobStats(int i_blob,const cv::Mat& orig_image) const
{
    BlobStats stats;
    if (i_blob>=0 && i_blob<GetNBlobs())
    {
        const std::vector<cv::Point>& points=blob_points.at(i_blob);
        stats = GetBlobStatsFromPoints<T>(points, orig_image);
    }
    return stats;
}

template BlobStats Blobs::GetBlobStats<unsigned char>(int i_blob,const cv::Mat& orig_image) const;
template BlobStats Blobs::GetBlobStats<unsigned short>(int i_blob,const cv::Mat& orig_image) const;
template BlobStats Blobs::GetBlobStats<float>(int i_blob,const cv::Mat& orig_image) const;
template BlobStats Blobs::GetBlobStats<double>(int i_blob,const cv::Mat& orig_image) const;

template<typename T>
BlobStats Blobs::GetBlobStatsFromPoints(const std::vector<cv::Point> &i_blob_points, const cv::Mat &orig_image) const
{
    BlobStats stats;

    double sumX=0,sumY=0;
    int n=0;

    stats.maxv=0;
    stats.minv=std::numeric_limits<qreal>::max();
    stats.maxx=0;stats.minx=std::numeric_limits<qreal>::max();
    stats.maxy=0;stats.miny=std::numeric_limits<qreal>::max();
    stats.maxx_y=0;stats.minx_y=std::numeric_limits<qreal>::max();
    stats.maxy_x=0;stats.miny_x=std::numeric_limits<qreal>::max();

    for (int i_pt=0;i_pt<i_blob_points.size();i_pt++)
    {

        const cv::Point& pt=i_blob_points[i_pt];
        T value = orig_image.at<T> ( pt);
        sumX+=pt.x;
        sumY+=pt.y;
        n++;
        //		if (mxRangeUp != mxRangeDown)
        //		{
        //			if (pt.x> mxRangeUp || pt.x < mxRangeDown)
        //				continue;
        //		}
        //		if (myRangeUp != myRangeDown)
        //		{
        //			if (pt.y> myRangeUp || pt.y < myRangeDown)
        //				continue;
        //		}
        //		if (mzRangeUp != mzRangeDown)
        //		{
        //			if (value> mzRangeUp || value < mzRangeDown)
        //				continue;
        //		}

        if (mFilterPoints)
        {
            if(mValidCoords.at<uchar>(pt.y,pt.x)==0)
                continue;
        }
        if (value>stats.maxv)
        {
            stats.maxv=value;
            stats.maxvx=pt.x;
            stats.maxvy=pt.y;
        }
        if (value<stats.minv)
        {
            stats.minv=value;
            stats.minvx=pt.x;
            stats.minvy=pt.y;
        }
        if (pt.x<stats.minx)
        {
            stats.minx=pt.x;
            stats.minx_y=pt.y;
        }
        if (pt.y<stats.miny)
        {
            stats.miny=pt.y;
            stats.miny_x=pt.x;
        }
        if (pt.x>stats.maxx)
        {
            stats.maxx=pt.x;
            stats.maxx_y=pt.y;
        }
        if (pt.y>stats.maxy)
        {
            stats.maxy=pt.y;
            stats.maxy_x=pt.x;
        }
    }
    stats.cdm.setX(sumX/n);
    stats.cdm.setY(sumY/n);
    stats.area_pix=n;

    return stats;
}

template BlobStats Blobs::GetBlobStatsFromPoints<unsigned char>(const std::vector<cv::Point> &i_blob_points, const cv::Mat &orig_image) const;
template BlobStats Blobs::GetBlobStatsFromPoints<unsigned short>(const std::vector<cv::Point> &i_blob_points, const cv::Mat &orig_image) const;
template BlobStats Blobs::GetBlobStatsFromPoints<float>(const std::vector<cv::Point> &i_blob_points, const cv::Mat &orig_image) const;
template BlobStats Blobs::GetBlobStatsFromPoints<double>(const std::vector<cv::Point> &i_blob_points, const cv::Mat &orig_image) const;
