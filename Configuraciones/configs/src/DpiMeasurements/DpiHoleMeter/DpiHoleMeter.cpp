#include "DpiHoleMeter.h"
// Qt
#include <QElapsedTimer>

// OpenCV
#include "opencv2/imgproc.hpp"

// CommonLibsd
#include <03-DSIplusUtil/LogCompose.h>
#include <061-GeomMaths/QPlane3D.h>
#include <15-Camera/ReadWriteMatRaw.h>
// Project
//#include <DpiMeasurements/DpiCommon/DpiCommon.h>
#include <DpiMeasurements/DpiCommon/Defines.h>

#include "DpiHoleData.h"



void* NewEntity()
{
	DpiHoleMeter * m = new DpiHoleMeter();
	return dynamic_cast<void*>(m);
}

DpiHoleMeter::DpiHoleMeter(QString name)
	: Entity(name, DISK_PORE_INSPECTION_HOLE_METER)
{

}

DpiHoleMeter::~DpiHoleMeter()
{
	 if (this->mPlane3DFit)
	 {
		 delete this->mPlane3DFit;
	 }
}

QMap<int, cv::RotatedRect> DpiHoleMeter::getCalculatedEllipses() const
{
	return this->mCalculatedEllipses;
}

//void DpiHoleMeter::evaluateResult()
//{
//	this->setResult(mResultTemp);
//}

QStringList DpiHoleMeter::createXmlResultTag() const
{
	return mResultsTemp;
}

void DpiHoleMeter::calculate()
{
	QElapsedTimer el;
	el.start();

//	DSI_LOG_1_IF(isDebugEnable() ,TR("%1 - Starting measurement %2 calculates").arg(this->metaObject()->className()).arg(this->getName()));
	DSI_LOG_1(TR("%1 - Starting measurement %2 calculates").arg(this->metaObject()->className()).arg(this->getName()));

	const bool loadOk = loadOptions();

	if (!loadOk)
	{
		DSI_LOG_WARNING(TR("%1 - Failed to load options correctly.").arg(this->metaObject()->className()));
		return invalidate();
	}
	if (this->getSuppliedScans().size() == 0)
	{
		DSI_LOG_WARNING(TR("%1 - Not enough scans.").arg(this->metaObject()->className()));
		return invalidate();
	}

	SensorScanPtr scan = this->getSuppliedScans().first();
	
	if(scan->outputType() != DSIscanConcurrent::CILYNDRICAL)
	{
		DSI_LOG_WARNING(TR("%1 - Scan coordinates are not cilyndricals in scan %2.").arg(this->metaObject()->className()).arg(scan->name()));
		return invalidate();
	}

	const int minNumberOfProfiles = this->mMinNumberProfiles;
	if (scan->img().rows < minNumberOfProfiles)
	{
		DSI_LOG_WARNING(TR("%1 - Less than %2 profiles scanned. Please check acquisition.").arg(this->metaObject()->className()).arg(minNumberOfProfiles));
		return invalidate();
	}

	this->mProfileCount = scan->img().rows;
	this->mPointsPerProfile = scan->img().cols;

	if (scan->img().depth() != CV_32F)
	{
		DSI_LOG_WARNING(TR("%1 - The depth of the supplied scan is not CV_32F.").arg(this->metaObject()->className()));
		return invalidate();
	}
	std::vector<cv::Mat> scanChannels;
	cv::split(cv::Mat(scan->img(), cv::Range(0, scan->img().rows), this->mRangeScan), scanChannels);

	if (scanChannels.size() != 4)
	{
		DSI_LOG_WARNING(TR("%1 - Number of channels in scan is not 4. Found %2 channels.").arg(this->metaObject()->className()).arg(scanChannels.size()));
		return invalidate();
	}

	const cv::Mat radiiImg = scanChannels[0] * this->mRadiiLinearTransCoeff[0] + this->mRadiiLinearTransCoeff[1];  // Transformación lineal para que el disco no se vea achatado.
	const cv::Mat thetasImg = scanChannels[1];
	const cv::Mat zetasImg = scanChannels[2];

	const cv::Mat midProfile = zetasImg.col(this->mColScanMidProfile - this->mRangeScan.start); // Perfil que pasa por todos los agujeros
	const int referenceHoleStart = this->calculateReferenceHoleStart(midProfile);
	if (referenceHoleStart == -1)
	{
		return invalidate();
	}
	// Recomponemos las imágenes, de modo que el agujero de referencia se vea el primero.
	this->mRecomposedRadiiImg = this->reorderScan(referenceHoleStart, radiiImg);
	this->mRecomposedThetasImg = this->reorderScan(referenceHoleStart, thetasImg);
	this->mRecomposedZetasImg = this->reorderScan(referenceHoleStart, zetasImg);

	// En este punto tenemos la imagen de zetas así
	// O  -> agujero de referencia
	// O
	// o
	// O
	// O
	// o
	// O

	// Obtenemos el plano de la cara buje
	if (!this->fitPlane())
	{
		return invalidate();
	}
	DpiHoleData::setPlane3DFit(this->mPlane3DFit);
	// Nos quedamos con los agujeros
	if (!this->processHoles())
	{
		return invalidate();
	}

	DSI_LOG_1(TR("%1 -  Measurement %2 calculates finished (%3 ms)").arg(this->metaObject()->className()).arg(this->getName()).arg(el.elapsed()));

	for (const auto &holeData : this->mHolesData)
	{
		this->mCalculatedEllipses[holeData.getNumber()] = holeData.getEllipseRect();
		mResultsTemp.append(holeData.getResults());
		DSI_LOG_1(holeData.getResults());
	}

	const bool measuresOk = !mResultsTemp.contains("result='0'");  // Temporal
	DSI_LOG_1(TR("%1 -  Measurement %2 result : %3").arg(this->metaObject()->className()).arg(this->getName()).arg(measuresOk ? "OK" : "NO OK"));
}

