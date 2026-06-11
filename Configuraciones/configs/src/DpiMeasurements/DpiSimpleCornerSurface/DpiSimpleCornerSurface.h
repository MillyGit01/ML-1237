#ifndef DPISIMPLECORNERSURFACEMEASUREMENT_H
#define DPISIMPLECORNERSURFACEMEASUREMENT_H

#include "DpiSimpleCornerSurface_global.h"
#include <SmMachine/Measurement/Measurement.h>

extern "C"  { void* NewMeasurement(); }

class DPISIMPLECORNERSURFACE_EXPORT DpiSimpleCornerSurface : public Sm::Measurement
{
        Q_OBJECT

        qreal mRmin = 0;
        qreal mRmax = 100000;
        qreal mZmin = -100000;
        qreal mZmax =  100000;

    public:
        DpiSimpleCornerSurface(QString name = QString());
        virtual ~DpiSimpleCornerSurface() { }

private:
       void calculate() override;
       cv::Mat rectifyImg(const cv::Mat &inImg, bool flipImg = false, QVector<int>* outContour = nullptr);
       QVector<int> detectPixelsContour(const cv::Mat &img);
       void loadOptions();
       void saveData(const QVector<QVector3D> &points, QString filename);
       void saveData(const QVector<int> &data, QString filename);
};



#endif // DPISIMPLECORNERSURFACEMEASUREMENT_H
