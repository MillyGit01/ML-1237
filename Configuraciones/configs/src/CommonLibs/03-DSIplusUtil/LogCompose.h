#ifndef LOGCOMPOSE_H
#define LOGCOMPOSE_H
#include "logmanager.h"
#include "AuxFn.h"
#include <QVariant>

class LogCompose
{
    public:
            static QString compose(QVariantList list, bool writeLog = true, char level = LogManager::log_log1)
            {
                QString line;
                for (QVariantList::iterator v = list.begin(); v != list.end(); v++)
                {
                    QString text;
                    switch(v->type())
                    {
                    case QVariant::Vector3D:
                    {
                        QVector3D point = v->value<QVector3D>();
                        text = QString("[%1 %2 %3]").arg(double(point.x())).arg(double(point.y())).arg(double(point.z()));
                    }
                        break;
                    default:
                        text = v->toString();
                    }
                    line.append(text);
                }
                if(writeLog)
                    LogManager::factoryLogManager()->EscribirTexto(line.toStdString(),level,true);
                return line;
            }
};

#define DSI_LOG_1(__LOG__) LogCompose::compose(QVariantList() << __LOG__, true)
#define DSI_LOG_2(__LOG__) LogCompose::compose(QVariantList() << __LOG__, true,LogManager::log_log2)
#define DSI_LOG_3(__LOG__) LogCompose::compose(QVariantList() << __LOG__, true,LogManager::log_log3)
#define DSI_LOG_4(__LOG__) LogCompose::compose(QVariantList() << __LOG__, true,LogManager::log_log4)
#define DSI_LOG_5(__LOG__) LogCompose::compose(QVariantList() << __LOG__, true,LogManager::log_log5)
#define DSI_LOG_WARNING(__LOG__) LogCompose::compose(QVariantList() << __LOG__, true,LogManager::log_warning)
#define DSI_LOG_ERROR(__LOG__) LogCompose::compose(QVariantList() << __LOG__, true,LogManager::log_error)
#define DSI_LOG_EMPTY(__LOG__) LogCompose::compose(QVariantList() << __LOG__, true,LogManager::log_nada)
#define DSI_LOG_DEBUG(__LOG__) LogCompose::compose(QVariantList() << "(Line "<< __LINE__ << " at file " << __FILE__ << " [" << __PRETTY_FUNCTION__ << "]): " << __LOG__, true,LogManager::log_warning)

#define DSI_LOG_1_IF(__COND__,__LOG__) if(__COND__) DSI_LOG_1(__LOG__)
#define DSI_LOG_2_IF(__COND__,__LOG__) if(__COND__) DSI_LOG_2(__LOG__)
#define DSI_LOG_3_IF(__COND__,__LOG__) if(__COND__) DSI_LOG_3(__LOG__)
#define DSI_LOG_4_IF(__COND__,__LOG__) if(__COND__) DSI_LOG_4(__LOG__)
#define DSI_LOG_5_IF(__COND__,__LOG__) if(__COND__) DSI_LOG_5(__LOG__)
#define DSI_LOG_WARNING_IF(__COND__,__LOG__) if(__COND__)  DSI_LOG_WARNING(__LOG__)
#define DSI_LOG_ERROR_IF(__COND__,__LOG__) if(__COND__) DSI_LOG_ERROR(__LOG__)
#define DSI_LOG_EMPTY_IF(__COND__,__LOG__) if(__COND__) DSI_LOG_EMPTY(__LOG__)

#define DSI_LOG_1_IF_ELSE(__COND__,__LOGIF__,__LOGELSE__)       if(__COND__)    {   DSI_LOG_1(__LOGIF__);   }   else    {   DSI_LOG_1(__LOGELSE__);  }
#define DSI_LOG_2_IF_ELSE(__COND__,__LOGIF__,__LOGELSE__)       if(__COND__)    {   DSI_LOG_2(__LOGIF__);   }   else    {   DSI_LOG_2(__LOGELSE__);  }
#define DSI_LOG_3_IF_ELSE(__COND__,__LOGIF__,__LOGELSE__)       if(__COND__)    {   DSI_LOG_3(__LOGIF__);   }   else    {   DSI_LOG_3(__LOGELSE__);  }
#define DSI_LOG_4_IF_ELSE(__COND__,__LOGIF__,__LOGELSE__)       if(__COND__)    {   DSI_LOG_4(__LOGIF__);   }   else    {   DSI_LOG_4(__LOGELSE__);  }
#define DSI_LOG_5_IF_ELSE(__COND__,__LOGIF__,__LOGELSE__)       if(__COND__)    {   DSI_LOG_5(__LOGIF__);   }   else    {    DSI_LOG_5(__LOGELSE__); }
#define DSI_LOG_WARNING_IF_ELSE(__COND__,__LOGIF__,__LOGELSE__) if(__COND__)    {   DSI_LOG_WARNING(__LOGIF__); }   else    {   DSI_LOG_WARNING(__LOGELSE__);    }
#define DSI_LOG_ERROR_IF_ELSE(__COND__,__LOGIF__,__LOGELSE__)   if(__COND__)    {   DSI_LOG_ERROR(__LOGIF__);   }   else    {   DSI_LOG_ERROR(__LOGELSE__);  }
#define DSI_LOG_EMPTY_IF_ELSE(__COND__,__LOGIF__,__LOGELSE__)   if(__COND__)    {   DSI_LOG_EMPTY(__LOGIF__);   }   else    {   DSI_LOG_EMPTY(__LOGELSE__);  }


#endif // LOGCOMPOSE_H