bool DpiHoleMeter::loadFromXml(const QString &configPath)
{
	CProcesaConfiguracionXml config;
	if (config.LoadFile(configPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml from ") << configPath);
		return false;
	}

	config.GetParameter(OPTION_ZMIN "#DpiHoleMeter", &this->mZmin, -0.2);
	config.GetParameter(OPTION_ZMAX "#DpiHoleMeter", &this->mZmax, 1.0);
	config.GetParameter(OPTION_MIN_NUMBER_PROFILES "#DpiHoleMeter", &this->mMinNumberProfiles, 1000);
	config.GetParameter(OPTION_EXPECTED_HOLES "#DpiHoleMeter", &this->mHolesExpected, 7);
	config.GetParameter(OPTION_EXPECTED_BIG_HOLES "#DpiHoleMeter", &this->mBigHolesExpected, 5);
	config.GetParameter(OPTION_BIG_HOLES_DIAM "#DpiHoleMeter", &this->mBigHolesDiameter, 200);
	config.GetParameter(OPTION_RADII_LINEAR_TRANS_COEFF_A "#DpiHoleMeter",&this->mRadiiLinearTransCoeff[0], 1.0193);
	config.GetParameter(OPTION_RADII_LINEAR_TRANS_COEFF_B "#DpiHoleMeter",&this->mRadiiLinearTransCoeff[1], 5.767);
	config.GetParameter(OPTION_COL_SCAN_START "#DpiHoleMeter",&this->mRangeScan.start, 750);
	config.GetParameter(OPTION_COL_SCAN_END "#DpiHoleMeter",&this->mRangeScan.end, 1300);
	config.GetParameter(OPTION_COL_SCAN_MID_PROFILE "#DpiHoleMeter",&this->mColScanMidProfile, 960);
	QString rangesForPlaneFitStr = "";
	config.GetParameter(OPTION_RANGES_FOR_PLANE_FIT "#DpiHoleMeter", &rangesForPlaneFitStr);
	this->loadRangesForPlaneFit(rangesForPlaneFitStr);
	config.GetParameter(OPTION_RADII_BOUNDS_START "#DpiHoleMeter", &this->mRadiiBounds.start, 770);
	config.GetParameter(OPTION_RADII_BOUNDS_END "#DpiHoleMeter", &this->mRadiiBounds.end, 1170);
	config.GetParameter(OPTION_HOLE_MARGIN "#DpiHoleMeter", &this->mHoleMargin, 80);

	return true;
}

bool DpiHoleMeter::loadOptions()
{
	const QString xmlConfigPath = this->getOption("DpiHoleMeter", "");
	return this->loadFromXml(xmlConfigPath);
}

int DpiHoleMeter::calculateReferenceHoleStart(const cv::Mat &midProfile)
{
	// Conocer posición de agujeros con un perfil
	cv::Mat midProfileBin;
	cv::threshold(midProfile, midProfileBin, 0, 1, cv::THRESH_BINARY);
	cv::Mat midProfileBinNoiseFiltered;
	const int medianWindowSize = 11;
	{
		cv::Mat tmpMidProfileBin;
		midProfileBin.convertTo(tmpMidProfileBin, CV_8U);
		midProfileBin = tmpMidProfileBin;
	}
	cv::medianBlur(midProfileBin, midProfileBinNoiseFiltered, medianWindowSize);

	QVector<int> startsIndex, endsIndex;
	for (int i = 1; i < this->mProfileCount; ++i)
	{
		const float currentValue = midProfileBinNoiseFiltered.at<char>(i);
		const float previousValue = midProfileBinNoiseFiltered.at<char>(i - 1);
		const float diff = currentValue - previousValue;
		if (diff < 0)
		{
			startsIndex << i;
		}
		else if (diff > 0)
		{
			endsIndex << i;
		}
	}

	if (startsIndex.size() != this->mHolesExpected || endsIndex.size() != this->mHolesExpected)
	{
		DSI_LOG_WARNING(
			TR("%1 - Number of holes do not match the expected number. holeStarts = %2, holeEnds = %3, expected holes = %4.")
				.arg(this->metaObject()->className())
				.arg(startsIndex.size())
				.arg(endsIndex.size())
				.arg(this->mHolesExpected)
		);
		return -1;
	}

	if (startsIndex[0] > endsIndex[0])
	{
		endsIndex << endsIndex.takeFirst() + this->mProfileCount;
	}

	DpiHoleData::setBigHolesDiameter(this->mBigHolesDiameter);  // TODO ver si es necesario corregir por 200/nPerfiles
	DpiHoleData::setHoleMargin(this->mHoleMargin);  // TODO ver si es necesario corregir por 80/nPerfiles
	this->mHolesData.clear();
	int bigHoleCount = 0;
	for (int i = 0; i < this->mHolesExpected; ++i)
	{
		DpiHoleData h (startsIndex[i], endsIndex[i]);
		bigHoleCount += h.isBigHole();
		this->mHolesData << h;
	}

	if (bigHoleCount != this->mBigHolesExpected)
	{
		DSI_LOG_WARNING(
			TR("%1 - Number of big holes do not match the expected number. Expected %2, detected %3.")
				.arg(this->metaObject()->className())
				.arg(bigHoleCount)
				.arg(this->mBigHolesExpected)
		);
		return -1;
	}

	// Localización del agujero grande del medio, que se tomará como referencia
	int referenceHoleIndex = -1;
	int currentBigHoleCount = 0;
	this->mHolesData << this->mHolesData;  // Duplicamos por si el agujero de referencia no se encuentra en la primera pasada de búsqueda
	for (int i = 0; i < this->mHolesData.size(); ++i)
	{
		currentBigHoleCount *= this->mHolesData[i].isBigHole();
		currentBigHoleCount += this->mHolesData[i].isBigHole();
		if (currentBigHoleCount == 3)
		{
			referenceHoleIndex = i - 1;
			break;
		}
	}
	this->mHolesData = this->mHolesData.mid(0, this->mHolesExpected);  // Quitamos el duplicado

	if (referenceHoleIndex == -1)
	{
		DSI_LOG_WARNING(TR("%1 - Couldn't find reference hole.").arg(this->metaObject()->className()));
		return -1;
	}

	if (referenceHoleIndex >= this->mHolesExpected)
	{
		referenceHoleIndex -= this->mHolesExpected;
	}

	int referenceHoleStart = this->mHolesData[referenceHoleIndex].minBound();
	if (referenceHoleStart < 0)
	{
		referenceHoleStart += this->mProfileCount;
	}

	int splitIndex = referenceHoleIndex;
	this->mHolesData = this->mHolesData.mid(splitIndex) + this->mHolesData.mid(0, splitIndex);
	splitIndex = this->mHolesExpected - splitIndex;
	for (int i = 0; i < splitIndex; ++i)
	{
		this->mHolesData[i].setNumber(i);
		this->mHolesData[i].moveStartEnd(-referenceHoleStart);
	}
	for (int i = splitIndex; i < this->mHolesData.size(); ++i)
	{
		this->mHolesData[i].setNumber(i);
		this->mHolesData[i].moveStartEnd(this->mProfileCount - referenceHoleStart);
	}

	return referenceHoleStart;
}

cv::Mat DpiHoleMeter::reorderScan(const int referenceHoleStart, const cv::Mat &img)
{
	const cv::Mat firstHalf = img(cv::Range(referenceHoleStart, img.rows), cv::Range(0, img.cols));
	const cv::Mat secondHalf = img(cv::Range(0, referenceHoleStart), cv::Range(0, img.cols));
	cv::Mat recomposedImg;
	cv::vconcat(
		firstHalf,
		secondHalf,
		recomposedImg
	);
	return recomposedImg;
}

void DpiHoleMeter::loadRangesForPlaneFit(const QString &rangesForPlaneFitStr)
{
	// Parseado de los rangos para el plano
	this->mPlaneFitRangeRegions.clear();
	QStringList rangesStr = rangesForPlaneFitStr.split(";");
	for (const auto &rangeStr : rangesStr)
	{
		if (rangeStr.trimmed() == "")
		{
			continue;
		}
		const auto numbersStr = rangeStr.split(",");
		if (numbersStr.size() != 4)
		{
			DSI_LOG_WARNING(
				TR("%1 - Failed load option %2. Found one range without 4 numbers. Set to default values.")
					.arg(this->metaObject()->className())
					.arg("ranges_for_plane_fit")
			);
			this->setDefaultPlaneFitRangeRegions();
			break;
		}
		bool ok = true;
		const int rowStart = numbersStr[0].toInt(&ok);
		const int rowEnd = numbersStr[1].toInt(&ok);
		const int colStart = numbersStr[2].toInt(&ok);
		const int colEnd = numbersStr[3].toInt(&ok);
		if (!ok)
		{
			DSI_LOG_WARNING(
				TR("%1 - Failed load option %2. One range doesn't have 4 integers. Set to default values.")
					.arg(this->metaObject()->className())
					.arg("ranges_for_plane_fit")
			);
			this->setDefaultPlaneFitRangeRegions();
			break;
		}
		const cv::Range rowsRange = cv::Range(rowStart, rowEnd);
		const cv::Range colsRange = cv::Range(colStart, colEnd);
		this->mPlaneFitRangeRegions << QPair<cv::Range, cv::Range>(rowsRange, colsRange);
	}
	if (this->mPlaneFitRangeRegions.size() < 3)
	{
		DSI_LOG_WARNING(
			TR("%1 - Failed load option %2. There are less than three regions, so it cannot fit a plane. Set to default values.")
				.arg(this->metaObject()->className())
				.arg("ranges_for_plane_fit")
		);
		this->setDefaultPlaneFitRangeRegions();
	}
}

void DpiHoleMeter::setDefaultPlaneFitRangeRegions()
{
	this->mPlaneFitRangeRegions = {
		{cv::Range(500, 700), cv::Range(750, 850)},
		{cv::Range(2500, 2700), cv::Range(1200, 1300)},
		{cv::Range(4600, 4800), cv::Range(750, 850)},
		{cv::Range(4500, 4700), cv::Range(1200, 1300)},
	};
}

bool DpiHoleMeter::processHoles()
{
	const cv::Range radiiBounds = cv::Range(
		this->mRadiiBounds.start - this->mRangeScan.start,
		this->mRadiiBounds.end - this->mRangeScan.start
	);
	const cv::Size  ksize = cv::Size(5, 5);
	const cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, ksize);

	DpiHoleData::setRadiiBounds(radiiBounds);
	DpiHoleData::setMorphKernel(kernel);
	DpiHoleData::setZetasImg(this->mRecomposedZetasImg);
	DpiHoleData::setThetasImg(this->mRecomposedThetasImg);
	DpiHoleData::setRadiiImg(this->mRecomposedRadiiImg);


	bool processResult = true;
	for (auto &holeData : this->mHolesData)
	{
		holeData.setZSup(this->mZmax);
		holeData.setZInf(this->mZmin);
		processResult &= holeData.process();
	}
	return processResult;
}

