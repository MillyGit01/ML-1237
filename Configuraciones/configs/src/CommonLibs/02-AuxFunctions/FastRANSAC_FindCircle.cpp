#include "FastRANSAC_FindCircle.h"
#include <omp.h>

// #pragma GCC optimize ("O3")

FastRANSAC_FindCircle::FastRANSAC_FindCircle(int i_max_points) :
MyRansac<MyPoint3D>(MODEL_N_PARAMS_CIRCLE,MODEL_N_POINTS_CIRCLE)
{
    candidate_points.reserve(i_max_points);
}

void FastRANSAC_FindCircle::AddImagePoints(QList<QVector3Dd> points) 
{
    for(QVector3Dd p : points)
    {
        candidate_points.append(MyPoint3D(p.x(),p.y(),p.z()));
    }
}

bool FastRANSAC_FindCircle::ReadFromFile(QString filename) 
{
    //printf("Leyendo archivo: %s\n", filename.toStdString().c_str());fflush(0);
    filename = filename.simplified();
    QFile fid(filename);
    LogManager::factoryLogManager()->EscribirTexto(TR("Reading input file for scan '%1'.").arg(filename).toStdString(), LogManager::log_log2, true);
    if(!fid.open(QFile::ReadOnly))
    {
        LogManager::factoryLogManager()->EscribirTexto(TR("File '%1' can not be readed as scan input.").arg(filename).toStdString(), LogManager::log_warning, true);
        return false;
    }
    QList<QVector3Dd> scan;
    while(!fid.atEnd())
    {
        QString linea = fid.readLine().trimmed();
        QStringList campos = linea.split(",");
        if(campos.length() != 3)
        {
//            if(scan.count() > 0)
//            {
//                this->scansData.append(scan);
//                scan.clear();
//            }
            continue;
        }
        QVector3Dd punto; // Dependiendo de en que plano tengamos el circulo nos interesan unas coordenadas un otras.
        // EN este algoritmo se utilizan los valores Y,Z para salcular el circulo pero generalmente los nuestros se proyectan sobre el plano X,Y
        // Por tanto para nosotros Z sera X y X sera Z (?)
        punto.setX(campos[2].toDouble());
        punto.setY(campos[1].toDouble());
        punto.setZ(campos[0].toDouble());
        scan.append(punto);
    }

    this->AddImagePoints(scan);
    fid.flush();
    fid.close();

    return true;
}

void FastRANSAC_FindCircle::AddCandidatePoint(double x, double y, double z)
{
    candidate_points.append(MyPoint3D(x,y,z));
}

void FastRANSAC_FindCircle::AddCandidatePoint(QVector3Dd p) 
{
    candidate_points.append(MyPoint3D(p.x(),p.y(),p.z()));
}

bool FastRANSAC_FindCircle::Run(double max_err_inlier, int i_n_max_iterations, int i_n_min_inliers)
{
    bool isOk=MyRansac::Run(candidate_points,i_n_max_iterations,max_err_inlier,candidate_points.count()+1); // i_n_min_inliers);
    if (isOk)
    {
        best_model_avgx=0;
        for (int i=0;i<inliers.count();i++)
            best_model_avgx+=inliers[i].x;
        best_model_avgx/=inliers.count();
    }

    return isOk && inliers.count()>=i_n_min_inliers;
}

double FastRANSAC_FindCircle::ErrFun(const MyPoint3D &point,const double* modelParamsPtr)
{
//    if (! center_yz_range.contains(modelParamsPtr[I_MODEL_CY],modelParamsPtr[I_MODEL_CZ]))
//        return 1.0e6;
//    if (modelParamsPtr[I_MODEL_R]<r_min || modelParamsPtr[I_MODEL_R]>r_max)
//        return 1.0e6;

    double d=GetDistance(point.y,point.z,modelParamsPtr[I_MODEL_CY],modelParamsPtr[I_MODEL_CZ],modelParamsPtr[I_MODEL_R]);
   return fabs(d);
}

