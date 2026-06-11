#ifndef CONVERSIONS_H
#define CONVERSIONS_H

#include <QRect>
#include <QString>
#include <QVector>
#include <QTextStream>

QString QRectToString(const QRect& r)
{
    return QString().sprintf("[%d %d %d %d]",r.left(),r.top(),r.width(),r.height());
}

template<typename T> QVector<T> StringToVector(const QString& str)
{
    QString valueStr=str.trimmed();

    if (! valueStr.startsWith('[') || !valueStr.endsWith(']'))
        return QVector<T>();

    valueStr=valueStr.mid(1,valueStr.length()-2);
    valueStr.replace(',',' ');
    QTextStream stream(&valueStr);

    T v;
    QVector<T> vec;
    while (stream.status()==QTextStream::Ok)
    {
        stream >> v;
        if (stream.status()==QTextStream::Ok)
            vec.append(v);
    }
    return vec;
}

#endif // CONVERSIONS_H

