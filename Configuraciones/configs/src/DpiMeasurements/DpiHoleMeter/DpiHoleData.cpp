#include "DpiHoleData.h"

#include <QVector2D>

#include <opencv2/imgproc.hpp>

#include <02-AuxFunctions/MedianFilter1D.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <061-GeomMaths/QPlane3D.h>
#include <061-GeomMaths/CoordinatesTransform.h>

int DpiHoleData::bigHolesDiameter = 0;
int DpiHoleData::holeMargin = 0;
QPlane3D * DpiHoleData::plane3DFit = nullptr;
cv::Range DpiHoleData::radiiBounds = cv::Range(0, 0);
cv::Mat DpiHoleData::morphKernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(5, 5));
cv::Mat DpiHoleData::zetasImg = cv::Mat();
cv::Mat DpiHoleData::thetasImg = cv::Mat();
cv::Mat DpiHoleData::radiiImg = cv::Mat();


DpiHoleData::DpiHoleData(const int start, const int end)
	: mStart(start), mEnd(end)
{
	this->mDiff = this->mEnd - this->mStart;
	this->mBigHole = this->mDiff > bigHolesDiameter;

	this->mMinBound = this->mStart - holeMargin;
	this->mMaxBound = this->mStart - holeMargin;
}

void DpiHoleData::setBigHolesDiameter(int newBigHolesDiameter)
{
	bigHolesDiameter = newBigHolesDiameter;
}

bool DpiHoleData::isBigHole() const
{
	return mBigHole;
}

void DpiHoleData::setNumber(int newNumber)
{
	mNumber = newNumber;
}

void DpiHoleData::setHoleMargin(int newHoleMargin)
{
	holeMargin = newHoleMargin;
}

int DpiHoleData::minBound() const
{
	return mMinBound;
}

void DpiHoleData::moveStartEnd(const int change)
{
	this->mStart += change;
	this->mEnd += change;
}

void DpiHoleData::setMinBound(int newMinBound)
{
	mMinBound = newMinBound;
}

void DpiHoleData::updateBounds()
{
	this->mMinBound = this->mStart - holeMargin / 4;
	this->mMaxBound = this->mEnd + holeMargin / 4;
}

void DpiHoleData::setPlane3DFit(QPlane3D *newPlane3DFit)
{
	plane3DFit = newPlane3DFit;
}

