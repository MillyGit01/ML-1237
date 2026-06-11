#ifndef QMYMUTEX_H
#define QMYMUTEX_H

#include <QMutex>
#include <QString>

class QMyMutex
{
private:
    QMutex m;
    int count_locked;
    bool with_debug;
    QString name;
public:
    QMyMutex(bool i_with_debug,const QString& i_name=QString());
    void lock();
    void unlock();
    bool tryLock(int timeout=0);
};

#endif // QMYMUTEX_H
