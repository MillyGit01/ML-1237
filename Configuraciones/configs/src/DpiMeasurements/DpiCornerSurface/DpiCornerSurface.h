#ifndef DPICORNERMEASUREMENT_H
#define DPICORNERMEASUREMENT_H

#include "DpiCornerSurface_global.h"
#include <SmMachine/Machine/Measurement.h>

extern "C"  { void* NewMeasurement(); }

class DPICORNERSURFACE_EXPORT DpiCornerSurface : public Sm::Measurement
{
		Q_OBJECT

		qreal mRmin = 0;
		qreal mRmax = 100000;
		qreal mZmin = -100000;
		qreal mZmax =  100000;
		int mPlanox = -1;
		int mPlanoy = 0;
		int mPlanoz = -1;
		int minvert_view =-1;
		int minvert_plane=1;
		int mPixelSemilla = 700;
		double mPuntox = 142;
		double mPuntoy = M_PI;
		double mPuntoz = 21;
		double mLimitDiameter=0.5;
		double mRedDepth=0.45;
		double mOrangeDepth=0.25;

		double mZona= 1;
		int mSearchSlots=1;
		int mFissureDetection=1;
		int mRectifica =1;
		bool mZCorrectionEnable = true;
		int mFindHoles = 0;
		QString mDpiSlotDetectorConfig;
		QString mDpiCornerDetectorConfig;
		QString mDpiFindCornerConfig;
		QString mDpiFissureDetectorConfig;
		QString mDpiHoleDetectorConfig;


		QStringList mResultsTemp;
		MeasurementResult mResultTemp;
	public:
		DpiCornerSurface(QString name = QString());
		virtual ~DpiCornerSurface() { }
		struct defecto
		{

				enum Type { PORO, NEBULOSA, COUNT } type = PORO;
				QString zona ="Corner" ;
				qreal diametro=0;
				qreal profundidad=0;
				//const qreal cdm;
				bool orange = false;

				QString toString()
				{
					//                QString output("<Defect type=\"%1\" zone=\"%2\" diameter=\"%3\" depth=\"%4\" limitControl=\"%5\"/>");
					//                output = output.arg(type == PORO ? "Poro" : "Nebulosa")
					//                        .arg(zona).arg(diametro).arg(profundidad).arg(orange ? "true" : "false");
					//                return output;
					QString tag = QString("<Defect type =\"Poro\" zone =\"%1\"  diameter=\"%2\" depth=\"%3\" limitcontrol=\"%4\"/>" );
					tag = tag.arg(zona).arg(diametro).arg(profundidad).arg(orange ? "true" : "false");
					return tag;
				}
		} ;
		struct Params
		{
				double  detectionLimit_mm = 0.07;
				double  depth_ratio = 1;
				double  diameter_ratio = 1;
				double zMaxLimit=25;
				double zMinLimit=25;
				double rMaxLimit=25;
				double rMinLimit=25;

				// Hampel parameters
				int     filter_hampelWindow = 150;
				int     filter_hampelSigma = 3;
				int     filter_closingRatio = 5;
				// Detection parameters
				int     detection_minBlobSize = 8;
				int     detection_maxBlobSize = 40000;
				int		OpenKernel = 5;
				//Rectification parameters
				double rminCorner = 146.5;
				double rmaxCorner = 149;
				double zmaxCorner = 37;
				double zminCorner = 33;

				double gradMinValue = 10;
				double gradMaxValue = 80;
				// Pore Criterion
				float       MaxDiameter = 0.5;
				float       MaxDepth = 0.5;
				float		RedThreshold = 1;
				float		OrangeThreshold = 0.5;
				float		NebulaThreshold = 0.25;

		};

	private:
		Params mParams;
		void calculate() override;
		cv::Mat fixDataPosition(cv::Mat in);
		void loadOptions();
		bool composeMatrix(cv::Mat &original,cv::Mat &destino,int n_filas);
		bool composeMatrixC4(cv::Mat &original, cv::Mat &destino, int n_filas);
		void Rectifica_Imagen(cv::Mat &data,cv::Mat &out, int pixel_inicio_busqueda_arista,int nIgnorePairs=0,int *initPoints=nullptr,int* endPoints=nullptr);
		bool loadFromXml(QString xmlPath);

		void evaluateResult() override
		{
			mResult = mResultTemp;
		}

		bool createXmlResultTag() override
		{
			mResults = mResultsTemp;
			return true;
		}
};



#endif // DPICORNERMEASUREMENT_H