bool FastRANSAC_FindCircle::FitModel(const QVector<int>& point_indexes)
{
    if (point_indexes.count()!=MODEL_N_POINTS_CIRCLE)
        return false;

    // Compute the circle parameters from 3 points
    // http://ambrsoft.com/TrigoCalc/Circle3D.htm
    const MyPoint3D *pt1=candidate_points.constData()+point_indexes[0],*pt2=candidate_points.constData()+point_indexes[1],*pt3=candidate_points.constData()+point_indexes[2];
    double a = pt1->y*(pt2->z-pt3->z) - pt1->z*(pt2->y-pt3->y) + pt2->y*pt3->z - pt3->y*pt2->z;
    double b = pt1->y2z2*(pt3->z-pt2->z) + pt2->y2z2*(pt1->z-pt3->z) + pt3->y2z2*(pt2->z-pt1->z);
    double c = pt1->y2z2*(pt2->y-pt3->y) + pt2->y2z2*(pt3->y-pt1->y) + pt3->y2z2*(pt1->y-pt2->y);
    double d = pt1->y2z2*(pt3->y*pt2->z-pt2->y*pt3->z) + pt2->y2z2*(pt1->y*pt3->z-pt3->y*pt1->z) + pt3->y2z2*(pt2->y*pt1->z-pt1->y*pt2->z);

    fit_model[I_MODEL_CY]=-b/(2*a);
    fit_model[I_MODEL_CZ]=-c/(2*a);
    fit_model[I_MODEL_R]=sqrt((b*b+c*c-4*a*d)/(4*a*a));

    // Favor lower side of circle (center above all points)
    if (! (fit_model[I_MODEL_CZ]>=pt1->z && fit_model[I_MODEL_CZ]>=pt2->z && fit_model[I_MODEL_CZ]>=pt3->z))
        fit_model[I_MODEL_R] *= 5;

    return true;
}

QVector<int> FastRANSAC_FindCircle::SelectRandomOverloaded()
{
    QVector<int> random_points(n_points_for_model);

    if (n_total_points<=500)
        return MyRansac::SelectRandomOverloaded();
    random_points[0]=RandomBetween(250,n_total_points-250);
    random_points[1]=random_points[0]-RandomBetween(150,250);
    random_points[2]=random_points[0]+RandomBetween(150,250);

    return random_points;
}

double FastRANSAC_FindCircle::GetStd() const
{
    double sumErr=0;
    for (int i=0;i<inliers.size();i++)
    {
        sumErr+=fabs(GetDistance(inliers[i].y,inliers[i].z,best_model[I_MODEL_CY],best_model[I_MODEL_CZ],best_model[I_MODEL_R]));
    }
    return sumErr/inliers.size();
}


FastRANSAC_FindCircleMultiThread::FastRANSAC_FindCircleMultiThread(int i_max_points,int i_nThreads) : thread(i_nThreads)
{
    for (int i=0;i<i_nThreads;i++)
    {
        thread[i]=new FastRANSAC_FindCircle(i_max_points);
    }
}

FastRANSAC_FindCircleMultiThread::~FastRANSAC_FindCircleMultiThread()
{
    for (int i=0;i<thread.count();i++)
    {
        delete thread[i];
    }
}

void FastRANSAC_FindCircleMultiThread::AddCandidatePoint(double x, double y, double z)
{
    for (int i=0;i<thread.count();i++)
        thread[i]->AddCandidatePoint(x,y,z);
}

bool FastRANSAC_FindCircleMultiThread::Run(double max_err_inlier, int i_n_max_iterations, int i_n_min_inliers,QRectF center_yz_range,double r_min,double r_max)
{
    int nThreads = thread.count();
    QVector<bool> isOk(nThreads);
    omp_set_dynamic(0); // Explicitly disable dynamic teams
    omp_set_num_threads(nThreads);
#pragma omp parallel for
    for (int i=0;i<nThreads;i++)
    {
        thread[i]->center_yz_range=center_yz_range;
        thread[i]->r_min=r_min;
        thread[i]->r_max=r_max;
        isOk[i]=thread[i]->Run(max_err_inlier,i_n_max_iterations/nThreads,i_n_min_inliers);
    }
    int best_count=0;
    for (int i=0;i<nThreads;i++)
    {
        if (thread[i]->GetInliers().count()>=best_count)
        {
            best_count=thread[i]->GetInliers().count();
            i_best_thread=i;
        }
    }

    return isOk[i_best_thread];
}

