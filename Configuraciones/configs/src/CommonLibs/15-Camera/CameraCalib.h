#ifndef CAMERACALIB_H
#define CAMERACALIB_H

#include <QString>
#include <QPointF>
#include <QSizeF>
#include <QVector2D>
#include <QVector>
#include <opencv2/opencv.hpp>

/**
 * \ingroup dsipluscamera
 * @brief The CameraCalib clase para la definición de una calibración de cámaras de pixel a mm.
 */
class CameraCalib
{
    friend class QDebugTestDialog; // NACHO NEW 2015/09/04
private:
    double pix_2_mm;
    double pix_2_mm_int,pix_2_mm_ext;       // NACHO NEW 2015/08/28
    QString msg;
    QVector<double> lens_dist_pix_x,lens_dist_pix_y;          // NACHO NEW 2015/09/02
    QPointF lens_central_point_pix;          // NACHO NEW 2015/09/02
public:
    CameraCalib();

    bool Initialize(const QString& xml_init);
    QString GetMessage() const;

    double Pixels2MM() const { return pix_2_mm; }
    void SetPixel2MM(double px2mmIn){ this->pix_2_mm = px2mmIn;};
    double Pixels2MM_Int() const { return pix_2_mm_int; }   // NACHO NEW 2015/08/28
    double Pixels2MM_Ext() const { return pix_2_mm_ext; }   // NACHO NEW 2015/08/28

    QPointF Pixels2MM(const QPointF& pix) const; // NACHO NEW 2015/09/02
    std::vector<cv::Point2f> Pixels2MM(const std::vector<cv::Point2f>& pix) const; // NACHO NEW 2015/09/02
private:
    double PolyVal(const QVector<double>& pol,double x) const; // NACHO NEW 2015/09/02
};

#endif // CAMERACALIB_H
