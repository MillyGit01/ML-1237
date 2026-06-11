#ifndef QCIRCULARVECTOR_H
#define QCIRCULARVECTOR_H

#include <QVector>

template <class T>
class QCircularVector
{
private:
    int start_point;
    int direction;
    QVector<T> data;
public:
    QCircularVector() { start_point=0; direction=1; }
    QCircularVector(const QCircularVector& other) : start_point(other.start_point),direction(other.direction),data(other.data) { }  // NACHO MODIF 2016/04/01
    bool SetStartPoint(int i_point)
    {
        if (i_point>=0 && i_point< data.count())
        {
            start_point=i_point;
            return true;
        }
        return false;
    }
    bool SetDirection(int i_dir)
    {
        direction=(i_dir>0) ? 1 : -1;
        return true;
    }
    bool MoveRelStartPoint(int shift)
    {
        start_point+=shift*direction;
        if (start_point<0)
            start_point+=data.count();
        if (start_point>=data.count())
            start_point-=data.count();
        return true;
    }

    inline const T& operator[](int i) const
    {
        return at(i);
    }
    inline const T &at(int i) const
    {
        int pos=(i*direction+8*data.count()+start_point)%data.count();
        return data.at(pos);
    }
    inline T &operator[](int i)
    {
        int pos=(i*direction+8*data.count()+start_point)%data.count();
        return data[pos];
    }
    inline void append(const T& value)
    {
        data.append(value);
    }
    inline void clear()
    {
        data.clear();
        start_point=0;
        direction=1;
    }
    inline void reserve(int size)
    {
        data.reserve(size);
    }
    inline int size() const
    {
        return data.size();
    }

    QVector<T> Ordered() const
    {
        QVector<T> ordered(data.size());
        for (int i=0;i<data.size();i++)
            ordered[i]=at(i);
        return ordered;
    }
    QVector<T> SubVectorCentered(int i_center,int from,int to) const
    {
        QVector<T> subv(to-from+1);
        for (int i=i_center+from,j=0;i<=i_center+to;i++,j++)
            subv[j]=at(i);
        return subv;
    }

    QVector<T> SubVectorCentered(int i_center,int half_length) const
    {
        return SubVectorCentered(i_center,-half_length,half_length);
    }
};

#endif // QCIRCULARVECTOR_H
