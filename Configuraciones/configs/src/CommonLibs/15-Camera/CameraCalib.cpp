#include "CameraCalib.h"
#include <QStringList>

CameraCalib::CameraCalib()
{
    pix_2_mm=-1.0;
    pix_2_mm_int=pix_2_mm_ext=-1.0;       // NACHO NEW 2015/08/28

    // NACHO NEW 2015/09/02
    lens_central_point_pix=QPointF(2592/2,1550/2);
    lens_dist_pix_x << 1.123017e-007  << 2.330609e-002; // << 3.743898e-007 << 0.025522;
    lens_dist_pix_y << 1.711841e-009 << 2.347598e-002;
}

bool CameraCalib::Initialize(const QString& init_xml)
{
//    QStringList fields,values;
//    fields << "Pixel_To_mm#Calibration" << "Pixel_To_mm_Int#Calibration" << "Pixel_To_mm_Ext#Calibration";  // NACHO MODIF 2015/08/28
//    if (! Xml::Parse(init_xml,fields,&values))
//    {
//        msg="Calibration XML not well formed";
//        return false;
//    }

//    bool ok=true;
//    this->pix_2_mm=values.takeFirst().toDouble(&ok);
//    this->pix_2_mm_int=values.takeFirst().toDouble(&ok);  // NACHO NEW 2015/08/28
//    this->pix_2_mm_ext=values.takeFirst().toDouble(&ok);  // NACHO NEW 2015/08/28

//    if (! values.isEmpty())     // Ensure that no field is forgotten
//        return false;

//    return ok;
    return false;
}

QPointF CameraCalib::Pixels2MM(const QPointF& pix) const // NACHO NEW 2015/09/02
{
    QPointF pix_rel(pix-lens_central_point_pix);
    double r2=QVector2D(pix_rel).lengthSquared();
    QPointF undist_mm(lens_dist_pix_x[0]*r2+lens_dist_pix_x[1]*pix_rel.x(),lens_dist_pix_y[0]*r2+lens_dist_pix_y[1]*pix_rel.y());

    return undist_mm;
}

std::vector<cv::Point2f> CameraCalib::Pixels2MM(const std::vector<cv::Point2f>& pix) const // NACHO NEW 2015/09/02
{
    std::vector<cv::Point2f> mm(pix.size());
    for (unsigned int i=0;i<pix.size();i++)
    {
        QPointF undist_mm=Pixels2MM(QPointF(pix[i].x,pix[i].y));
        mm[i].x=undist_mm.x(); mm[i].y=undist_mm.y();
    }
    return mm;
}

double CameraCalib::PolyVal(const QVector<double>& pol,double x) const // NACHO NEW 2015/09/02
{
    double y=0;
    for (int i=0;i<pol.size();i++)
        y=y*x+pol[i];
    return y;
}

QString CameraCalib::GetMessage() const
{
    return msg;
}