bool DpiHoleData::process()
{
	this->updateBounds();
	cv::Mat zetasFromPlane(this->mMaxBound - this->mMinBound, radiiBounds.end - radiiBounds.start, CV_32F);
	{
		int i; int j;
		float iF; float jF;
		for (i = this->mMinBound, iF = float(this->mMinBound); i < this->mMaxBound; ++i, ++iF)
		{
			for (j = radiiBounds.start, jF = float(radiiBounds.start); j < radiiBounds.end; ++j, ++jF)
			{
				const float z = plane3DFit->HeightFromXYPoint(QVector2D(iF, jF));
				zetasFromPlane.at<float>(i - this->mMinBound, j - radiiBounds.start) = z;
			}
		}
	}

	const cv::Mat upperZetas = zetasFromPlane + this->mZSup;
	const cv::Mat lowerZetas = zetasFromPlane + this->mZInf;
	const cv::Mat roiZetas = zetasImg(cv::Range(this->mMinBound, this->mMaxBound), radiiBounds);
	const cv::Mat maskZetasInside = (roiZetas > lowerZetas) & (roiZetas < upperZetas);

	this->mHole = maskZetasInside.clone();

	cv::medianBlur(this->mHole, this->mHole, 3);

	// Se elimina ruido tanto fuera como dento del agujero
	cv::morphologyEx(this->mHole, this->mHole, cv::MORPH_OPEN, morphKernel);
	cv::morphologyEx(this->mHole, this->mHole, cv::MORPH_CLOSE, morphKernel);

	cv::Mat dx, dy;
	cv::spatialGradient(this->mHole, dx, dy);
	this->mHoleEdge = (abs(dx) + abs(dy));
	{
		cv::Mat tmp;
		this->mHoleEdge.convertTo(tmp, CV_8U);
		this->mHoleEdge = tmp;
	}

	cv::Mat tmpEdge;
	cv::bitwise_and(this->mHoleEdge, maskZetasInside, tmpEdge, maskZetasInside);  // Se vuelve a aplicar no vaya a ser que se hayan obtenido puntos fuera de límite
	this->mHoleEdge = tmpEdge;

	std::vector<cv::Point> edgePoints;
	cv::findNonZero(this->mHoleEdge, edgePoints);
	this->mPointsInCylCoords.clear();
	this->mPointsInCylCoords.reserve(edgePoints.size());
	cv::Mat roiThetas = thetasImg(cv::Range(this->mMinBound, this->mMaxBound), radiiBounds);
	cv::Mat roiRadii = radiiImg(cv::Range(this->mMinBound, this->mMaxBound), radiiBounds);
	for (const auto &edgePoint : edgePoints)
	{
		const float angle = roiThetas.at<float>(edgePoint.y, edgePoint.x);
		const float radius = roiRadii.at<float>(edgePoint.y, edgePoint.x);
		const float zeta = roiZetas.at<float>(edgePoint.y, edgePoint.x);
		this->mPointsInCylCoords << QVector3D(angle, radius, zeta);
	}
	this->mPointsInCartCoords = CoordinatesTransform::cyl2cart(this->mPointsInCylCoords);

	std::vector<cv::Point2f> cartPoints2D;
	cartPoints2D.reserve(this->mPointsInCartCoords.size());
	QVector<double> zetas;
	zetas.reserve(this->mPointsInCartCoords.size());
	for (const auto &point : this->mPointsInCartCoords)
	{
		zetas << double(point.z());
		cartPoints2D.push_back(cv::Point2f(point.x(), point.y()));
	}

	this->mEllipseRect = this->fitEllipse(cartPoints2D);
	if (this->mEllipseRect.size.area() > 0)
	{
		mMeasureValid = true;
		mMeasureResult = true;  // TODO poner a false si sobrepasa cierta tolerancia...
	}

	this->mFittedEllipsePoints = this->generateEllipsePoints(this->mEllipseRect);  // Útil para depuración

	const double zMedian = MedianFilter1D::Median(zetas.data(), zetas.size());
	this->mFitData.center = QVector3D(this->mEllipseRect.center.x, this->mEllipseRect.center.y, float(zMedian));
	this->mFitData.a = this->mEllipseRect.size.width / 2;
	this->mFitData.b = this->mEllipseRect.size.height / 2;
	this->mFitData.angle = this->mEllipseRect.angle;

	return true;
}

QStringList DpiHoleData::getResults() const
{
	return {
		QString("<DpiHoleData "
					"hole_number='%1' "
					"center_x='%2' "
					"center_y='%3' "
					"center_z='%4' "
					"a='%5' "
					"b='%6' "
					"angle='%7' "
					"result='%8' "
					"valid='%9' "
				"/>")
			.arg(this->mNumber)
			.arg(this->mFitData.center.x())
			.arg(this->mFitData.center.y())
			.arg(this->mFitData.center.z())
			.arg(this->mFitData.a)
			.arg(this->mFitData.b)
			.arg(this->mFitData.angle)
			.arg(this->mMeasureResult)
			.arg(this->mMeasureValid)
	};
}

int DpiHoleData::getNumber() const
{
	return this->mNumber;
}

cv::RotatedRect DpiHoleData::getEllipseRect() const
{
	return this->mEllipseRect;
}

