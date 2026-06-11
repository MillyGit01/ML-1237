#include "ReadWriteMatXml.h"

#include <QStringList>
#include <QTextStream>
#include <QDebug>

cv::Mat ReadMatTag(const QString& mcontents,const QString& mtype,bool accept_dot_com)
{
    int type=0;
    if (mtype.startsWith("8U"))
        type=CV_8U;
    else if (mtype.startsWith("8S"))
        type=CV_8S;
    else if (mtype.startsWith("16U"))
        type=CV_16U;
    else if (mtype.startsWith("16S"))
        type=CV_16S;
    else if (mtype.startsWith("32S"))
        type=CV_32S;
    else if (mtype.startsWith("32F"))
        type=CV_32F;
    else if (mtype.startsWith("64F"))
        type=CV_64F;
    else
    {
        qDebug() << "Type undefined for " << mtype;
        return cv::Mat();
    }

    int nChann=mtype.section("C",1,1).section(",",0,0).toInt();
    int cols=mtype.section("W=",1,1).section("x",0,0).trimmed().toInt();
    int rows=mtype.section("H=",1,1).trimmed().toInt();

    QString mcontents_accepts_dot_com=mcontents;
    if (accept_dot_com)
        mcontents_accepts_dot_com.replace(';','\n');
    QStringList rows_text=mcontents_accepts_dot_com.split("\n");
    if (rows_text.first().startsWith('['))
        rows_text.first().remove(0,1);
    else
        return cv::Mat();
    if (rows_text.last().endsWith(']'))
        rows_text.last()[rows_text.last().size()-1]=';';
    else
        return cv::Mat();

    cv::Mat m(rows,cols,type | ((nChann-1) << CV_CN_SHIFT));
    for (int i_row=0;i_row<rows;i_row++)
    {
        QTextStream str(&rows_text[i_row]);
        uchar* ptr=m.ptr(i_row);
        double v;
        char c;
        for (int i_col=0;i_col<cols*nChann;i_col++)
        {
            str >> v >> c;
            switch (type)
            {
            case CV_8U:
                *ptr=(uchar) v;
                ptr++;
                break;
            case CV_8S:
                *((char*) ptr)=(char) v;
                ptr++;
                break;
            case CV_16U:
                *((ushort*)ptr)=(ushort) v;
                ptr+=2;
                break;
            case CV_16S:
                *((short*)ptr)=(short) v;
                ptr+=2;
                break;
            case CV_32S:
                *((int*)ptr)=(int) v;
                ptr+=4;
                break;
            case CV_32F:
                *((float*)ptr)=(float) v;
                ptr+=4;
                break;
            case CV_64F:
                *((double*)ptr)=(double) v;
                ptr+=8;
                break;
            default:
                qDebug() << "Invalid type";
            }
            if (c!=',' && c!=';')
                qDebug() << "INVALID c=" << c;
        }
    }
    return m;
}
