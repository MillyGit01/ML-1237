#ifndef MODE_H
#define MODE_H

#include <QVector>

class Mode
{
private:
    QVector<double> data;
    QVector<int> count;
    bool is_valid;
    double eps,mode;
public:
    Mode(double i_eps=1.0e-4,int i_max_data=1000);
    void Clear();
    void Append(double new_data);
    double GetMode(bool* ok);
    double GetMode() const { return mode; }
};

#endif // MODE_H
