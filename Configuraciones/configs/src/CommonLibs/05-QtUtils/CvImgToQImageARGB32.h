#ifndef CVIMGTOQIMAGEARGB32_H
#define CVIMGTOQIMAGEARGB32_H

#include <opencv2/opencv.hpp>
#include <QImage>

class CvImgToQImageARGB32
{
private:
    static QVector<uchar> colormapJet;
    static double min_img,max_img,scale;
public:
    CvImgToQImageARGB32();

    static QImage Convert(const cv::Mat& from,bool auto_scale=true,double min_val=-1,double max_val=-1,bool gray_level=true, double value_transparent=-1.0e10);
	static QImage Convert(const cv::Mat& from,cv::Mat alphadata_mask,bool auto_scale=true,double min_val=-1,double max_val=-1,bool gray_level=true);
    static QImage Colorbar(const QSize& size,bool gray_level=true);
private:
    static void CreateColormapJet();
};

#endif // CVIMGTOQIMAGEARGB32_H
