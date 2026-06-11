#include "LogAndErrorManager.h"
#include <stdio.h>

LogAndErrorManager::LogAndErrorManager()
{
    qInstallMessageHandler(ManagerCallbackFn);
}

void LogAndErrorManager::ManagerCallbackFn(QtMsgType type,
                     const QMessageLogContext &context,
                     const QString &msg)
 {
     //in this function, you can write the message to any stream!
     switch (type) {
     case QtDebugMsg:
     {

         fprintf(stdout,"%s\r\n", msg.toLatin1().constData());

         //         int  total,used,avail;
         //         GetMemoryUsageMb(&avail,&used,&total);
         //         fprintf(stderr,"###### MEMORY USAGE (Mb): Avail = %d, Total = %d, Used = %d\r\n",avail,total,used);
         //         text.sprintf("###### MEMORY USAGE (Mb): Avail = %d, Total = %d, Used = %d\r\n",avail,total,used);
         //         BSR_AdvanceStatus::Log(false,text);
         break;
     }
     case QtWarningMsg:
         fprintf(stderr, "Warning at %s,%s,%d:\r\n %s\r\n", context.file,context.function,context.line,
                 msg.toLatin1().constData());
         break;
     case QtCriticalMsg:
         fprintf(stderr, "Critical: %s\r\n", msg.toLatin1().constData());
         break;
     case QtFatalMsg:
         fprintf(stderr, "Fatal: %s\r\n", msg.toLatin1().constData());
         abort();
     }

 }

