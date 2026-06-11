#include "DpiCommon.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <QElapsedTimer>
#include <15-Camera/ReadWriteMatRaw.h>
#include <03-DSIplusUtil/MathUtil.h>
#include <02-AuxFunctions/MathUtil.h>
#include "Blobs.h"
#include <QFile>
#include <02-AuxFunctions/HampelFilter.h>
#include <02-AuxFunctions/SavGolayFilter.h>
#include "Defines.h"


QPoint DpiCommon::GetSectionFromAtScanCylGross(const cv::Mat in, cv::Mat &out, qreal rmin, qreal rmax, bool clone,int pixelOffset)
{
    QPoint point(-1,-1);

	if(in.empty())
	{
		DSI_LOG_WARNING(TR("%1 - input data empty").arg(Q_FUNC_INFO));
		return point;
	}

    cv::Mat kIn = clone ? in.clone() : in;

	int minc = kIn.cols;

    int maxc = 0;

    double* ptr = kIn.ptr<double>(0);

    qreal maxZ = std::numeric_limits<qreal>::lowest();
    qreal maxR = std::numeric_limits<qreal>::lowest();
    qreal minZ = std::numeric_limits<qreal>::max();
    qreal minR = std::numeric_limits<qreal>::max();
    int nullDataCount = 0;

    bool isNull;
    for(int c = 0; c < kIn.cols; c++)
    {
        double* it = ptr + (c*4);
        double radius = it[RADIUS];
        double z = it[Z];

        isNull = qFuzzyIsNull(it[W]);

        nullDataCount += int(isNull);
        maxZ = std::max(maxZ,z);
        maxR = std::max(maxR,radius);
        minZ = std::min(minZ,z);
        minR = std::min(minR,radius);

        if(!isNull && radius >= rmin && radius <= rmax)
        {
            minc = std::min(minc,c);
            maxc = std::max(c,maxc);
        }
    }

    if(!maxc  && minc == kIn.cols)
    {
		DSI_LOG_WARNING(TR("%1 - Doesnt find valid points in scan data. [Rmin: %2, Rmax: %3]. Radius values: %4 - %5. Z values: %6-%7. Null values: %8")
                            .arg(Q_FUNC_INFO).arg(rmin).arg(rmax).arg(minR).arg(maxR).arg(minZ).arg(maxZ).arg(nullDataCount));
        return point;
    }
    if(pixelOffset > 0)
    {
        minc = std::max(0, minc - pixelOffset);
        maxc  = std::min(kIn.cols, maxc + pixelOffset);
    }

    out = cv::Mat(kIn,cv::Rect(minc,0,maxc-minc,kIn.rows));

    return QPoint(minc,maxc);
}


QPoint DpiCommon::GetSectionFromAtScanCylPrecise(const cv::Mat in, cv::Mat &out, qreal rmin, qreal rmax, qreal zmin, qreal zmax, bool clone, bool medianValues, int pixelOffset)
{
    QPoint point(-1,-1);

	if(in.empty())
	{
		DSI_LOG_WARNING(TR("%1 - input data empty").arg(Q_FUNC_INFO));
		return point;
	}

    cv::Mat kIn = clone ? in.clone() : in;
    QList<double> minimumValues;
    QList<double> maximunValues;


    int minc = kIn.cols;
    int maxc = 0;

	for(int r= 0; r < kIn.rows; r++)
    {
        double* line = kIn.ptr<double>(r);

//        if (medianValues)
//         {
//              minc = kIn.cols;
//              maxc = 0;

//          }
		for(int c = 0; c < kIn.cols; c++)
		{
            double* it = line + (c*4);
            if(qFuzzyIsNull(it[W]))
                continue;

			double radius = it[RADIUS];
            double z = it[Z];
			if(radius >= rmin && radius <= rmax && z >= zmin && z <= zmax)
            {

                    minc = std::min(minc,c);
                    maxc= std::max(c,maxc);
            }
            else
                it[W] = 0;
        }

         if (medianValues)
          {
               minimumValues.append(minc);
               maximunValues.append(maxc);

         }
    }

    if(!maxc  && minc == kIn.cols)
    {
        DSI_LOG_WARNING(TR("%1 - Doesnt find valid points in scan data. [Rmin: %3, Rmax: %4]")
                            .arg(Q_FUNC_INFO).arg(rmin).arg(rmax));
         return point;
    }
    if (medianValues)
    {
        QVector<double> minimumValuesH(minimumValues.size());
        QVector<double> maximunValuesH(maximunValues.size());


        HampelFilter filter(50,3);
        filter.Apply(minimumValues.toVector().data(),minimumValues.size(),minimumValuesH.data());
        filter.Apply(maximunValues.toVector().data(),maximunValues.size(),maximunValuesH.data());

        minc = *std::min_element(minimumValuesH.constBegin(), minimumValuesH.constEnd());
        maxc = *std::max_element(maximunValuesH.constBegin(), maximunValuesH.constEnd());

    }
    if(pixelOffset > 0)
    {
        minc = std::max(0, minc - pixelOffset);
        maxc  = std::min(kIn.cols, maxc + pixelOffset);
    }
    out = cv::Mat (kIn,cv::Rect(minc,0,maxc-minc,kIn.rows));

     return QPoint(minc,maxc);
}


