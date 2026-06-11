#ifndef PLANEFIT_H
#define PLANEFIT_H

#include <QVector>
#include "Nrutil.h"

class PlaneFit
{
private:
    QVector<realValueNrUtil> x,y,z;
    realValueNrUtil abcd[4];
    realValueNrUtil centroid[3];
    realValueNrUtil normal[3];
    realValueNrUtil err;
public:
    PlaneFit(int reserve=10000);
    void Clear();
    void Append(const realValueNrUtil* ptXYZ);
    int PointsCount() const { return x.count(); }
    bool Calculate();
    void DebugPoints();

    const double* GetNormalPtr() const { return normal; }
    const double* GetCentroidPtr() const { return centroid; }
    double GetErr() const { return err; }
} ;
#endif // PLANEFIT_H
