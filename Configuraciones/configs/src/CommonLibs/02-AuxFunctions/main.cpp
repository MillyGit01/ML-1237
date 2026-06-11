#include "MathUtil.h"
#include "SavGolayFilter.h"
int main(int argc,char* argv[])
{
    float data[]={1,2,3,4,5,6,7};
    float results[7];

    {
        Matrix<int> m(2,3);
        m[0][0]=1;          m[0][1]=2;              m[0][2]=3;
        m[1][0]=4;          m[1][1]=5;              m[1][2]=6;
        Matrix<int> mt=m.Transposed();
        Matrix<int> mp=m*mt;

        mp.Print(stdout);
    }
/*
    matrizStr sg=SavGolayGetMatrix(7,2);
    EscribeMatriz(sg);

    SavGolayRunFilter(data,results,7,sg);
*/

    SavGolayFilter<double> f(7,2);
    f.Run(data,results,7);
    return 0;
}
