#include "CvImgToQImageARGB32.h"
#include <QVector>
#include <QPainter>
#include "niceticks.h"

#define CLAMP(x,min,max) (((x)<(min)) ? (min) : (((x)>(max)) ? (max) : (x)))

QVector<uchar> CvImgToQImageARGB32::colormapJet=QVector<uchar>();
double CvImgToQImageARGB32::min_img=0,CvImgToQImageARGB32::max_img=0,CvImgToQImageARGB32::scale=1;


CvImgToQImageARGB32::CvImgToQImageARGB32()
{
}

QImage CvImgToQImageARGB32::Convert(const cv::Mat &from, bool auto_scale, double min_val, double max_val, bool gray_level, double value_transparent)
{
    if (from.cols<=0 || from.rows<=0)
    {
        min_img=max_img=-1;
        return QImage();
    }
    QImage img(from.cols,from.rows,QImage::Format_ARGB32);
    uchar* ptImg=img.bits();
    double value;
    if (auto_scale)
        cv::minMaxIdx(from,&min_img,&max_img);
    else
    {
        min_img=min_val;
        max_img=max_val;
    }

    if (! gray_level)
        CreateColormapJet();

    scale=(gray_level ? 255.0 : 1.0)/(max_img-min_img);
    switch (from.type())
    {
    case CV_64FC1:
        {
            const double* ptIn=(const double*) from.data;
            for (int i=0;i<img.width()*img.height();i++,ptIn++,ptImg+=4)
            {
                value=(*ptIn-min_img)*scale;
                if (gray_level)
                {
                    value=CLAMP(value,0,255);
                    ptImg[0]=ptImg[1]=ptImg[2]=value;
                    ptImg[3]=255;
                }
                else
                {
                    int index=(int) CLAMP(value*65535,0,65535);
                    ptImg[0]=colormapJet[index*4];
                    ptImg[1]=colormapJet[index*4+1];
                    ptImg[2]=colormapJet[index*4+2];
                    ptImg[3]=255;
                }
                ptImg[3] = (*ptIn==value_transparent) ? 0 : 255;
            }
        }
        break;
    case CV_32FC1:
        {
            const float* ptIn=(const float*) from.data;
            for (int i=0;i<img.width()*img.height();i++,ptIn++,ptImg+=4)
            {
                value=(*ptIn-min_img)*scale;
                if (gray_level)
                {
                    value=CLAMP(value,0,255);
                    ptImg[0]=ptImg[1]=ptImg[2]=value;
                    ptImg[3]=255;
                }
                else
                {
                    int index=(int) CLAMP(value*65535,0,65535);
                    ptImg[0]=colormapJet[index*4];
                    ptImg[1]=colormapJet[index*4+1];
                    ptImg[2]=colormapJet[index*4+2];
                    ptImg[3]=255;
                }
                ptImg[3] = (*ptIn==value_transparent) ? 0 : 255;
            }
        }
        break;
    case CV_16UC1:
        {
        const ushort* ptIn=(const ushort*) from.data;
        for (int i=0;i<img.width()*img.height();i++,ptIn++,ptImg+=4)
        {
            value=(*ptIn-min_img)*scale;
            if (gray_level)
            {
                value=CLAMP(value,0,255);
                ptImg[0]=ptImg[1]=ptImg[2]=value;
                ptImg[3]=255;
            }
            else
            {
                int index=(int) CLAMP(value*65535,0,65535);
                ptImg[0]=colormapJet[index*4];
                ptImg[1]=colormapJet[index*4+1];
                ptImg[2]=colormapJet[index*4+2];
                ptImg[3]=255;
            }
            ptImg[3] = (*ptIn==value_transparent) ? 0 : 255;
        }
        }
        break;
    case CV_8UC1:
        {
        const uchar* ptIn=(const uchar*) from.data;
        for (int i=0;i<img.width()*img.height();i++,ptIn++,ptImg+=4)
        {
            value=(*ptIn-min_img)*scale;
            if (gray_level)
            {
                value=CLAMP(value,0,255);
                ptImg[0]=ptImg[1]=ptImg[2]=value;
                ptImg[3]=255;
            }
            else
            {

            }
            ptImg[3] = (*ptIn==value_transparent) ? 0 : 255;
        }
        }
        break;
    }
	return img;
}

