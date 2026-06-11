#include "QMyMutex.h"

#include "logmanager.h"

QMyMutex::QMyMutex(bool i_with_debug,const QString& i_name) : count_locked(0)
{
    with_debug=i_with_debug;
    name=i_name;
}

void QMyMutex::lock()
{
    if (with_debug)
    {
        bool r=false;

        while (1)
        {
            r=tryLock(1000);
            if (r)
                break;
            LogManager::factoryLogManager()->EscribirTexto(("Trying to obtain lock() on "+name).toStdString(), LogManager::log_error, true);

        }
    }
    else
    {
        m.lock();
       count_locked++;
    }
    if (count_locked!=1)
    {
        LogManager::factoryLogManager()->EscribirTexto("Mutex::lock() count invalid", LogManager::log_error, true);
    }
}

void QMyMutex::unlock()
{
    if (count_locked!=1)
    {
//        LogManager::factoryLogManager()->EscribirTexto("Mutex::unlock() count invalid", LogManager::log_error, true);
        return;
    }
    count_locked--;
    m.unlock();
}

bool QMyMutex::tryLock(int timeout)
{
    bool r=m.tryLock(timeout);
    if (r)
        count_locked++;
    return r;
}
