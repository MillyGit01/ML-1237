#ifndef QMYLIST_H
#define QMYLIST_H

#include <QList>
#include <QDebug>
#include <QString>

//#define DEBUG_CREATE
//#define DEBUG_DELETE
//#define DEBUG_APPEND
//#define DEBUG_CLEAR

template <typename T>
class QMyList : public QList<T>
{
private:
    QString name;
public:
    QMyList(const char* i_name)
    {
        name=i_name;
#ifdef DEBUG_CREATE
        qDebug() << "Created List " << name;
#endif
    }
    ~QMyList()
    {
#ifdef DEBUG_DELETE
        qDebug() << "Removed List " << name << " with " << QList<T>::count() << " elements";
#endif
    }

    void append(const T& value)
    {
        QList<T>::append(value);
#ifdef DEBUG_APPEND
        qDebug() << "List " << name << "now has " << QList<T>::count() << "members";
#endif
    }
    void append(const QMyList<T>& value)
    {
        QList<T>::append(value);

#ifdef DEBUG_APPEND
        qDebug() << "List " << name << "now has " << QList<T>::count() << "members";
#endif
    }

    void clear()
    {
        QList<T>::clear();

#ifdef DEBUG_CLEAR
        qDebug() << "List " << name << " cleared";
#endif
    }
};

#endif // QMYLIST_H