#define COORD_X     0
#define COORD_Y     1
#define COORD_Z     2
#define COORD_W     3
#define COORD_RAD   0
#define COORD_ANG   1

cv::Mat DpiCommon::cyl2cart(const cv::Mat in)
{
        QElapsedTimer el;
        el.start();
        cv::Mat out(in.rows,in.cols,CV_64FC4);
        for(int r = 0; r < in.rows; r++)
        {
            const double* inPtr = in.ptr<const double>(r);
            double* outPtr = out.ptr<double>(r);
            for(int c = 0; c < in.cols; c++)
            {
                const double* inP = &inPtr[c*4];
                double* outP = &outPtr[c*4];
                outP[COORD_X] = inP[COORD_RAD] * cos(inP[COORD_ANG]);
                outP[COORD_Y] = inP[COORD_RAD] * sin(inP[COORD_ANG]);
                outP[COORD_Z] = inP[COORD_Z];
                outP[COORD_W] = inP[COORD_W];
            }
        }
        return out;
}

cv::Mat DpiCommon::cart2cyl(const cv::Mat in)
{
    QElapsedTimer el;
    el.start();
    cv::Mat out(in.rows,in.cols,CV_64FC4);
    for(int r = 0; r < in.rows; r++)
    {
        const double* inPtr = in.ptr<const double>(r);
        double* outPtr = out.ptr<double>(r);
        for(int c = 0; c < in.cols; c++)
        {
            const double* inP = &inPtr[c*4];
            double* outP = &outPtr[c*4];
            outP[COORD_RAD] = sqrt(inP[COORD_X] * inP[COORD_X] + inP[COORD_Y] * inP[COORD_Y]);
            outP[COORD_ANG] = atan(inP[COORD_Y] / inP[COORD_X]);
            outP[COORD_Z] = inP[COORD_Z];
            outP[COORD_W] = inP[COORD_W];
        }
    }
    return out;
}


bool DpiCommon::composeMatrix(const cv::Mat &original, cv::Mat &destino, int n_filas)
{
	//final al principio
	if (destino.rows!= original.rows+2*n_filas || destino.cols!=original.cols || destino.type()!= original.type())
		return false;
	memcpy(destino.ptr(),(double*)original.ptr(original.rows-n_filas), sizeof (double)*n_filas*original.cols);
	//medio a medio
	memcpy((double*)destino.ptr(n_filas), (double*)original.ptr(),sizeof (double)*original.rows*original.cols);
	//principio al final
	memcpy((double*)destino.ptr(destino.rows-n_filas),(double*) original.ptr(),sizeof (double)*n_filas*original.cols);

	return true;
}


bool DpiCommon::SavePoints(QList<QVector3D> data, QString filename)
{
	QFile fid(filename);
	if(!fid.open(QFile::WriteOnly))
	{
		LogManager::factoryLogManager()->EscribirTexto(TR("Open file '%1' to write failed").arg(filename).toStdString(), LogManager::log_warning, true);
		return false;
	}
	for(QVector3D pto : data)
		fid.write(QString("%1, %2, %3\n").arg(pto.x()).arg(pto.y()).arg(pto.z()).toLatin1());
	fid.close();
	return true;
}

