#ifndef FASTRANSAC_FINDCIRCLE_H
#define FASTRANSAC_FINDCIRCLE_H

#include "02-AuxFunctions/MyRansac.h"
#include <QRectF>
#include <05-QtUtils/QVector3Dd.h>
#include <omp.h>
#include <QFile>
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
#include <unistd.h>


#define MODEL_N_PARAMS_CIRCLE  3
#define I_MODEL_CY 0
#define I_MODEL_CZ 1
#define I_MODEL_R 2

#define MODEL_N_POINTS_CIRCLE  3


class FastRANSAC_FindCircle : public MyRansac<MyPoint3D>
{
private:
    QVector<MyPoint3D> candidate_points;
    double best_model_avgx;
public:
    QRectF center_yz_range;
    double r_min,r_max;
public:
    FastRANSAC_FindCircle(int i_max_points);
    virtual ~FastRANSAC_FindCircle();
    void AddCandidatePoint(double x, double y,double z);
    void AddCandidatePoint(QVector3Dd p);
    void AddImagePoints(QList<QVector3Dd> points);
    bool ReadFromFile(QString filename);

    bool Run(double max_err_inlier,int i_n_max_iterations,int i_n_min_inliers);
protected:
    virtual double ErrFun(const MyPoint3D &point,const double* modelParamsPtr);
    virtual bool FitModel(const QVector<int>& point_indexes);
    virtual QVector<int>  SelectRandomOverloaded();
private:
    inline static double GetDistance(double pty,double ptz,double ceny,double cenz,double rad) { return sqrt((pty-ceny)*(pty-ceny)+(ptz-cenz)*(ptz-cenz))-rad; }
public:
    double GetAvgX() const { return best_model_avgx; }
    double GetCenterY() const { return best_model[I_MODEL_CY]; }
    double GetCenterZ() const { return best_model[I_MODEL_CZ]; }
    double GetDiam() const { return best_model[I_MODEL_R]*2; }
    double GetRadius() const { return best_model[I_MODEL_R]; }
//    int GetIterations() const { return itn; }
    int Get_nmodelparams() const { return n_model_params;} // modificado 2020-05-06 SARA
    const QVector<MyPoint3D>& GetInliers() const { return inliers; }
    const QVector<MyPoint3D>& GetCandidatePoints() const {  return candidate_points; }
    double GetStd() const;
};

class FastRANSAC_FindCircleMultiThread // De momento no se usa
{
private:
    QVector<FastRANSAC_FindCircle*> thread;
    int i_best_thread;
public:
    FastRANSAC_FindCircleMultiThread(int i_max_points,int i_nThreads);
    ~FastRANSAC_FindCircleMultiThread();
    void AddCandidatePoint(double x, double y,double z);
    bool Run(double max_err_inlier,int i_n_max_iterations,int i_n_min_inliers,QRectF center_yz_range,double r_min,double r_max);
    const QVector<MyPoint3D>& GetAllPoints() const { return thread[0]->GetCandidatePoints(); }
public:
    double GetAvgX() const { return thread[i_best_thread]->GetAvgX(); }
    double GetCenterY() const { return thread[i_best_thread]->GetCenterY(); }
    double GetCenterZ() const { return thread[i_best_thread]->GetCenterZ(); }
    double GetDiam() const { return thread[i_best_thread]->GetDiam(); }
    double GetRadius() const { return thread[i_best_thread]->GetRadius(); }
//    int GetIterations() const { return itn; }
    const QVector<MyPoint3D>& GetInliers() const { return thread[i_best_thread]->GetInliers(); }
    double GetStd() const { return thread[i_best_thread]->GetStd(); }
};
#endif // FASTRANSAC_FINDCIRCLE_H
