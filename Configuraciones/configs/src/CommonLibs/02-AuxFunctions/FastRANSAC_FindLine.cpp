#include "FastRANSAC_FindLine.h"
#include <omp.h>
#include <QFile>
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
#include <unistd.h>

// #pragma GCC optimize ("O3")

FastRANSAC_FindLine::FastRANSAC_FindLine(int i_max_points) : MyRansac<MyPoint3D>(MODEL_N_PARAMS_LINE,MODEL_N_POINTS_LINE)
{
    candidate_points.reserve(i_max_points);
    //candidate_points.resize(i_max_points);
}

bool FastRANSAC_FindLine::ReadFromFile(QString filename)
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
        QVector3Dd punto;
        punto.setX(campos[0].toDouble());
        punto.setY(campos[1].toDouble());
        punto.setZ(campos[2].toDouble());
        scan.append(punto);
    }

    this->AddImagePoints(scan);
    fid.flush();
    fid.close();

    return true;
}


void FastRANSAC_FindLine::AddImagePoints(QList<QVector3Dd> points)
{
    for(QVector3Dd p : points)
    {
        candidate_points.append(MyPoint3D(p.x(),p.y(),p.z()));
    }
}

void FastRANSAC_FindLine::AddCandidatePoint(double x, double y, double z)
{
    candidate_points.append(MyPoint3D(x,y,z));
}


void FastRANSAC_FindLine::AddCandidatePoint(QVector3Dd p)
{
    candidate_points.append(MyPoint3D(p.x(),p.y(),p.z()));
}


bool FastRANSAC_FindLine::Run(double max_err_inlier, int i_n_max_iterations, int i_n_min_inliers)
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

double FastRANSAC_FindLine::ErrFun(const MyPoint3D &point,const double* modelParamsPtr)
{
    double d=GetDistance(point.x,point.y,point.z,modelParamsPtr[I_MODEL_AX],modelParamsPtr[I_MODEL_AY],modelParamsPtr[I_MODEL_AZ],modelParamsPtr[I_MODEL_BX],modelParamsPtr[I_MODEL_BY],modelParamsPtr[I_MODEL_BZ]);
    return fabs(d);
}


bool FastRANSAC_FindLine::FitModel(const QVector<int>& point_indexes)
{
    if (point_indexes.count()!=MODEL_N_POINTS_LINE)
        return false;
    // con la relación :
    // A = (Ax,Ay,Az)
    // B = (Bx,By,Bz)
    // AB = (Bx-Ax,By-Ay,Bz-Az) -> vector director

    // Ecuacion vectorial:
    // (x,y,z) = (Ax,Ay,Az)+ lambda*(ABx,ABy,ABz);  #para cada valor de lambda se tiene un punto de la recta
    // Ecuaciones pramétricas:
    // x = Ax+lambda*ABx
    // y = Ay+lambda*ABy
    // z = Az+lambda*ABz
    // Ecuación continua:
    // (x-Ax)/ABx=(y-Ay)/ABy=(z-Az)/ABz
    // Ecuaciones implícitas: se corresponden con las ecuaciones de dos planos y la recta resultante es intersección de esos dos planos
    // x-Ax-ABx*[(y-Ay)/ABy] = 0
    // y-Ay-ABy*[(z-Az)/ABz] = 0


    // Compute the circle parameters from 3 points
    // http://ambrsoft.com/TrigoCalc/Circle3D.htm
  const MyPoint3D *pt1=candidate_points.constData()+point_indexes[0];
  const MyPoint3D *pt2=candidate_points.constData()+point_indexes[1];
//    double a = pt1->y*(pt2->z-pt3->z) - pt1->z*(pt2->y-pt3->y) + pt2->y*pt3->z - pt3->y*pt2->z;
//    double b = pt1->y2z2*(pt3->z-pt2->z) + pt2->y2z2*(pt1->z-pt3->z) + pt3->y2z2*(pt2->z-pt1->z);
//    double c = pt1->y2z2*(pt2->y-pt3->y) + pt2->y2z2*(pt3->y-pt1->y) + pt3->y2z2*(pt1->y-pt2->y);
//    double d = pt1->y2z2*(pt3->y*pt2->z-pt2->y*pt3->z) + pt2->y2z2*(pt1->y*pt3->z-pt3->y*pt1->z) + pt3->y2z2*(pt2->y*pt1->z-pt1->y*pt2->z);

  //    fit_model[I_MODEL_CY]=-b/(2*a);
  //    fit_model[I_MODEL_CZ]=-c/(2*a);
  //    fit_model[I_MODEL_R]=sqrt((b*b+c*c-4*a*d)/(4*a*a));

  //    // Favor lower side of circle (center above all points)
  //    if (! (fit_model[I_MODEL_CZ]>=pt1->z && fit_model[I_MODEL_CZ]>=pt2->z && fit_model[I_MODEL_CZ]>=pt3->z))
  //        fit_model[I_MODEL_R] *= 5;


//    double Ax=pt1->x;
//    double Ay=pt1->y;
//    double Az=pt1->z;
//    double Bx=pt2->x;
//    double By=pt2->y;
//    double Bz=pt2->z;

//    double AB_0=(Bx-Ax);
//    double AB_1=(By-Ay);
//    double AB_2=(Bz-Az);

//    int lambda;

//    double x=Ax+lambda*AB_0;
//    double y=Ay+lambda*AB_1;
//    double z=Az+lambda*AB_2;



    fit_model[I_MODEL_AX]=pt1->x;
    fit_model[I_MODEL_AY]=pt1->y;
    fit_model[I_MODEL_AZ]=pt1->z;
    fit_model[I_MODEL_BX]=pt2->x;
    fit_model[I_MODEL_BY]=pt2->y;
    fit_model[I_MODEL_BZ]=pt2->z;




    return true;
}


