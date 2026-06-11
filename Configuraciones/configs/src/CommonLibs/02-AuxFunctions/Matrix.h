#ifndef MATRIX_H
#define MATRIX_H

#include <stdio.h>
#include <malloc.h>
#include <string.h>

template <class T>
class Matrix
{
private:
    int rows,cols;
    T* data;
public:
    Matrix(int i_rows=0,int i_cols=0) : rows(i_rows),cols(i_cols),data(NULL)
    {
        if (rows>0 && cols>0)
        {
            data=(T*) malloc(rows*cols*sizeof(T));
        }
    }
    Matrix(const Matrix<T>& m) :   rows(m.rows),cols(m.cols),data(NULL)
    {
        if (rows>0 && cols>0)
        {
            data=(T*) malloc(rows*cols*sizeof(T));
            memcpy(data,m.data,m.rows*m.cols*sizeof(T));
        }
    }

    ~Matrix()
    {
        if (data!=NULL)
            free(data);
    }

    Matrix<T>& operator=(const Matrix<T>& m)
    {
        rows=m.rows;
        cols=m.cols;
        if (data!=NULL)
            free(data);
        data=NULL;
        if (rows>0 && cols>0)
        {
            data=(T*) malloc(rows*cols*sizeof(T));
            memcpy(data,m.data,m.rows*m.cols*sizeof(T));
        }
        return *this;
    }

    int Rows() const { return rows; }
    int Cols() const { return cols; }

    inline T& at(int i_row,int i_col) { return data[i_row*cols+i_col]; }
    inline T* operator[](int i_row) { return data+i_row*cols; }
    inline const T& at(int i_row,int i_col) const { return data[i_row*cols+i_col]; }
    inline const T* operator[](int i_row) const { return data+i_row*cols; }
    Matrix<T> Transposed() const
    {
        Matrix<T> mt(cols,rows);
        int i,j;
        for (i=0;i<rows;i++)
            for (j=0;j<cols;j++)
                mt[j][i]=(*this)[i][j];
        return mt;
    }
    void Print(FILE* dest) const
    {
        int i,j;
        for (i=0;i<rows;i++)
        {
            for (j=0;j<cols;j++)
                fprintf(dest,"%10.4lf  ",(double) at(i,j));
            fprintf(dest,"\n");
        }
    }

    static Matrix<T> CreaVandermonde(int iMin,int iMax,int deg)
    {
        Matrix<T> m(iMax-iMin+1,deg+1);
        int i,j,row;

        for (i=iMin;i<=iMax;i++)
        {
            row=i-iMin;
            m[row][m.cols-1]=1;
            for (j=m.cols-2;j>=0;j--)
                m[row][j]=m[row][j+1]*i;
        }

        return m;
    }

    Matrix<T> Adjunct(int row,int col) const
    {
        Matrix<T> ma(rows-1,cols-1);
        int iOrig,jOrig,iDest,jDest;

        for (iOrig=0,iDest=0;iOrig<rows;iOrig++)
        {
            if (iOrig!=row)
            {
                for (jOrig=0,jDest=0;jOrig<cols;jOrig++)
                {
                    if (jOrig!=col)
                    {
                        ma[iDest][jDest]=(*this)[iOrig][jOrig];
                        jDest++;
                    }
                }
                iDest++;
            }
        }
        return ma;
    }

    T Determinant() const
    {
        int j,mult;
        T det;
        Matrix<T> madj;
        if (rows!=cols)
            return 0.0;

        if (rows==1)
            return *data;

        for (j=0,mult=1,det=0;j<cols;j++,mult=-mult)
        {
            madj=Adjunct(0,j);
            det+=mult*(*this)[0][j]*madj.Determinant();
        }
        return det;
    }

    Matrix<T> Inverted() const
    {
        Matrix<T> madj(rows,cols),maux;
        Matrix<T> mi;
        float uno_det;
        int i,j;
        if (rows!=cols)
            return Matrix<T>(0,0);

        uno_det=1.0F/Determinant();
        for (i=0;i<rows;i++)
            for (j=0;j<cols;j++)
            {
                maux=Adjunct(i,j);
                madj[i][j]=maux.Determinant();
            }
        mi=madj.Transposed();
        for (i=0;i<rows;i++)
            for (j=0;j<cols;j++)
                mi[i][j]*=uno_det;

        return mi;
    }

    Matrix<T> FlipUd() const
    {
        Matrix<T> mf(rows,cols);

        for (int i=0;i<rows;i++)
        {
            memcpy(mf[i],(*this)[rows-i-1],cols*sizeof(T));
        }
        return mf;
    }

    Matrix<T> SubMatrix(int i_row, int e_row, int i_col, int e_col) const
    {
        Matrix<T> subm(e_row-i_row+1,e_col-i_col+1);
        for (int i=0;i<subm.rows;i++)
            for (int j=0;j<subm.cols;j++)
                subm[i][j]=(*this)[i+i_row][j+i_col];
        return subm;
    }

};

template <class T>
Matrix<T> operator *(const Matrix<T>& m1,const Matrix<T>& m2)
{
    if (m1.Cols()!=m2.Rows())
        return Matrix<T>(0,0);
    Matrix<T> mp(m1.Rows(),m2.Cols());

    int i,j,k;
    T suma;

    for (i=0;i<mp.Rows();i++)
        for (j=0;j<mp.Cols();j++)
        {
            for (k=0,suma=0;k<m1.Cols();k++)
                suma+=m1[i][k]*m2[k][j];
            mp[i][j]=suma;
        }
    return mp;
}


#endif // MATRIX_H
