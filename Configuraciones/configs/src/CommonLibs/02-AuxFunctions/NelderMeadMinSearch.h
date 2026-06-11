#ifndef NELDERMEADMINSEARCH_H
#define NELDERMEADMINSEARCH_H

void NelderMeadMin ( double fn ( const double xValue[],void* auxParams ),
                     int n, const double xStart[],void* auxParams,
                     double xMin[],
                     double *ynewlo, double reqmin, double step[], int konvge, int kcount,
                     int *icount, int *numres, int *ifault );
// From http://people.sc.fsu.edu/~jburkardt/cpp_src/asa047/asa047.html


#endif // NELDERMEADMINSEARCH_H