//QVector<int> FastRANSAC_FindLine::SelectRandomOverloaded()
//{
//    return MyRansac::SelectRandomOverloaded();
//}

QVector<int> FastRANSAC_FindLine::SelectRandomOverloaded()
{
    QVector<int> random_points(n_points_for_model);

    if (n_total_points<=500)
        return MyRansac::SelectRandomOverloaded();
    random_points[0]=RandomBetween(n_total_points/10, n_total_points/3);
    random_points[1]=RandomBetween(n_total_points*2/3,n_total_points*0.90);

    return random_points;
}


double FastRANSAC_FindLine::GetDistance(double ptx, double pty, double ptz, double ax, double ay, double az, double bx, double by, double bz)
{
    // Para calcular la distancia de un punto en el espacio P a una recta r (formada por los puntos A y B):
    // d(P,r) = (modulo(vector_APxAB))/modulo(vector_AB)
    // AP = (Px-Ax,Py-Ay,Pz-Az)
    // AB = (Bx-Ax,By-Ay,Bz-Az)
    // APxAB = [(Py-Ay)*(Bz-Az)-(Pz-Az)*(By-Ay)] - [(Px-Ax)*(Bz-Az)-(Pz-Az)*(Bx-Ax)] + [(Px-Ax)*(By-Ay)-(Py-Ay)*(Bx-Ax)]
    // modulo(vector_AB) = sqrt((Bx-Ax)*(Bx-Ax)+(By-Ay)*(By-Ay)+(Bz-Az)*(Bz-Az))
    // modulo(vector_APxAB) = sqrt(vector_AB[0]*vector_AB[0]+vector_AB[1]*vector_AB[1]+vector_AB[2]*vector_AB[2])

    QVector<double> vectorAB(3), vectorAP(3), vectorAPxAB(3);
    double moduloAPxAB, moduloAB, distancia;

    vectorAP[0]=(ptx-ax);
    vectorAP[1]=(pty-ay);
    vectorAP[2]=(ptz-az);
    vectorAB[0]=(bx-ax);
    vectorAB[1]=(by-ay);
    vectorAB[2]=(bz-az);
    vectorAPxAB[0]=vectorAP[1]*vectorAB[2]-vectorAP[2]*vectorAB[1]; // +i
    vectorAPxAB[1]=-(vectorAP[0]*vectorAB[2]-vectorAP[2]*vectorAB[0]); // -j
    vectorAPxAB[2]=vectorAP[0]*vectorAB[1]-vectorAP[1]*vectorAB[0]; // +k

    moduloAB=sqrt(vectorAB[0]*vectorAB[0]+vectorAB[1]*vectorAB[1]+vectorAB[2]*vectorAB[2]);
    moduloAPxAB=sqrt(vectorAPxAB[0]*vectorAPxAB[0]+vectorAPxAB[1]*vectorAPxAB[1]+vectorAPxAB[2]*vectorAPxAB[2]);

    distancia=moduloAPxAB/moduloAB;

    return distancia;
}

double FastRANSAC_FindLine::GetStd() const
{
    double sumErr=0;
    for (int i=0;i<inliers.size();i++)
    {
        sumErr+=fabs(GetDistance(inliers[i].x,inliers[i].y,inliers[i].z,best_model[I_MODEL_AX],best_model[I_MODEL_AY],best_model[I_MODEL_AZ],best_model[I_MODEL_BX],best_model[I_MODEL_BY],best_model[I_MODEL_BZ]));
    }
    return sumErr/inliers.size();
}


FastRANSAC_FindLineMultiThread::FastRANSAC_FindLineMultiThread(int i_max_points,int i_nThreads) : thread(i_nThreads)
{
    for (int i=0;i<i_nThreads;i++)
    {
        thread[i]=new FastRANSAC_FindLine(i_max_points);
    }
}


FastRANSAC_FindLineMultiThread::~FastRANSAC_FindLineMultiThread()
{
    for (int i=0;i<thread.count();i++)
    {
        delete thread[i];
    }
}


bool FastRANSAC_FindLineMultiThread::Run(double max_err_inlier, int i_n_max_iterations, int i_n_min_inliers)
{
    int nThreads = thread.count();
    QVector<bool> isOk(nThreads);
    omp_set_dynamic(0); // Explicitly disable dynamic teams
    omp_set_num_threads(nThreads);
#pragma omp parallel for
    for (int i=0;i<nThreads;i++)
        isOk[i]=thread[i]->Run(max_err_inlier,i_n_max_iterations/nThreads,i_n_min_inliers);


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


bool FastRANSAC_FindLineMultiThread::ReadFile(QString filename)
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
        QVector3Dd punto;
        punto.setX(campos[0].toDouble());
        punto.setY(campos[1].toDouble());
        punto.setZ(campos[2].toDouble());
        scan.append(punto);
    }

    for (int i=0;i<thread.count();i++)
         thread[i]->AddImagePoints(scan);

    fid.flush();
    fid.close();

    return true;

}


void FastRANSAC_FindLineMultiThread::AddCandidatePoint(double x, double y, double z)
{
    for (int i=0;i<thread.count();i++)
        thread[i]->AddCandidatePoint(x,y,z);
}

