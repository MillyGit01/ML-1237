#ifndef LOGANDERRORMANAGER_H
#define LOGANDERRORMANAGER_H

#include <QMessageLogContext>
#include <QObject>

class LogAndErrorManager
{
public:
    LogAndErrorManager();
private:
    static void ManagerCallbackFn(QtMsgType type, const QMessageLogContext &context, const QString &msg);
};

#endif // LOGANDERRORMANAGER_H
