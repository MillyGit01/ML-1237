#ifndef POLYFIT_H
#define POLYFIT_H

#include <QVector>
#include "Nrutil.h"

class PolyFit
{
private:
    QVector<realValueNrUtil> x,y;
    QVector<realValueNrUtil> pol;
private:
    int deg;
public:
    PolyFit(int poly_deg,int reserve=10000);
    void Clear();
    void Append(float new_x, float new_y);
    bool Calculate();
    double CenterX();
    double PolyVal(float x);
    void PolyVal(QVector<double> *pt_y);
    void MoveUpDown(double offset);

    const QVector<realValueNrUtil>& GetX() { return x; }
    const QVector<realValueNrUtil>& GetY() { return y; }

    const QVector<realValueNrUtil>& GetPol() {return pol;}
};

#endif // POLYFIT_H
