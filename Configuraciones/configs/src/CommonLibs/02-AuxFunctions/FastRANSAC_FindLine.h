#ifndef RANSACLINE_H
#define RANSACLINE_H
#include <02-AuxFunctions/MyRansac.h>
#include <QVector3D>
#include <05-QtUtils/QVector3Dd.h>
#include <omp.h>
#include <QFile>
#include <03-DSIplusUtil/AuxFn.h>
#include <03-DSIplusUtil/logmanager.h>
#include <unistd.h>

//#define RECTA_2D // si está sin comentar es una recta 2D con 4 parametros (pendiente de implementar); si está comentado es una recta 3D con 6 parametros;

#ifndef RECTA_2D // si está la definición de que es una recta 2D comentada
    #define MODEL_N_PARAMS_LINE  6 // el modelo de una recta se define con 6 parámetros (las 3 coordenadas de cada uno de los 2 puntos que la forman en el espacio)
    #define I_MODEL_AX 0  // coordenada x de un punto A
    #define I_MODEL_AY 1 // coordenada y de un punto A
    #define I_MODEL_AZ 2 // coordenada z de un punto B
    #define I_MODEL_BX 3  // coordenada x de un punto B
    #define I_MODEL_BY 4 // coordenada y de un punto B
    #define I_MODEL_BZ 5 // coordenada z de un punto B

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
    //
    #define MODEL_N_POINTS_LINE  2


#endif

// --------------------

#ifdef RECTA_2D // si está la definición de que es una recta 2D sin comentar
    #define MODEL_N_PARAMS  4 // el modelo de una recta se define con 6 parámetros (las 3 coordenadas de cada uno de los 2 puntos que la forman en el espacio)
    #define I_MODEL_X 0  // coordenada x de un punto
    #define I_MODEL_Y 1 // coordenada y de un punto
    #define I_MODEL_M 2  // pendiente de la recta

    // con la relación :
    // A = (Ax,Ay)
    // B = (Bx,By)
    // m = (Bx-Ay)/(Bx-Ax) -> pendiente de la recta

    // Ecuación punto-pendiente:
    // (y-Ay) = m*(x-Ax)
    // Ecuación ordinaria:
    // y = m*(x-Ax)+Ay -> y = m*x-Ax*x+Ay
    // Ecuación general:
    // m*x-y+(Ay-m*Ax) = 0

    #define MODEL_N_POINTS  4
#endif


class FastRANSAC_FindLine : public MyRansac<MyPoint3D>
{
private:
    QVector<MyPoint3D> candidate_points;
    double best_model_avgx;
public:
    FastRANSAC_FindLine(int i_max_points);
    virtual ~FastRANSAC_FindLine();
    void AddCandidatePoint(double x, double y,double z);
    void AddCandidatePoint(QVector3Dd p);
    void AddImagePoints(QList<QVector3Dd> points);
    bool ReadFromFile(QString filename);

    bool Run(double max_err_inlier,int i_n_max_iterations,int i_n_min_inliers);
protected:
    virtual double ErrFun(const MyPoint3D &point,const double* modelParamsPtr) override;
    virtual bool FitModel(const QVector<int>& point_indexes) override;
    virtual QVector<int>  SelectRandomOverloaded() override;
private:
     inline static double GetDistance(double ptx, double pty, double ptz, double ax, double ay, double az, double bx, double by, double bz);
public:
    double GetFirstpointX() const { return best_model[I_MODEL_AX]; }
    double GetFirstpointY() const { return best_model[I_MODEL_AY]; }
    double GetFirstpointZ() const { return best_model[I_MODEL_AZ]; }
    double GetSecondpointX() const { return best_model[I_MODEL_BX]; }
    double GetSecondpointY() const { return best_model[I_MODEL_BY]; }
    double GetSecondpointZ() const { return best_model[I_MODEL_BZ]; }
    int Get_nmodelparams() const { return n_model_params;}
    const QVector<MyPoint3D>& GetInliers() const { return inliers; }
    const QVector<MyPoint3D>& GetCandidatePoints() const {  return candidate_points; }
    double GetStd() const;
};

class FastRANSAC_FindLineMultiThread
{
private:
    QVector<FastRANSAC_FindLine*> thread;
    int i_best_thread;
public:
    FastRANSAC_FindLineMultiThread(int i_max_points,int i_nThreads);
    virtual ~FastRANSAC_FindLineMultiThread();
    void AddCandidatePoint(double x, double y,double z);
    bool ReadFile(QString filename);

    bool Run(double max_err_inlier,int i_n_max_iterations,int i_n_min_inliers);
    const QVector<MyPoint3D>& GetAllPoints() const { return thread[0]->GetCandidatePoints(); }
public:
    double GetFirstpointX() const { return thread[i_best_thread]->GetFirstpointX(); }
    double GetFirstpointY() const { return thread[i_best_thread]->GetFirstpointY(); }
    double GetFirstpointZ() const { return thread[i_best_thread]->GetFirstpointZ(); }
    double GetSecondpointX() const { return thread[i_best_thread]->GetSecondpointX(); }
    double GetSecondpointY() const { return thread[i_best_thread]->GetSecondpointY(); }
    double GetSecondpointZ() const { return thread[i_best_thread]->GetSecondpointZ(); }
    int Get_nmodelparams() const {return thread[0]->Get_nmodelparams();}
    const QVector<MyPoint3D>& GetInliers() const { return thread[i_best_thread]->GetInliers(); }
    double GetStd() const { return thread[i_best_thread]->GetStd(); }
};


    #endif // RANSACLINE_H
