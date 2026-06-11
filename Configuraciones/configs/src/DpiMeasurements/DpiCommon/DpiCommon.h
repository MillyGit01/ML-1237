#ifndef DPICOMMON_H
#define DPICOMMON_H

#include "DpiCommon_global.h"
#include "DpiPore.h"

class DPICOMMON_EXPORT DpiCommon
{

    public:
    static QPoint GetSectionFromAtScanCylGross(const cv::Mat in, cv::Mat& out, qreal rmin, qreal rmax, bool clone = false, int pixelOffset=0);
    static QPoint GetSectionFromAtScanCylPrecise(const cv::Mat in, cv::Mat& out, qreal rmin, qreal rmax, qreal zmin, qreal zmax, bool clone = false, bool medianValues=false, int pixelOffset=0);
        static cv::Mat cyl2cart(const cv::Mat in);
        static cv::Mat cart2cyl(const cv::Mat in);
	static bool composeMatrix(const cv::Mat &original, cv::Mat &destino, int n_filas);

	static QList<float> getZ(const QList<QVector3D>& points);
	static QList<float> getY(const QList<QVector3D>& points);
	static QList<float> getX(const QList<QVector3D>& points);
	static QList<QVector3D> filterPointsByZ(const QList<QVector3D>& points, qreal min, qreal max);
	static QList<QVector3D> filterPointsByY(const QList<QVector3D>& points, qreal min, qreal max);
	static QList<QVector3D> filterPointsByX(const QList<QVector3D>& points, qreal min, qreal max);
	static  bool SaveData(QList<int> data, QString filename);
	static bool SaveData(QList<float> data, QString filename);
	static bool SavePoints(QList<QVector3D> data, QString filename);
	static bool prepostMatrix(const cv::Mat &inMat, cv::Mat &outMat, int nRowsExpanded);
};

#endif // DPICOMMON_H
