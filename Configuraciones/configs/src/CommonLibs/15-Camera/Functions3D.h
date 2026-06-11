#ifndef FUNCTIONS3D_H
#define FUNCTIONS3D_H

#include <opencv2/core/core.hpp>


void DistancesPointsToLine(const cv::Mat& xyz,const cv::Point3d& linePt1,const cv::Point3d& lineVec,cv::Mat* d);
double DistanceLineLine(const cv::Point3d& line1Pt,const cv::Point3d& line1Vec,
                        const cv::Point3d& line2Pt,const cv::Point3d& line2Vec);
cv::Point3d CorteRectaPlano(const cv::Point3d& pt1Recta,const cv::Point3d& pt2Recta,const cv::Mat& plano_abcd);
cv::Point3d UnitVector(const cv::Point3d& pt) { double norm=sqrt(pt.dot(pt)); return cv::Point3d(pt.x/norm,pt.y/norm,pt.z/norm); }
cv::Point3d UnitVector(const double* pt) { double norm=sqrt(pt[0]*pt[0]+pt[1]*pt[1]+pt[2]*pt[2]); return cv::Point3d(pt[0]/norm,pt[1]/norm,pt[2]/norm); }

class RegionLimits3D
{
public:
    double x_lim[2],y_lim[2],z_lim[2];

    inline bool IsInsideRegion(const cv::Point3d& point) const {     return point.x>=x_lim[0] && point.x<=x_lim[1] && point.y>=y_lim[0] && point.y<=y_lim[1] && point.z>=z_lim[0] && point.z<=z_lim[1]; }

    inline bool IsInsideRegion(const double* ptXYZ) const {      return ptXYZ[0]>=x_lim[0] && ptXYZ[0]<=x_lim[1] && ptXYZ[1]>=y_lim[0] && ptXYZ[1]<=y_lim[1] && ptXYZ[2]>=z_lim[0] && ptXYZ[2]<=z_lim[1]; }

    bool ReadFromXml(const char* tag_path);
};

#endif // FUNCTIONS3D_H
