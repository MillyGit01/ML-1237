#ifndef DPICOMMON_GLOBAL_H
#define DPICOMMON_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(DPICOMMON_LIBRARY)
#  define DPICOMMON_EXPORT Q_DECL_EXPORT
#else
#  define DPICOMMON_EXPORT Q_DECL_IMPORT
#endif

#endif // DPICOMMON_GLOBAL_H
