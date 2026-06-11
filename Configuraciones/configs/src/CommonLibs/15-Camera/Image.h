#ifndef IMAGE_H
#define IMAGE_H

#include <QDateTime>
#include <QSize>
#include <QImage>
#include <QRect>
#include <QColor>

namespace cv
{
    class Mat;
}

/**
 * \ingroup dsipluscamera
 * @brief The Image class Clase contenedor de imagen utilizada por los plugins de las cámaras.
 */
class Image
{
private:
    cv::Mat* cv_img;
public:
    QDateTime time;
    QString additional_info;
public:
    Image();
    Image(const QSize& size);
    Image(const Image& copy);
    ~Image();
    Image& operator=(const Image& copy);
    bool operator != (const Image& other) const { return time!=other.time; }
    unsigned short* GetPtr();
    const unsigned short* GetPtr() const;
    QSize GetSize() const;
    int GetBytesPerPixel() const;
    bool IsEmpty() const;
    bool IsColor() const;
    bool SetImage(const unsigned short* ptr,int width,int height,bool do_deep_copy=true);
    bool SetImage(const unsigned char* ptr,int width,int height);
    bool Save(const char* filename, bool to8bits = false, int quality = 100) const;

    cv::Mat& CvImg() { return *cv_img; }
    const cv::Mat& CvImg() const { return *cv_img; }

    QImage ToQImageARGB32(int transparentColor, bool from16to8, bool maximizeDynamicRange,int* maValue=NULL) const;

    QString GetFilename() const { if (additional_info.startsWith("<HEADER>")) return "Simul"; else return additional_info; }

    qreal InterpolatedValue(qreal col,qreal row) const;
    static qreal InterpolatedValue(const cv::Mat& real_img,qreal col,qreal row);

    QString OpenCVImageType() const;
    static QString OpenCVImageType(const cv::Mat& m);

    void GenerateColorVersion();
    void OverlayRectangle(QRect,  int color);
    void OverlayCircle(QPoint center, double radio, int color);
    bool SetRGB(const unsigned short *ptr, int width, int height);
    bool SetBGR(const unsigned short *ptr, int width, int height);
};


#endif // IMAGE_H