bool DpiHoleMeter::fitPlane()
{
	// Cálculo del plano de la cara de apoyo para segmentar por altura
	// Ubicamos n pequeñas regiones para calcular n puntos para el plano
	if (this->mPlaneFitRangeRegions.size() < 3)
	{
		DSI_LOG_WARNING(TR("%1 - Not enough rangeRegions to calculate disk plane. Please check rangeRegions, found %2.").arg(this->metaObject()->className()).arg(this->mPlaneFitRangeRegions.size()));
		return false;
	}
	if (this->mPlane3DFit)
	{
		delete this->mPlane3DFit;
	}
	this->mPlane3DFit = new QPlane3D();
	QList<QVector3D> pointsToFitPlane;
	for (auto rangeRegion : this->mPlaneFitRangeRegions)
	{
		const bool rangeRegionOutOfImg =
			rangeRegion.first.start < 0 ||
			rangeRegion.first.end > this->mProfileCount ||
			rangeRegion.second.start < this->mRangeScan.start ||
			rangeRegion.second.end > this->mRangeScan.end
		;
		if (rangeRegionOutOfImg)
		{
			DSI_LOG_WARNING(TR("%1 - One region is out of img. Please make sure all rangeRegion are within the image.").arg(this->metaObject()->className()));
			return false;
		}
		cv::Range rangeCols = cv::Range(rangeRegion.second.start - this->mRangeScan.start, rangeRegion.second.end - this->mRangeScan.start);
		rangeRegion.second = rangeCols;
		cv::Mat region = this->mRecomposedZetasImg(rangeRegion.first, rangeRegion.second).clone();
		cv::medianBlur(region, region, 5);
		QVector3D point (
			float(rangeRegion.first.start + rangeRegion.first.end) / 2.f,
			float(rangeRegion.second.start + rangeRegion.second.end) / 2.f,
			float(cv::mean(region)[0])
		);
		pointsToFitPlane << point;
	}
	QVector3D planePoint (-1, -1, 0);
	QVector3D planeNormal (0, 0, 1);
	this->mPlane3DFit->SetAlgorithm("DirectSVD");
	this->mPlane3DFit->FromPoints(pointsToFitPlane, planePoint, planeNormal);
	return true;
}
