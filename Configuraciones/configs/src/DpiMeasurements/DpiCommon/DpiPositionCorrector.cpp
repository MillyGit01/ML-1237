#include "DpiPositionCorrector.h"
#include "DpiCommon.h"
#include <QElapsedTimer>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <061-GeomMaths/QPlane3D.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <03-DSIplusUtil/AuxFn.h>
#include "Defines.h"

struct xyzw { double x; double y; double z; double w;  };

bool DpiPositionCorrector::loadParamsFromXml(QString xmlPath)
{
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml from ") <<xmlPath);
		return false;
	}

	QString ok;

	config.GetParameter("ZAnchor#DpiPositionCorrector",&mParams.zAnchor,mParams.zAnchor);
	config.GetParameter("MaxRadius#DpiPositionCorrector",&mParams.maxRadius,mParams.maxRadius);
	config.GetParameter("MaxRadius#DpiPositionCorrector",&mParams.maxRadius,mParams.maxRadius);
	config.GetParameter("MinZ#DpiPositionCorrector",&mParams.minZ,mParams.minZ);
	config.GetParameter("MaxZ#DpiPositionCorrector",&mParams.maxZ,mParams.maxZ);
	config.GetParameter("OffsetToFix#DpiPositionCorrector",&mParams.offsetToFix,mParams.offsetToFix);

	config.GetParameter("PlaneAlgorithmType#DpiPositionCorrector",&mParams.detection_planeAlgorithm);

	if(mParams.detection_planeAlgorithm.isEmpty())
		mParams.detection_planeAlgorithm = "DirectSVD";

	config.GetParameter("PlaneIterations#DpiPositionCorrector",&mParams.detection_planeIterations,3);
	config.GetParameter("PlaneDistanceTimes#DpiPositionCorrector",&mParams.detection_planeDistanceTimes,2);

	return true;

}

bool DpiPositionCorrector::loadFromMeasurementOptions(QMap<QString, QString> options)
{
	bool ok;
	bool result = true;
    mParams.minZ = options.value(OPTION_ZMIN_CORR,"").toDouble(&ok);
	result &= ok;
    mParams.maxZ = options.value(OPTION_ZMAX_CORR,"").toDouble(&ok);
	result &= ok;
    mParams.minRadius = options.value(OPTION_RMIN_CORR,"").toDouble(&ok);
	result &= ok;
    mParams.maxRadius = options.value(OPTION_RMAX_CORR,"").toDouble(&ok);
	result &= ok;
    mParams.zAnchor = options.value(OPTION_ZVALUE_CORR,"").toDouble(&ok);
	result &= ok;

    if(options.contains(OPTION_ZOFFSET_CORR))
	{
        mParams.offsetToFix = options.value(OPTION_ZOFFSET_CORR,"").toDouble(&ok);
		result &= ok;
	}
	DSI_LOG_WARNING_IF(!result,TR("%1 - %2 load of parameters from options failed.").arg(this->metaObject()->className()).arg(this->mMeasurementName));

	return ok;
}

bool DpiPositionCorrector::calculateCorrection()
{

	QElapsedTimer el;
	el.start();

	fCalculated = false;

    //ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("data_in.raw"),'w',mImg);

	cv::Mat grossData;
	if(DpiCommon::GetSectionFromAtScanCylGross(mImg,grossData,mParams.minRadius - 2, mParams.maxRadius + 2, true) == QPoint(-1,-1))
		return false;

    //ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("gross.raw"),'w',grossData.clone());

	cv::Mat  precciseData;
	if(DpiCommon::GetSectionFromAtScanCylPrecise(grossData,precciseData,mParams.minRadius, mParams.maxRadius, mParams.minZ,mParams.maxZ) == QPoint(-1,-1))
		return false;

	DSI_LOG_1_IF(mParams.debug,TR("%1 - Starting correction calculates. Anchor to z: %2")
				 .arg(this->metaObject()->className()).arg(mParams.zAnchor));

    //ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("preccise.raw"),'w',precciseData.clone());

	cv::Mat cart = DpiCommon::cyl2cart(precciseData);

    //ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("cart.raw"),'w',cart);
	int pointsCount = precciseData.rows * precciseData.cols;

	QList<QVector3D> points;
	points.reserve(pointsCount);

	for(int r = 0;  r < cart.rows; r++ )
	{
		for(int c = 0;  c < cart.cols; c++ )
		{
			const xyzw& pixel = cart.ptr<const xyzw>(r)[c];
            if(pixel.w < 1)
                continue;
            points.insert(r * cart.cols + c,QVector3D(pixel.x,pixel.y,pixel.z));
        }
    }

    if(mParams.debug && DEBUG_FULL)
        SavePoints2File(points,this->debugPath()+ "/punto.txt");


    QPlane3D plane;
    QVector3D centerPlane, normalPlane;
    plane.SetAlgorithm(mParams.detection_planeAlgorithm);
	plane.FromPoints(points,centerPlane,normalPlane,mParams.detection_planeIterations,mParams.detection_planeDistanceTimes);

	if(normalPlane.z() < 0)
		normalPlane *= -1;

	mZcorrection = centerPlane .z() - mParams.zAnchor;

    if(abs(mZcorrection) > 2)
    {
        QDateTime date = QDateTime::currentDateTime();
        //ReadWriteMatRaw::WriteMatRaw(QString("/home/developer/pruebas_altura/z_%1_%2.raw").arg(date.toString("yyyy.MM.dd_hh.mm.ss")).arg(mZcorrection),'w',cart);
    }
	mNormalcorrection = normalPlane;

    DSI_LOG_3(TR("%1 - correction calculates finished (real pos: %2 - theorical pos: %3 - diff: %4 - calc time: %5 ms).")
				 .arg(this->metaObject()->className()).arg(centerPlane.z()).arg(mParams.zAnchor).arg(mZcorrection).arg(el.elapsed()));
	DSI_LOG_WARNING_IF(qAbs(mZcorrection) > 1, TR("%1 - Very high correction required in Z (%2)").arg(this->metaObject()->className()).arg(mZcorrection));
	fCalculated = true;

	return true;
}

bool DpiPositionCorrector::fixData(const cv::Mat indata, cv::Mat& outData)
{
	if(!fCalculated)
	{
		DSI_LOG_WARNING(TR("%1 - Impossible fix position from data. First calculate z correction."));
		return false;
	}
	outData = indata;

	if(qAbs(mZcorrection) < mParams.offsetToFix)
	{
        DSI_LOG_3(TR("%1 - Z correction  isn't necessary in %2. Offset lower than %3 mm")
				  .arg(this->metaObject()->className()).arg(mMeasurementName).arg(mZcorrection));
	}
	for(int r = 0; r < indata.rows; r++)
	{
		for(int c = 0; c < indata.cols; c++)
		{
			const xyzw& pixelin = indata.ptr<const xyzw>(r)[c];
			outData.ptr<xyzw>(r)[c].z = pixelin.z - mZcorrection;
		}
	}
	return true;
}
