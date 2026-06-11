#ifndef BLOBS_H
#define BLOBS_H

#include <opencv2/opencv.hpp>

#include <QVector>
#include <QPointF>

class MyList
{
private:
    QVector<cv::Point> list;
    cv::Point* front,*back;
    cv::Point* i_First,*i_Last;
public:
    MyList(int max_size) : list(max_size)
    {
        front=&list.front();
        back=&list.back();
        Clear();
    }
    inline void Clear()
    {
        i_First=i_Last= &list.front();
    }

    inline cv::Point& TakeFirst()
    {
        if (i_First<i_Last && i_First<back)
        {
            i_First++;
            return *(i_First-1);
        }
        else
            return *i_First;
    }
    inline void Append(const cv::Point& new_value)
    {
        if (i_Last<back-1)
        {
            i_Last++;
            *(i_Last-1)=new_value;
        }
    }
    inline bool IsEmpty()
    {
        return i_First==i_Last;
    }
};

class BlobStats
{
public:
    QPointF cdm;
    qreal area_pix;
    qreal minv,maxv;
    qreal minx,maxx;
    qreal miny,maxy;
    qreal minx_y,maxx_y;
    qreal miny_x,maxy_x;

    int maxvx;
    int maxvy;
    int minvx;
    int minvy;
    int id;
    BlobStats()
    {
        cdm=QPointF(-1,-1);
        area_pix=-1;
        minv=maxv=-1;
        minx=maxx=-1;
        miny=maxy=-1;

    }
};

class Blobs
{
private:
    static std::vector<cv::Point> empty_blob;
    std::vector<std::vector<cv::Point> > blob_points;
    cv::Mat blobs_img;
    MyList pending;
	qreal mxRangeUp=0;
	qreal mxRangeDown = 0;
	qreal myRangeUp=0;
	qreal myRangeDown = 0;
	qreal mzRangeUp=0;
	qreal mzRangeDown = 0;
	cv::Mat mValidCoords;
	bool mFilterPoints = false;
    void FloodFill(cv::Mat* img,cv::Point seed,std::vector<cv::Point>* result);

public:
    Blobs(const cv::Mat& img_bin, int min_blob_size, int max_blob_size);
	void setRange(qreal rangexUp, qreal rangexDown,qreal rangeyUp, qreal rangeyDown,qreal rangezUp, qreal rangezDown){mxRangeUp = rangexUp; mxRangeDown = rangexDown;  myRangeUp = rangeyUp; myRangeDown = rangeyDown;  mzRangeUp = rangezUp; mzRangeDown = rangezDown;}
	void setValidCoords(const cv::Mat& validCoords){mValidCoords = validCoords.clone();}
	void setFilterValidPoints(bool filter){mFilterPoints = filter;}
	const cv::Mat& GetBlobImage() const { return blobs_img; }
    cv::Mat GetBlobImage(const std::vector<bool>& valid_blobs) const;
    int GetNBlobs() const { return blob_points.size(); }
    std::vector<int> GetBlobSizes() const
    {
        std::vector<int> count(blob_points.size());
        for (int i=0;i<blob_points.size();i++)
            count[i]=blob_points[i].size();
        return count;
    }
    std::vector<ushort> GetBlobValue() const
    {
        std::vector<ushort> value(blob_points.size());
        for (int i=0;i<blob_points.size();i++)
            value[i]=blobs_img.at<ushort>(blob_points[i][0]);
        return value;
    }
    const std::vector<cv::Point>& GetBlobPoints(int i_blob) const
    {
        if (i_blob>=0 && i_blob<GetNBlobs())
            return blob_points.at(i_blob);
        return empty_blob;
    }

    template <typename T> BlobStats GetBlobStats(int i_blob,const cv::Mat& orig_image) const;
    template <typename T> BlobStats GetBlobStatsFromPoints(const std::vector<cv::Point>& blob_points,const cv::Mat& orig_image) const;
};

#endif // BLOBS_H