bool DpiCommon::SaveData(QList<int> data, QString filename)
{
	QFile fid(filename);
	if(!fid.open(QFile::WriteOnly))
	{
		LogManager::factoryLogManager()->EscribirTexto(TR("Open file '%1' to write failed").arg(filename).toStdString(), LogManager::log_warning, true);
		return false;
	}
	for(int d : data)
		fid.write(QString("%1\n").arg(d).toLatin1());
	fid.close();
	return  true;
}

bool DpiCommon::SaveData(QList<float> data, QString filename)
{
	QFile fid(filename);
	if(!fid.open(QFile::WriteOnly))
	{
		LogManager::factoryLogManager()->EscribirTexto(TR("Open file '%1' to write failed").arg(filename).toStdString(), LogManager::log_warning, true);
		return false;
	}
	for(float d : data)
		fid.write(QString("%1\n").arg(d).toLatin1());
	fid.close();
	return  true;
}

QList<QVector3D> DpiCommon::filterPointsByX(const QList<QVector3D>& points, qreal min, qreal max)
{
	QList<QVector3D> out;
	int count = points.count();
	out.reserve(count);
	for(int i = 0; i < count; i++)
	{
		QVector3D point = points[i];
		if(point.x() >= min && point.x() <= max)
			out.append(point);
	}
	return out;
}

QList<QVector3D> DpiCommon::filterPointsByY(const QList<QVector3D>& points, qreal min, qreal max)
{
	QList<QVector3D> out;
	int count = points.count();
	out.reserve(count);
	for(int i = 0; i < count; i++)
	{
		QVector3D point = points[i];
		if(point.y() >= min && point.y() <= max)
			out.append(point);
	}
	return out;
}

QList<QVector3D> DpiCommon::filterPointsByZ(const QList<QVector3D>& points, qreal min, qreal max)
{
	QList<QVector3D> out;
	int count = points.count();
	out.reserve(count);
	for(int i = 0; i < count; i++)
	{
		QVector3D point = points[i];
		if(point.z() >= min && point.z() <= max)
			out.append(point);
	}
	return out;
}

QList<float> DpiCommon::getX(const QList<QVector3D>& points)
{
	QList<float> out;
	int count = points.count();
	out.reserve(count);
	for(int i = 0; i < count; i++)
	{
		QVector3D point = points[i];
		out.append(point.x());
	}
	return out;
}

QList<float> DpiCommon::getY(const QList<QVector3D>& points)
{
	QList<float> out;
	int count = points.count();
	out.reserve(count);
	for(int i = 0; i < count; i++)
	{
		QVector3D point = points[i];
		out.append(point.y());
	}
	return out;
}

QList<float> DpiCommon::getZ(const QList<QVector3D>& points)
{
	QList<float> out;
	int count = points.count();
	out.reserve(count);
	for(int i = 0; i < count; i++)
	{
		QVector3D point = points[i];
		out.append(point.z());
	}
	return out;
}
bool DpiCommon::prepostMatrix(const cv::Mat &inMat, cv::Mat &outMat, int nRowsExpanded)
{
	if (outMat.rows!= inMat.rows+2*nRowsExpanded || outMat.cols!=inMat.cols || outMat.type()!= outMat.type())
	{
		DSI_LOG_WARNING(TR("%1-Output matrix doesn't match with expected size or type").arg(Q_FUNC_INFO));
		return false;
	}

	cv::Rect middleOutRange(0,nRowsExpanded,inMat.cols,inMat.rows);
	//principio en el final:
	inMat.rowRange(0,nRowsExpanded).copyTo(outMat.rowRange(outMat.rows-nRowsExpanded,outMat.rows));
	//mitad en la mitad:
	inMat.copyTo(outMat.rowRange(nRowsExpanded,outMat.rows-nRowsExpanded));
	//final en el principio:
	inMat.rowRange(inMat.rows-nRowsExpanded,inMat.rows).copyTo(outMat.rowRange(0,nRowsExpanded));
	return true;
}