cv::RotatedRect DpiHoleData::fitEllipse(std::vector<cv::Point2f> points)
{
	// 1ª iteración del cálculo de la elipse: se ajusta elipse a todos los puntos del borde.
	cv::RotatedRect ellipseRect;
	if (points.size() > 5)
	{
		ellipseRect = cv::fitEllipseDirect(points);
	}
	else
	{
		DSI_LOG_WARNING(TR("Not enough valid points for 1st ellipse fitting hole %1").arg(this->mNumber));
		return ellipseRect;
	}

	// 2ª iteración del cálculo de la elipse: se ajusta elipse a todos los puntos cercanos a la primera elipse.
	{  // Cálculo de pseudodistancias a la elipse...
		const float s = sinf(DEGREE2RAD(-ellipseRect.angle));
		const float c = cosf(DEGREE2RAD(-ellipseRect.angle));
		const float a = ellipseRect.size.width / 2;
		const float b = ellipseRect.size.height / 2;
		std::vector<cv::Point2f> pointsNearEllipse;
		pointsNearEllipse.reserve(points.size());
		for (const auto &point : points)
		{
			float pointReferencedToEllipse[2] = {
				point.x - ellipseRect.center.x,
				point.y - ellipseRect.center.y
			};
			// Se aplica rotación para referenciar a la elipse y comprobar si cada punto está cerca de la misma
			const float xEllipse_R = pointReferencedToEllipse[0] * c - pointReferencedToEllipse[1] * s;
			const float yEllipse_R = pointReferencedToEllipse[0] * s + pointReferencedToEllipse[1] * c;
			pointReferencedToEllipse[0] = xEllipse_R;
			pointReferencedToEllipse[1] = yEllipse_R;

			const float pseudoDistanceToEllipse = pointReferencedToEllipse[0] * pointReferencedToEllipse[0] / (a * a) + pointReferencedToEllipse[1] * pointReferencedToEllipse[1] / (b * b);  // Cercano a 1
			if (pseudoDistanceToEllipse < 1.05f && pseudoDistanceToEllipse > 0.95f)
			{
				pointsNearEllipse.push_back(cv::Point2f(point.x, point.y));
			}
		}
		if (pointsNearEllipse.size() > 5)
		{
			if (pointsNearEllipse.size() < points.size())  // Solamente es necesario recalcular si se tienen menos puntos
			{
				ellipseRect = cv::fitEllipseDirect(pointsNearEllipse);
			}
		}
		else
		{
			DSI_LOG_WARNING(TR("Not enough valid points for 2nd ellipse fitting hole %1").arg(this->mNumber));
			return ellipseRect;
		}
	}
	return ellipseRect;
}

QList<QVector3D> DpiHoleData::generateEllipsePoints(const cv::RotatedRect &ellipseRect)
{
	const int nPointsToRepresentEllipse = 100;
	QList<QVector3D> fittedEllipsePoints;
	fittedEllipsePoints.clear();
	fittedEllipsePoints.reserve(nPointsToRepresentEllipse);

	const float xCenter = ellipseRect.center.x;
	const float yCenter = ellipseRect.center.y;
	const float zCenter = 0;
	const float a = ellipseRect.size.width / 2;
	const float b = ellipseRect.size.height / 2;
	const float s = sinf(DEGREE2RAD(ellipseRect.angle));
	const float c = cosf(DEGREE2RAD(ellipseRect.angle));

	for (int i = 0; i < nPointsToRepresentEllipse; ++i)
	{
		const double angle = double(i) / double(nPointsToRepresentEllipse) * 2 * M_PI;
		const float xEllipse_0 = a * float(cos(angle));
		const float yEllipse_0 = b * float(sin(angle));
		const float xEllipse_R = xEllipse_0 * c - yEllipse_0 * s;
		const float yEllipse_R = xEllipse_0 * s + yEllipse_0 * c;
		const float xEllipse = xEllipse_R + xCenter;
		const float yEllipse = yEllipse_R + yCenter;
		const float zEllipse = zCenter;
		fittedEllipsePoints << QVector3D(xEllipse, yEllipse, zEllipse);
	}
	return fittedEllipsePoints;
}

void DpiHoleData::setRadiiImg(const cv::Mat &newRadiiImg)
{
	radiiImg = newRadiiImg;
}

void DpiHoleData::setThetasImg(const cv::Mat &newThetasImg)
{
	thetasImg = newThetasImg;
}

void DpiHoleData::setZetasImg(const cv::Mat &newZetasImg)
{
	zetasImg = newZetasImg;
}

void DpiHoleData::setZInf(double newZInf)
{
	mZInf = newZInf;
}

void DpiHoleData::setZSup(double newZSup)
{
	mZSup = newZSup;
}

void DpiHoleData::setMorphKernel(const cv::Mat &newMorphKernel)
{
	morphKernel = newMorphKernel;
}

void DpiHoleData::setRadiiBounds(const cv::Range &newRadiiBounds)
{
	radiiBounds = newRadiiBounds;
}
