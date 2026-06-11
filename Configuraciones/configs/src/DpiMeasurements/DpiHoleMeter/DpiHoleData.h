#ifndef DPIHOLEDATA_H
#define DPIHOLEDATA_H

#include <QList>
#include <QVector3D>

#include <opencv2/core.hpp>

class DpiHoleData
{
public:
	/**
	 * @brief
	 * @param start - índice del primer perfil del agujero
	 * @param end - índice del último perfil del agujero
	 * @param parent
	 */
	explicit DpiHoleData(const int start, const int end);

	bool isBigHole() const;

	void setNumber(int newNumber);

	int minBound() const;

	void moveStartEnd(const int change);

	void setMinBound(int newMinBound);

	void updateBounds();

	bool process();

	QStringList getResults() const;

	int getNumber() const;

	cv::RotatedRect getEllipseRect() const;

	static void setBigHolesDiameter(int newBigHolesDiameter);
	static void setHoleMargin(int newHoleMargin);
	static void setPlane3DFit(class QPlane3D *newPlane3DFit);
	static void setRadiiBounds(const cv::Range &newRadiiBounds);
	static void setMorphKernel(const cv::Mat &newMorphKernel);
	static void setZetasImg(const cv::Mat &newZetasImg);
	static void setThetasImg(const cv::Mat &newThetasImg);
	static void setRadiiImg(const cv::Mat &newRadiiImg);

	void setZSup(double newZSup);
	void setZInf(double newZInf);

private:
	cv::RotatedRect fitEllipse(std::vector<cv::Point2f> points);
	QList<QVector3D> generateEllipsePoints(const cv::RotatedRect &ellipseRect);

signals:

	struct FitData
	{
		// Elipse paralela al plano XY
		float a = 0;
		float b = 0;
		float angle = 0;
		QVector3D center = {0, 0, 0};
	};

private:
	int mNumber = 0;  // Empieza desde 0, y va aumentado en sentido antihorario con cada agujero
	int mStart = 0;  // Primer perfil
	int mEnd = 0;  // Último perfil
	int mDiff = 0;  // end - start, estimación del diámetro del agujero
	bool mBigHole = false;
	int mMinBound = 0;  // start - margin
	int mMaxBound = 0;  // end + margin
	double mZSup = 0;
	double mZInf = 0;
	cv::Mat mHole;
	cv::Mat mHoleEdge;
	QList<QVector3D> mPointsInCylCoords;
	QList<QVector3D> mPointsInCartCoords;
	QList<QVector3D> mFittedEllipsePoints;  // Para depurar la elipse
	cv::RotatedRect mEllipseRect;
	FitData mFitData;  ///< Elipse calculada
	bool mMeasureValid = false;
	bool mMeasureResult = false;

	static int bigHolesDiameter;  ///< Las unidades son en número de perfiles
	static int holeMargin;
	static class QPlane3D *plane3DFit;
	static cv::Range radiiBounds;
	static cv::Mat morphKernel;

	static cv::Mat zetasImg;
	static cv::Mat thetasImg;
	static cv::Mat radiiImg;
};

#endif // DPIHOLEDATA_H
