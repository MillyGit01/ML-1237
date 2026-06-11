#include "Functions3D.h"
#include <QVector>
#include <QString>
#include "04-Xml/procesaconfiguracionxml.h"

void DistancesPointsToLine(const cv::Mat& xyz,const cv::Point3d& linePt1,const cv::Point3d& lineVec,cv::Mat* d)
{
    int n=xyz.rows;
    *d=cv::Mat(n,1,CV_64FC1);
    cv::Point3d linePt2=linePt1+lineVec;
    double* ptD=(double*) d->ptr();
    double* ptXYZ=(double*) xyz.ptr();
    double den=sqrt(lineVec.dot(lineVec));

    for (int i=0;i<n;i++,ptXYZ+=xyz.cols)
    {
        cv::Point3d point(ptXYZ[0],ptXYZ[1],ptXYZ[2]);
        cv::Point3d cross=(linePt2-point).cross(linePt1-point);
        ptD[i]=sqrt(cross.dot(cross))/den;
    }

}

double DistanceLineLine(const cv::Point3d& line1Pt,const cv::Point3d& line1Vec,
                        const cv::Point3d& line2Pt,const cv::Point3d& line2Vec)
{
    cv::Point3d ucrossv=line1Vec.cross(line2Vec);
    cv::Point3d PQ=line2Pt-line1Pt;
    return fabs(PQ.dot(ucrossv))/sqrt(ucrossv.dot(ucrossv));
}



cv::Point3d CorteRectaPlano(const cv::Point3d &pt1Recta, const cv::Point3d &dirRecta, const cv::Mat &plano_abcd)
{
    double t;
    double a=plano_abcd.at<double>(0,0),b=plano_abcd.at<double>(0,1),c=plano_abcd.at<double>(0,2),d=plano_abcd.at<double>(0,3);
    t=(a*pt1Recta.x+b*pt1Recta.y+c*pt1Recta.z + d)/-(a*dirRecta.x+b*dirRecta.y+c*dirRecta.z);

    return pt1Recta+t*dirRecta;
}

bool RegionLimits3D::ReadFromXml(const char *tag_path)
{
    QVector<double> validX,validY,validZ;
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(QString("ValidX#")+tag_path,&validX);
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(QString("ValidY#")+tag_path,&validY);
    CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter(QString("ValidZ#")+tag_path,&validZ);
    x_lim[0]=validX[0];
    x_lim[1]=validX[1];
    y_lim[0]=validY[0];
    y_lim[1]=validY[1];
    z_lim[0]=validZ[0];
    z_lim[1]=validZ[1];

    return true;
}
