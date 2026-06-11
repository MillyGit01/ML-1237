#ifndef GRIDDATA1D_H
#define GRIDDATA1D_H

#include <QVector>

template <class T>
class GridData1D
{
public:
    static bool Calculate(const QVector<T>& x_values,const QVector<T>& y_values,const QVector<T>& x_grid_pos,QVector<T>* y_grid_values)
    {
        int i_val;
        int i_grid;
        y_grid_values->resize(x_grid_pos.count());

        if (x_values.count() != y_values.count())
            return false;

        const T* x_val=x_values.constData();
        const T* y_val=y_values.constData();
        int n_val=x_values.count();
        const T* x_grid=x_grid_pos.constData();
        T* y_grid=y_grid_values->data();
        int n_grid=x_grid_pos.count();

        bool x_grows=x_values[1]>x_values[0];
        if (x_grows)
        {
            i_val=0;
            for (i_grid=0;i_grid<n_grid;i_grid++)
            {
                if (x_grid[i_grid] < x_val[i_val])
                {
                    y_grid[i_grid]=y_val[i_val];
                    continue;
                }
                while (i_val+1<n_val && x_grid[i_grid] > x_val[i_val+1])
                    i_val++;
                if (i_val+1>=n_val)
                {
                    y_grid[i_grid]=y_val[i_val];
                    continue;
                }
                y_grid[i_grid]=y_val[i_val]+(y_val[i_val+1]-y_val[i_val])/(x_val[i_val+1]-x_val[i_val])*(x_grid[i_grid]-x_val[i_val]);
            }
        }
        else
        {
            i_val=n_val-1;

            for (i_grid=0;i_grid<n_grid;i_grid++)
            {
                if (x_grid[i_grid] < x_val[i_val])
                {
                    y_grid[i_grid]=y_val[i_val];
                    continue;
                }
                while (i_val-1>=0 && x_grid[i_grid] > x_val[i_val-1])
                    i_val--;
                if (i_val-1<0)
                {
                    y_grid[i_grid]=y_val[i_val];
                    continue;
                }
                y_grid[i_grid]=y_val[i_val]+(y_val[i_val-1]-y_val[i_val])/(x_val[i_val-1]-x_val[i_val])*(x_grid[i_grid]-x_val[i_val]);
            }

        }
        return true;


    }
};

#endif // GRIDDATA1D_H
