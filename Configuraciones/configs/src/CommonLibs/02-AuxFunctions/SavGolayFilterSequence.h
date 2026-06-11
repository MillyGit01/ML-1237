#ifndef SAVGOLAYFILTERSEQUENCE_H
#define SAVGOLAYFILTERSEQUENCE_H

#include "SavGolayFilter.h"
#include <QVector>

template <class T>
class SavGolayFilterSequence : public SavGolayFilter<T>
{
private:
    int seqLength,filtLength;
    QVector<T> origData;
    QVector<T> filteredData;
public:
    SavGolayFilterSequence(int i_seqLength,int i_filtLength,int filtDeg) : SavGolayFilter<T>(i_filtLength,filtDeg)
    {
        seqLength=i_seqLength;
        filtLength=i_filtLength;
        origData.reserve(seqLength+1);
        filteredData.reserve(seqLength+1);
        Clear();
    }
    void Clear()
    {
        origData.clear();
        filteredData.clear();
    }

    T AddValue(T new_value)
    {
        while (origData.count()>=seqLength || origData.count()>filteredData.count())
            origData.removeFirst();
        if (filteredData.count()>=seqLength)
            filteredData.removeFirst();

        while (origData.count()<filtLength-1)
            origData.append(new_value);
        origData.append(new_value);

        int iLastValue=origData.count()-1,iFirstValue=iLastValue-filtLength;
        if (iFirstValue<0)
        {
            iFirstValue=0;
        }

        T f=SavGolayFilter<T>::LastValue(origData.data()+iFirstValue,iLastValue-iFirstValue+1);
        filteredData.append(f);
        return filteredData.last();
    }

    T GetValue(int index=-1,bool* valid=NULL)
    {
        if (index<0)
            index=filteredData.count()-1;
        if (index>=filteredData.count())
        {
            if (valid)
                *valid=false;
            return 0;
        }
        if (valid)
            *valid=true;
        return filteredData[index];
    }

    void ResizeSequence(int new_seq_size)
    {
        while (new_seq_size<origData.count())
        {
            origData.removeFirst();
            filteredData.removeFirst();
        }
        if (new_seq_size>origData.count())
        {
            origData.reserve(new_seq_size);
            filteredData.reserve(new_seq_size);
        }
    }

    const QVector<T> GetOriginalSequence() const { return origData; }
    const QVector<T> GetFilteredSequence() const { return filteredData; }
};

#endif // SAVGOLAYFILTERSEQUENCE_H

