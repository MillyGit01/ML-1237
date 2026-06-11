#include "PolyFit.h"
#include "algor_svd.h"
#include "polyfitqr.h"

PolyFit::PolyFit(int poly_deg,int reserve)
{
    deg=poly_deg;
    pol.resize(deg+1);
    x.reserve(reserve);
    y.reserve(reserve);
}

void PolyFit::Clear()
{
    x.clear();
    y.clear();
}

void PolyFit::Append(float new_x, float new_y)
{
    x.append(new_x);
    y.append(new_y);
}

bool PolyFit::Calculate()
{
    if (deg > 4) { //para polinomios de alto grado usamos descomposición QR
        std::vector<realValueNrUtil> puntosX(x.begin(),x.end());
        std::vector<realValueNrUtil> puntosY(y.begin(),y.end());
        std::vector<realValueNrUtil> coefPolinomio = mathalgo::polyfitQR(puntosX, puntosY, deg);
        for (uint i = 0; i < coefPolinomio.size(); i++) {
            pol.data()[uint(deg)-i] = coefPolinomio[i];
        }
    } else { //para polinomios sencillos usamos SVD
        ::PolyFit(x.data(),y.data(),x.count(),deg,pol.data());
    }

    return true;
}

double PolyFit::CenterX()
{
    if (deg==2)
        return -pol[1]/(2*pol[0]);
    else
        return -1000.0;
}

double PolyFit::PolyVal(float x)
{
    double y;
    y=0;
    for(int k=0; k <=deg; k++)
    {
        y=y*x+pol[k];
    }
    return y;
}

void PolyFit::PolyVal(QVector<double>* pt_y)
{
    pt_y->resize(x.size());
    ::PolyVal(x.data(),x.count(),pt_y->data(),deg,pol.data());
}

void PolyFit::MoveUpDown(double offset)
{
    pol.last()+=offset;
}

