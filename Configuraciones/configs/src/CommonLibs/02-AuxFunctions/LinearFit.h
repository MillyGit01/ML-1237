#ifndef LINEARFIT_H
#define LINEARFIT_H

#include <stdlib.h>


class LinearFit
{
private:
    double sumX,sumX2,sumXY,sumY;
    double a,b;
    int n;
    bool is_valid_a,is_valid_b;
public:
    LinearFit();
    void Clear();
    void AddPoint(double x,double y);
    void RemovePoint(double x,double y);
    double GetA(bool* is_valid=NULL);
    double GetB(bool* is_valid=NULL);
    int Count() const { return n; }
};

#endif // LINEARFIT_H
