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
        cv_img=new cv::Mat(size.height(),size.width(),CV_MAKETYPE(CV_16U,1));
    else
        cv_img=new cv::Mat();
}

Image::Image(const Image &copy) : cv_img(new cv::Mat(*copy.cv_img)),time(copy.time),additional_info(copy.additional_info)
{

}

Image& Image::operator =(const Image& copy)
{
    *cv_img=copy.cv_img->clone();
    time=copy.time;
    additional_info=copy.additional_info;
    return *this;
}

Image::~Image()
{
    delete cv_img;
}

unsigned short* Image::GetPtr()
{
    if (cv_img->empty())
        return NULL;
    if (cv_img->depth()!=2)
        return NULL;
    return (unsigned short*) cv_img->data;
}

const unsigned short* Image::GetPtr() const
{
    if (cv_img->empty())
        return NULL;
    if (cv_img->depth()!=2)
        return NULL;
    return (unsigned short*) cv_img->data;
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

bool Image::IsColor() const
{
    return cv_img->channels()==3;
}

bool Image::SetImage(const unsigned short* ptr,int width,int height,bool do_deep_copy)
{
    if(width<=0 || height<=0)
        return false;
    if (ptr==NULL)
    {
        *cv_img=cv::Mat(height,width,CV_MAKETYPE(CV_16U,1),cv::Scalar(0));
    }
    else
    {
        if (do_deep_copy)
        {
            *cv_img=cv::Mat(height,width,CV_MAKETYPE(CV_16U,1));
            memmove(cv_img->ptr(),ptr,width*height*sizeof(unsigned short));
        }
        else
            *cv_img=cv::Mat(height,width,CV_MAKETYPE(CV_16U,1),(void*) ptr);

    }

    return (!cv_img->empty());
}

bool Image::SetImage(const unsigned char* ptr,int width,int height)
{
    if(ptr == NULL)
        return false;
    *cv_img=cv::Mat(height,width,CV_MAKETYPE(CV_16U,1));
    unsigned short *tmp = (unsigned short*)cv_img->ptr();
    memset(tmp, 0, width*height*sizeof(unsigned char));
    for(int k = 0; k < width*height; k++, tmp++, ptr++)
        *tmp = *ptr * 16;
    return (!cv_img->empty());
}

bool Image::SetRGB(const unsigned short* ptr,int width,int height)
{
    if(ptr == NULL)
        return false;
    cv::cvtColor(cv::Mat(height,width,CV_16UC3,(void*) ptr),*cv_img, cv::COLOR_RGB2BGR);
    return (!cv_img->empty());
}

bool Image::SetBGR(const unsigned short* ptr,int width,int height)
{
    if(ptr == NULL)
        return false;
    *cv_img=cv::Mat(height,width,CV_MAKETYPE(CV_16U,3));
    memcpy(cv_img->ptr(),ptr,width*height*3*sizeof(unsigned short));
   return (!cv_img->empty());
}


bool Image::Save(const char* filename, bool to8bits, int quality) const
{
    if(to8bits)
    {
        QImage img = this->ToQImageARGB32(-1, true, true);
        return img.save(filename, 0, quality);
    }
    else
        return cv::imwrite(filename,*cv_img);
}

QImage Image::ToQImageARGB32(int transparentColor, bool from16to8, bool maximizeDynamicRange,int* maxValue) const
{
    (void)transparentColor;
    QImage result(GetSize(),QImage::Format_ARGB32);
    if (IsColor())
    {
        int max = 0;
        int i_pix,n_pix;
        const ushort* ptSrc=GetPtr();
        if (ptSrc==NULL)
            return QImage();
        uchar* ptDst=result.bits();
        for (i_pix=0,n_pix=GetSize().width()*GetSize().height();i_pix<n_pix;i_pix++,ptSrc+=3,ptDst+=4)
        {
            ptDst[0]=ptSrc[0]>>8;
            ptDst[1]=ptSrc[1]>>8;
            ptDst[2]=ptSrc[2]>>8;
            ptDst[3]=255;
        }
    }
    else
    {
        if(from16to8)
        {
            int max = 0;
            int i_pix,n_pix;
            const ushort* ptSrc=GetPtr();
            if (ptSrc==NULL)
                return QImage();
            if(maximizeDynamicRange)
            {
                for (i_pix=0,n_pix=GetSize().width()*GetSize().height();i_pix<n_pix;i_pix++,ptSrc++)
                {
                    if(*ptSrc > max) max = *ptSrc;
                }
            }
            else
                max = (1<<16)-1;    // 4095

            if (maxValue!=NULL)
                *maxValue=max;
            uchar* ptDst=result.bits();
            ptSrc=GetPtr();
            float multiplicador = 255.0f/max;
            for (i_pix=0,n_pix=GetSize().width()*GetSize().height();i_pix<n_pix;i_pix++,ptSrc++,ptDst+=4)
            {
    /*            if (*ptSrc==transparentColor)
                    ptDst[0]=ptDst[1]=ptDst[2]=ptDst[3]=0;
                else*/
                {
                    ptDst[0]=ptDst[1]=ptDst[2]=(uchar) (*ptSrc * multiplicador);//(*ptSrc >> 8);
                    ptDst[3]=255;
                }
            }
        }else
        {
            const uchar* ptSrc=(const uchar*)GetPtr();
            if (ptSrc==NULL)
                return QImage();
            uchar* ptDst=result.bits();
            int i_pix,n_pix;
            for (i_pix=0,n_pix=GetSize().width()*GetSize().height();i_pix<n_pix;i_pix++,ptSrc++,ptDst+=4)
            {
    /*            if (*ptSrc==transparentColor)
                    ptDst[0]=ptDst[1]=ptDst[2]=ptDst[3]=0;
                else*/
                {
                    ptDst[0]=ptDst[1]=ptDst[2]=*ptSrc;//(*ptSrc >> 8);
                    ptDst[3]=255;
                }
            }
        }
    }
    return result;
}

qreal Image::InterpolatedValue(qreal col,qreal row) const
// From https://en.wikipedia.org/wiki/Bilinear_interpolation
{
    qreal x,y,f00=0,f01=0,f10=0,f11=0;
    int i_col=(int) floor(col),i_row=(int) floor(row);
    x=col-i_col;
    y=row-i_row;
    if (i_col>=0 && i_col<CvImg().cols && i_row>=0 && i_row<CvImg().rows)
        f00=CvImg().at<unsigned short>(i_row,i_col);
    if (i_col+1>=0 && i_col+1<CvImg().cols && i_row>=0 && i_row<CvImg().rows)
        f10=CvImg().at<unsigned short>(i_row,i_col+1);
    if (i_col>=0 && i_col<CvImg().cols && i_row+1>=0 && i_row+1<CvImg().rows)
        f01=CvImg().at<unsigned short>(i_row+1,i_col);
    if (i_col+1>=0 && i_col+1<CvImg().cols && i_row+1>=0 && i_row+1<CvImg().rows)
        f11=CvImg().at<unsigned short>(i_row+1,i_col+1);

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
        default: r = "User"; break;
    }

    r += "C";
    r += (chans+'0');

    return r;
}

void Image::OverlayRectangle(QRect rect, int color)
{
    if(this->IsEmpty())
        return;
    cv::Point point1, point2;
    point1.x = rect.topLeft().x();
    point1.y = rect.topLeft().y();
    point2.x = rect.bottomRight().x();
    point2.y = rect.bottomRight().y();
    cv::rectangle(*cv_img, point1, point2, color,3, 4);  //Pintamos en amarillo.
}

void Image::OverlayCircle(QPoint center, double radio, int color)
{
    if(this->IsEmpty())
        return;
    cv::Point centro(center.x(), center.y());
    cv::circle(*cv_img, centro, radio, color, 3, 4);
}
