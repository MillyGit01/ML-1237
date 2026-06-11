/********************************************************************
============================================================================
 Name        :
 Author      : jorge (DSI+)
 Version     : 1.0
 Date        : 11/1/2015
 Copyright   : 2015 DSI+
 WEB         : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2015, DSI+

All rights reserved.

Redistribution and use in source and/or binary forms, with or without
modification, are NOT permitted without specific prior written permission.

Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

Neither the name of DSI+ nor the names of its contributors
may be used to endorse or promote products derived from this
software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

********************************************************************/

#include "AuxFn.h"
#include <QFile>
#include <logmanager.h>


/**
 * @brief PrintVector2D Genera una cadena QString con las coordenadas de un punto 2D de la forma (x, y)
 * @param point
 * @return
 */
QString PrintVector2D(QVector2D point)
{
    return PARENTESIS_INICIO+QString::number(point.x())+COMA+QString::number(point.y())+PARENTESIS_FIN;
}

/**
 * @brief PrintVector3D Genera una cadena QString con las coordenadas de un punto 3D de la forma (x, y, z)
 * @param point
 * @return
 */
QString PrintVector3D(QVector3D point)
{
    return PARENTESIS_INICIO+QString::number(point.x())+COMA+QString::number(point.y())+COMA+QString::number(point.z())+PARENTESIS_FIN;
}

/**
 * @brief PrintVector3D Genera una cadena QString con las coordenadas de un punto 3D de la forma (x, y, z)
 * @param point
 * @return
 */
QString PrintVector4D(QVector4D point)
{
    return PARENTESIS_INICIO+QString::number(point.x())+COMA+QString::number(point.y())+COMA+QString::number(point.z())+COMA+QString::number(point.w())+PARENTESIS_FIN;
}

/**
 * @brief SavePoints2File Guarda en el archivo la lista de puntos en 3 columnas, XYZ, para poder abrir con Matlab u Octave.
 * @param points
 * @param filename
 * @param append Si es verdadero el archivo se abre para añadir datos al final, si es falso el archivo se abre para escritura y se reescribe si ya existiera.
 */
void SavePoints2File(const QList<QVector3D> &points, QString filename, bool append)
{
    QFile fid(filename);
    QFile::OpenModeFlag flags = (append)?QFile::Append:QFile::WriteOnly;
    if(!fid.open(flags))
    {
        LogManager::factoryLogManager()->EscribirTexto((TR("Opening file")+DOSPTOS_COMILLAS_INICIO+filename+COMILLAS_FIN).toStdString(), LogManager::log_warning, true);
        return;
    }
    QString linea("%1 %2 %3\n");
    for(QVector3D pto : points)
        fid.write(linea.arg(pto.x()).arg(pto.y()).arg(pto.z()).toLatin1());
    fid.close();
}


void SaveValues2File(const QList<double> &values, QString filename, bool append)
{
    QFile fid(filename);
    QFile::OpenModeFlag flags = (append)?QFile::Append:QFile::WriteOnly;
    if(!fid.open(flags))
    {
        LogManager::factoryLogManager()->EscribirTexto((TR("Opening file")+DOSPTOS_COMILLAS_INICIO+filename+COMILLAS_FIN).toStdString(), LogManager::log_warning, true);
        return;
    }
    for(double value : values)
        fid.write(QString::number(value).append("\n").toLatin1());
    fid.close();
}

QVector2D ParseVector2D(QString str)
{
    str = str.remove("(").remove(")").remove("[").remove("]").remove("{").remove("}");
    QStringList campos = str.split(",");
    QVector2D vector;
    if(campos.length() > 0)
        vector.setX(campos.at(0).toDouble());
    if(campos.length() > 1)
        vector.setY(campos.at(1).toDouble());
    return vector;
}


QVector3D ParseVector(QString str)
{
    str = str.remove("(").remove(")").remove("[").remove("]").remove("{").remove("}");
    QStringList campos = str.split(",");
    QVector3D vector;
    if(campos.length() > 0)
        vector.setX(campos.at(0).toDouble());
    if(campos.length() > 1)
        vector.setY(campos.at(1).toDouble());
    if(campos.length() > 2)
        vector.setZ(campos.at(2).toDouble());
    return vector;
}

QVector4D ParseVector4D(QString str)
{
    str = str.remove("(").remove(")").remove("[").remove("]").remove("{").remove("}");
    QStringList campos = str.split(",");
    QVector4D vector;
    if(campos.length() > 0)
        vector.setX(campos.at(0).toDouble());
    if(campos.length() > 1)
        vector.setY(campos.at(1).toDouble());
    if(campos.length() > 2)
        vector.setZ(campos.at(2).toDouble());
    if(campos.length() > 3)
        vector.setW(campos.at(3).toDouble());
    return vector;
}

QColor ColorStyleString2QColor(const QString &styleString,bool useInteger,bool* isOk)
{
	int found=styleString.indexOf("rgb",0,Qt::CaseInsensitive);
	if (found==0)
	{
		QString colors=styleString.mid(found+strlen("rgb")).section("(",1,1).section(")",0,0).replace(","," ");
		if (useInteger)
		{
			int r,g,b;
			if (sscanf(colors.toLatin1().constData(),"%d%d%d",&r,&g,&b)==3)
			{
				if (isOk!=nullptr)
					*isOk=true;
				return QColor(r,g,b);
			}
		}
		else
		{
			float r,g,b;
			if (sscanf(colors.toLatin1().constData(),"%f%f%f",&r,&g,&b)==3)
			{
				if (isOk!=nullptr)
					*isOk=true;
				return QColor::fromRgbF(r,g,b);
			}
		}
	}
	if (isOk!=nullptr)
		*isOk=false;
	return QColor();
}

QString QColor2ColorStyleString(const QColor &c,bool useInteger,bool* isOk)
{
	if (isOk!=nullptr)
		*isOk=c.isValid();
	if (useInteger)
		return QString("rgb(%1,%2,%3)").arg(c.red()).arg(c.green()).arg(c.blue());
	else
		return QString("rgb(%1,%2,%3)").arg(c.redF()).arg(c.greenF()).arg(c.blueF());
}
