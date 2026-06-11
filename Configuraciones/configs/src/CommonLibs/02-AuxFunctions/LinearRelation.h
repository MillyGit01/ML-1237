#ifndef LINEARRELATION_H
#define LINEARRELATION_H


class LinearRelation
{
private:
    double a,inv_a,b;
public:
    LinearRelation();

    void Set(double i_a,double i_b) { a =i_a; b=i_b; inv_a=1.0/a; }
    inline double CalcForward(double x) { return a*x+b; }
    inline double CalcReverse(double y) { return (y-b)*inv_a; }
    void ShiftY(double inc_b) { b+=inc_b; }
};

#endif // LINEARRELATION_H
