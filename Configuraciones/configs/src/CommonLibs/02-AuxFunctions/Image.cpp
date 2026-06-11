#include "Image.h"

#include "opencv2/core/core.hpp"
#include "opencv2/opencv.hpp"
#include <QSize>

Image::Image()
{
    cv_img=new cv::Mat();
}

Image::Image(const QSize& size)
{
    if (size.isValid())
        cv_img=new cv::Mat(size.height(),size.width(),CV_MAKETYPE(CV_64FC1,1));
    else
        cv_img=new cv::Mat();
}

Image::Image(const Image &copy) : cv_img(new cv::Mat(*copy.cv_img)),time(copy.time),additional_info(copy.additional_info)
{

}

Image& Image::operator =(const Image& copy)
{
    *cv_img=*copy.cv_img;
    time=copy.time;
    additional_info=copy.additional_info;
    return *this;
}

Image::~Image()
{
    delete cv_img;
}

qreal* Image::GetPtr()
{
    if (cv_img->empty())
        return NULL;
    if (cv_img->depth()!=sizeof(qreal))
        return NULL;
    return (qreal*) cv_img->data;
}

const qreal* Image::GetPtr() const
{
    if (cv_img->empty())
        return NULL;
    if (cv_img->depth()!=sizeof(qreal))
        return NULL;
    return (const qreal*) cv_img->data;
}

QSize Image::GetSize() const
{
    if (cv_img->empty())
        return QSize();
    return QSize(cv_img->size().width,cv_img->size().height);
}

int Image::GetBytesPerPixel() const
{
    if (cv_img->empty())
        return 0;
    return cv_img->elemSize();
}

bool Image::IsEmpty() const
{
    return cv_img->empty();
}

bool Image::SetImage(qreal* ptr,int width,int height)
{
    *cv_img=cv::Mat(height,width,CV_MAKETYPE(CV_16U,1));
    memcpy(cv_img->ptr(),ptr,width*height*sizeof(unsigned short));
    return (!cv_img->empty());
}

bool Image::Save(const char* filename) const
{
    bool ok=imwrite(filename,*cv_img);
    return ok;
}

QImage Image::ToQImageARGB32(qreal limit1,qreal limit2) const
{
    TODO ARREGLAR ESTO
//    const qreal* ptSrc=GetPtr();
//    if (ptSrc==NULL)
//        return QImage();
//    QImage result(GetSize(),QImage::Format_ARGB32);
//    uchar* ptDst=result.bits();
//    int i_pix,n_pix;
//    for (i_pix=0,n_pix=GetSize().width()*GetSize().height();i_pix<n_pix;i_pix++,ptSrc++,ptDst+=4)
//    {
//        if (*ptSrc==transparentColor)
//            ptDst[0]=ptDst[1]=ptDst[2]=ptDst[3]=0;
//        else
//        {
//            ptDst[0]=ptDst[1]=ptDst[2]=(uchar) (*ptSrc >> 4);
//            ptDst[3]=255;
//        }
//    }

//    return result;
}

qreal Image::InterpolatedValue(qreal col,qreal row) const
// From https://en.wikipedia.org/wiki/Bilinear_interpolation
{
    qreal x,y,f00=0,f01=0,f10=0,f11=0;
    int i_col=(int) floor(col),i_row=(int) floor(row);
    x=col-i_col;
    y=row-i_row;
    if (i_col>=0 && i_col<CvImg().cols && i_row>=0 && i_row<CvImg().rows)
        f00=CvImg().at<qreal>(i_row,i_col);
    if (i_col+1>=0 && i_col+1<CvImg().cols && i_row>=0 && i_row<CvImg().rows)
        f10=CvImg().at<qreal>(i_row,i_col+1);
    if (i_col>=0 && i_col<CvImg().cols && i_row+1>=0 && i_row+1<CvImg().rows)
        f01=CvImg().at<qreal>(i_row+1,i_col);
    if (i_col+1>=0 && i_col+1<CvImg().cols && i_row+1>=0 && i_row+1<CvImg().rows)
        f11=CvImg().at<qreal>(i_row+1,i_col+1);

    return f00*(1-x)*(1-y)+f10*x*(1-y)+f01*(1-x)*y+f11*x*y;
}

qreal Image::InterpolatedValue(const cv::Mat& real_img,qreal col,qreal row)
{
    qreal x,y,f00=0,f01=0,f10=0,f11=0;
    int i_col=(int) floor(col),i_row=(int) floor(row);
    x=col-i_col;
    y=row-i_row;
    if (i_col>=0 && i_col<real_img.cols && i_row>=0 && i_row<real_img.rows)
        f00=real_img.at<float>(i_row,i_col);
    if (i_col+1>=0 && i_col+1<real_img.cols && i_row>=0 && i_row<real_img.rows)
        f10=real_img.at<float>(i_row,i_col+1);
    if (i_col>=0 && i_col<real_img.cols && i_row+1>=0 && i_row+1<real_img.rows)
        f01=real_img.at<float>(i_row+1,i_col);
    if (i_col+1>=0 && i_col+1<real_img.cols && i_row+1>=0 && i_row+1<real_img.rows)
        f11=real_img.at<float>(i_row+1,i_col+1);

    return f00*(1-x)*(1-y)+f10*x*(1-y)+f01*(1-x)*y+f11*x*y;
}

QString Image::OpenCVImageType() const
{
    return OpenCVImageType(*cv_img);
}

QString Image::OpenCVImageType(const cv::Mat& m)
{
    QString r;

    uchar depth = m.type() & CV_MAT_DEPTH_MASK;
    uchar chans = 1 + (m.type() >> CV_CN_SHIFT);

    switch ( depth ) {
    case CV_8U:  r = "8U"; break;
    case CV_8S:  r = "8S"; break;
    case CV_16U: r = "16U"; break;
    case CV_16S: r = "16S"; break;
    case CV_32S: r = "32S"; break;
    case CV_32F: r = "32F"; break;
    case CV_64F: r = "64F"; break;
    default:     r = "User"; break;
    }

    r += "C";
    r += (chans+'0');

    return r;
}
