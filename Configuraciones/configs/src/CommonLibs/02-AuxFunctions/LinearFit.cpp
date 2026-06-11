#include "LinearFit.h"

LinearFit::LinearFit()
{
    Clear();
}

void LinearFit::Clear()
{
    n=0;
    sumX=sumX2=sumXY=sumY=0;
    is_valid_a=is_valid_b=false;
}

void LinearFit::AddPoint(double x, double y)
{
    sumX+=x;
    sumY+=y;
    sumX2+=x*x;
    sumXY+=x*y;
    n++;
    is_valid_a=is_valid_b=false;
}

void LinearFit::RemovePoint(double x, double y)
{
    sumX-=x;
    sumY-=y;
    sumX2-=x*x;
    sumXY-=x*y;
    n--;
    is_valid_a=is_valid_b=false;
}

double LinearFit::GetA(bool *is_valid)
{
    double ok=is_valid_a;
    if (! is_valid_a)
    {
        if (n<2)
        {
            a=0;
            ok=false;
        }
        else
        {
            a=(n*sumXY-sumX*sumY)/(n*sumX2-sumX*sumX);
            ok=true;
        }
        is_valid_a=ok;
    }
    if (is_valid!=NULL)
        *is_valid=ok;
    return a;
}

double LinearFit::GetB(bool *is_valid)
{
    double ok=is_valid_b;
    if (! is_valid_b)
    {
        if (n<2)
        {
            b=0;
            ok=false;
        }
        else
        {
            b=(sumY-GetA()*sumX)/n;
            ok=true;
        }
        is_valid_b=ok;
    }
    if (is_valid!=NULL)
        *is_valid=ok;
    return b;
}

