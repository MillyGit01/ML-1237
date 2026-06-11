#ifndef IMAGE_H
#define IMAGE_H

#include <QDateTime>
#include <QSize>
#include <QImage>

namespace cv
{
    class Mat;
}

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
    qreal* GetPtr();
    const qreal* GetPtr() const;
    QSize GetSize() const;
    int GetBytesPerPixel() const;
    bool IsEmpty() const;

    bool SetImage(qreal* ptr,int width,int height);
    bool Save(const char* filename) const;

    cv::Mat& CvImg() { return *cv_img; }
    const cv::Mat& CvImg() const { return *cv_img; }

    QImage ToQImageARGB32(qreal limit,qreal limit2) const;

    QString GetFilename() const { if (additional_info.startsWith("<HEADER>")) return "Simul"; else return additional_info; }

    qreal InterpolatedValue(qreal col,qreal row) const;
    static qreal InterpolatedValue(const cv::Mat& real_img,qreal col,qreal row);

    QString OpenCVImageType() const;
    static QString OpenCVImageType(const cv::Mat& m);
};


#endif // IMAGE_H