QImage CvImgToQImageARGB32::Convert(const cv::Mat& from, cv::Mat alphadata_mask, bool auto_scale, double min_val, double max_val, bool gray_level)
{
	if (from.cols<=0 || from.rows<=0)
	{
		min_img=max_img=-1;
		return QImage();
	}
	QImage img(from.cols,from.rows,QImage::Format_ARGB32);
	uchar* ptImg=img.bits();
	double value;
	if (auto_scale)
		cv::minMaxIdx(from,&min_img,&max_img);
	else
	{
		min_img=min_val;
		max_img=max_val;
	}

	if (! gray_level)
		CreateColormapJet();

	scale=(gray_level ? 255.0 : 1.0)/(max_img-min_img);
	switch (from.type())
	{
	case CV_64FC1:
		{
			const double* ptIn=(const double*) from.data;
			for (int i=0;i<img.width()*img.height();i++,ptIn++,ptImg+=4)
			{
				value=(*ptIn-min_img)*scale;
				if (gray_level)
				{
					value=CLAMP(value,0,255);
					ptImg[0]=ptImg[1]=ptImg[2]=value;
					ptImg[3]=255;
				}
				else
				{
					int index=(int) CLAMP(value*65535,0,65535);
					ptImg[0]=colormapJet[index*4];
					ptImg[1]=colormapJet[index*4+1];
					ptImg[2]=colormapJet[index*4+2];
					ptImg[3]=255;
				}
				ptImg[3] = (alphadata_mask.at<uchar>(i)!=255) ? 0 : 255;
			}
		}
		break;
	case CV_32FC1:
		{
			const float* ptIn=(const float*) from.data;
			for (int i=0;i<img.width()*img.height();i++,ptIn++,ptImg+=4)
			{
				value=(*ptIn-min_img)*scale;
				if (gray_level)
				{
					value=CLAMP(value,0,255);
					ptImg[0]=ptImg[1]=ptImg[2]=value;
					ptImg[3]=255;
				}
				else
				{
					int index=(int) CLAMP(value*65535,0,65535);
					ptImg[0]=colormapJet[index*4];
					ptImg[1]=colormapJet[index*4+1];
					ptImg[2]=colormapJet[index*4+2];
					ptImg[3]=255;
				}
				ptImg[3] = (alphadata_mask.at<uchar>(i)!=255) ? 0 : 255;
			}
		}
		break;
	case CV_16UC1:
		{
		const ushort* ptIn=(const ushort*) from.data;
		for (int i=0;i<img.width()*img.height();i++,ptIn++,ptImg+=4)
		{
			value=(*ptIn-min_img)*scale;
			if (gray_level)
			{
				value=CLAMP(value,0,255);
				ptImg[0]=ptImg[1]=ptImg[2]=value;
				ptImg[3]=255;
			}
			else
			{
				int index=(int) CLAMP(value*65535,0,65535);
				ptImg[0]=colormapJet[index*4];
				ptImg[1]=colormapJet[index*4+1];
				ptImg[2]=colormapJet[index*4+2];
				ptImg[3]=255;
			}
			ptImg[3] = (alphadata_mask.at<uchar>(i)!=255) ? 0 : 255;
		}
		}
		break;
	case CV_8UC1:
		{
		const uchar* ptIn=(const uchar*) from.data;
		for (int i=0;i<img.width()*img.height();i++,ptIn++,ptImg+=4)
		{
			value=(*ptIn-min_img)*scale;
			if (gray_level)
			{
				value=CLAMP(value,0,255);
				ptImg[0]=ptImg[1]=ptImg[2]=value;
				ptImg[3]=255;
			}
			else
			{

			}
			ptImg[3] = (alphadata_mask.at<uchar>(i)!=255) ? 0 : 255;
		}
		}
		break;
	}
	return img;
}

QImage CvImgToQImageARGB32::Colorbar(const QSize& size,bool gray_level)
{
    QImage img(size,QImage::Format_ARGB32);
    cv::Mat scale(size.height()-20,1,CV_32FC1,cv::Scalar(0));
    float* ptScale;
    int i;
    for (i=0,ptScale=(float*) scale.data;i<scale.rows;i++,ptScale++)
        *ptScale=max_img-(double) i/(scale.rows-1)*(max_img-min_img);

    QPainter paint(&img);
    paint.setBackground(QBrush(QColor(200,200,200)));
    paint.eraseRect(QRect(QPoint(0,0),size));
    paint.drawImage(10,10,Convert(scale,false,min_img,max_img,gray_level).scaled(QSize(32,scale.rows)));

    if (min_img<max_img)
    {
        char fmtStringDouble[24];
        double minV,maxV,inc,x;
        int nTicks;
        int tickRow;

        NNGL_LooseLabel(min_img,max_img,scale.rows/40,&minV,&maxV,&nTicks,&inc,fmtStringDouble);
        QFontInfo fontInfo(paint.font());
        for (i=0,x=maxV; x>minV -.5*inc && i<nTicks; x-=inc,i++)
        {
            tickRow=(max_img-x)/(max_img-min_img)*(scale.rows-1);
//            tickRow=(double) i/(double) (nTicks-1)*(double) (scale.rows-1);
            QString text=QString().sprintf(fmtStringDouble,x);
            paint.drawText(52,tickRow+10+fontInfo.pixelSize()/2,text);
            paint.drawLine(40,tickRow+10,50,tickRow+10);
        }
    }
    return img;
}

void CvImgToQImageARGB32::CreateColormapJet()
{
    if (! colormapJet.isEmpty())
        return;

    colormapJet.resize(4*65536);

    int i;
    uchar* ptMap;
    double fourValue;

    // De http://www.metastine.com/?p=7
    for (i=0,ptMap=colormapJet.data();i<65536;i++,ptMap+=4)
    {
         fourValue = 4 * (1.0-(double) i/(double) 65535);
         ptMap[0] = 255*CLAMP(MIN(fourValue -  1.5, -fourValue +  4.5), 0.0, 1.0);
         ptMap[1] = 255*CLAMP(MIN(fourValue -  0.5, -fourValue +  3.5), 0.0, 1.0);
         ptMap[2]= 255*CLAMP(MIN(fourValue +  0.5, -fourValue +  2.5), 0.0, 1.0);
    }
}
