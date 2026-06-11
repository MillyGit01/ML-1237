#ifndef DPIHOLEMETERENTITY_H
#define DPIHOLEMETERENTITY_H

#include "DpiHoleMeter_global.h"
#include <SmMachine/Machine/Entity.h>

extern "C"  { void* NewEntity(); }

class DPIHOLEMETER_EXPORT DpiHoleMeter : public Sm::Entity
{
	Q_OBJECT

	QStringList mResultsTemp;
//	MeasurementResult mResultTemp;

	double mZmin = 0;
	double mZmax = 0;

	int mMinNumberProfiles = 0;
	int mHolesExpected = 0;
	int mBigHolesExpected = 0;
	int mBigHolesDiameter = 0;
	double mRadiiLinearTransCoeff [2] = {0, 0};  ///< Coeficientes necesarios para transformación lineal de los radios. r' = a * r + b, a = coeff[0], b = coeff[1]

	QVector<class DpiHoleData> mHolesData;
	int mProfileCount = 0;
	int mPointsPerProfile = 0;
	cv::Range mRangeScan = cv::Range(0, 0);
	int mColScanMidProfile = 0;
	QVector<QPair<cv::Range, cv::Range>> mPlaneFitRangeRegions;
	cv::Range mRadiiBounds = cv::Range(0, 0);
	int mHoleMargin = 0;
	cv::Mat mRecomposedZetasImg;
	cv::Mat mRecomposedRadiiImg;
	cv::Mat mRecomposedThetasImg;
	class QPlane3D *mPlane3DFit = nullptr;
	QMap<int, cv::RotatedRect> mCalculatedEllipses;

	public:
		DpiHoleMeter(QString name = QString());
		virtual ~DpiHoleMeter() override;
		QMap<int, cv::RotatedRect> getCalculatedEllipses() const;

	private:
//		virtual void evaluateResult() override;
		virtual QStringList createXmlResultTag() const override;
		void precalculate() override {}
		void calculate() override;
		void postcalculate() override {}
		bool loadOptions();
		bool loadFromXml(const QString &configPath);
		void loadRangesForPlaneFit(const QString &rangesForPlaneFitStr);
		void setDefaultPlaneFitRangeRegions();
		int calculateReferenceHoleStart(const cv::Mat &midProfile);
		cv::Mat reorderScan(const int referenceHoleStart, const cv::Mat &img);
		bool fitPlane();
		bool processHoles();
};



#endif // DPIHOLEMETERENTITY_H
