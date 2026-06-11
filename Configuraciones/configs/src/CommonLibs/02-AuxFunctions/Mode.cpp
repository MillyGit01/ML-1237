#include "Mode.h"
#include <math.h>

Mode::Mode(double i_eps, int i_max_data)
{
    eps=i_eps;
    Clear();
    count.reserve(i_max_data);
    data.reserve(i_max_data);
}

void Mode::Clear()
{
    count.clear();
    data.clear();
    is_valid=false;
    mode=0;
}

void Mode::Append(double new_data)
{
    is_valid=false;
    int nData = data.count();
    for (int i=0;i<nData;i++)
    {
        if (fabs(new_data-data[i])<=eps)
        {
            count[i]++;
            return;
        }
    }
    data << new_data;
    count << 1;
}

double Mode::GetMode(bool *ok)
{
    if (!is_valid)
    {
        if (data.count()<=0)
            is_valid=false;
        else
        {
            int n_max=0;
            int nData = data.count();
            for (int i=0;i<nData;i++)
            {
                if (count[i]>=n_max)
                {
                    n_max=count[i];
                    mode=data[i];
                }
            }
            is_valid=true;
        }
    }

    if (ok)
        *ok=is_valid;
    return mode;
}
