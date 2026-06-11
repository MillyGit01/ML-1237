#ifndef DSI_AUX_H
#define DSI_AUX_H

#define ESPACIO " "
#define PUNTO ". "
#define COMA    ", "
#define COMILLAS_INICIO " '"
#define COMILLAS_FIN    "' "
#define IGUAL           "="
#define DOSPTOS         ": "
#define DOSPTOS_COMILLAS_INICIO ": '"
#define PARENTESIS_INICIO " ("
#define PARENTESIS_FIN    ") "
#define SALTO_LINEA "\n"

#define STRING_DATETIMEFORMAT "yyyy-MM-dd_hh:mm:ss"
#define STRING_DATEFORMAT "yyyy-MM-dd"
#define STRING_TIMEFORMAT "hh:mm:ss"

#include <QVector2D>
#include <QVector3D>
#include <QVector4D>
#include <QString>
#include <QObject>
#include <math.h>

#define PI 3.14159265358979323846

#define TR(a) QObject::tr(a)
QString PrintVector2D(QVector2D point);
QVector2D ParseVector2D(QString);
QString PrintVector3D(QVector3D point);
QVector3D ParseVector(QString);
QString PrintVector4D(QVector4D point);
QVector4D ParseVector4D(QString);
void SavePoints2File(QList<QVector3D> const &points, QString filename, bool append = false);
void SaveValues2File(const QList<double> &values, QString filename, bool append);

QColor ColorStyleString2QColor(const QString& styleString,bool useInteger,bool* isOk=nullptr);
QString QColor2ColorStyleString(const QColor& color,bool useInteger,bool* isOk=nullptr);


#define DISTANCE2POINT(x0, x1, y0, y1) (sqrt((x1-x0)*(x1-x0)+(y1-y0)*(y1-y0)))

#define RAD2DEGREE(a) (a*180.0/PI)
#define DEGREE2RAD(a) (a*PI/180.0)
#endif // DSI_AUX_H
