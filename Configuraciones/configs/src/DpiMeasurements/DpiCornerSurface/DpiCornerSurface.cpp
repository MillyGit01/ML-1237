#include "DpiCornerSurface.h"
#include <03-DSIplusUtil/LogCompose.h>

#include "../DpiCommon/DpiCommon.h"
#include "../DpiCommon/DpiPoreDetector.h"
#include "../DpiCommon/DpiPositionCorrector.h"
#include "../DpiCommon/DpiHoleDetector.h"
#include <04-Xml/procesaconfiguracionxml.h>


#include <02-AuxFunctions/HampelFilterVariant.h>
#include <03-DSIplusUtil/MathUtil.h>

#include <QElapsedTimer>

#include <02-AuxFunctions/SavGolayFilter.h> //incluir en el nuevo dpicornerpore
#include <QElapsedTimer>
#include <02-AuxFunctions/MathUtil.h>
#include "DpiMeasurements/DpiCommon/Blobs.h"
#include <15-Camera/ReadWriteMatRaw.h>
#include <02-AuxFunctions/MedianFilter1D.h>
#include <061-GeomMaths/QPlane3D.h>
#include <math.h>
#include <DpiCommon/DpiSlotsDetector.h>
#include <DpiCommon/DpiSlotsDetectorV2.h>
#include <DpiCommon/DpiFindCorner.h>
#include<DpiCommon/DpiSlotsDetector.h>
#include <DpiCommon/DpiFissureDetector.h>
#include "DpiCommon/Defines.h"

//#define DEBUG_ROSANA

union _data
{
	struct { double rcyl; double acyl; double zcyl; double vcyl; };
	struct { double xcart; double ycart; double zcart; double vcart; };
};
void* NewMeasurement()
{
	DpiCornerSurface * m = new DpiCornerSurface();
	return dynamic_cast<void*>(m);
}

DpiCornerSurface::DpiCornerSurface(QString name)
	: Measurement(name,DISK_PORE_INSPECTION_CORNER_SURFACE)
{

}
#include <QFile>
void DpiCornerSurface::calculate()
{
	QElapsedTimer el;
	el.start();
	DSI_LOG_1_IF(this->isDebugEnable(),TR("%1 - Starting measurement %2 calculates").arg(this->metaObject()->className()).arg(this->name()));
	loadOptions();

	SensorScanPtr scan = this->entities().first()->scans().first();
	if(scan->outputType() != DSIscanConcurrent::CILYNDRICAL)
	{
		DSI_LOG_WARNING(TR("%1 - Scan coordinates are not cilyndricals in scan").arg(this->metaObject()->className()).arg(scan->name()));
		return calculatesNoOk();
	}
	if(!DpiCornerSurface::loadFromXml(mDpiCornerDetectorConfig))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR("Impossible load DpiCornerDetectorConfig from: ") << mDpiCornerDetectorConfig);
		return calculatesNoOk();
	}

	cv::Mat  data;
	data=scan->img().clone();
	DSI_LOG_3(TR("%1 - Starting Z correction.").arg(this->name()));

	cv::Mat fixedData = fixDataPosition(data);

//	if(minvert_view==-1)
//		cv::flip(fixedData,fixedData,1);
	cv::Mat out;
	mResultTemp = MEAS_CORRECT;

	bool finalResult=true;
	//Rectificación imagen

		QList<cv::Rect> rebajes;
	if(mRectifica)
	{

		DSI_LOG_3(TR("%1 - Preparing data.").arg(this->name()));
		int added=200; //TODO: meter como parámetro
		cv::Mat out_aux(fixedData.rows+added*2,1000,fixedData.type());
		cv::Mat out_aux2(fixedData.rows,1000,fixedData.type());

		cv::Mat data_aux(fixedData.rows+added*2,fixedData.cols,fixedData.type());
		composeMatrixC4(fixedData,data_aux,added);

		Rectifica_Imagen(data_aux,out_aux,mPixelSemilla);

		std::vector<cv::Mat> channelsOut;
		cv::split(out_aux,channelsOut);
		cv::Mat outz(out_aux.rows,out_aux.cols,CV_64F);
		cv::Mat outx(out_aux.rows,out_aux.cols,CV_64F);
		cv::Mat outy(out_aux.rows,out_aux.cols,CV_64F);
		outx=channelsOut[0];
		outy=channelsOut[1];
		outz=channelsOut[2];
		if(this->isDebugEnable() && DEBUG_FULL)
		{
			ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("rectificadax.raw"),'w',outx);
			ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("abef.raw"),'w',outy);
			ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("zbef.raw"),'w',outz);
		}

		memcpy(out_aux2.ptr<_data>(), out_aux.ptr<_data>(added), sizeof (_data)*out_aux2.rows*out_aux2.cols);

		out=out_aux2.clone();

		//busqueda rebaje. Solo en esquina exterior.
		if (mSearchSlots)
		{

            DSI_LOG_1(TR("%1 - Starting slot detection.").arg(this->name()));

            DpiSlotsDetector detector("rebaje",out);



			if(!detector.loadParamsFromXml(mDpiSlotDetectorConfig))
				return calculatesNoOk();

			detector.enableDebug(this->isDebugEnable());
			detector.setDebugPath(this->debugPath());
			rebajes = detector.detect();
//            if (rebajes.isEmpty())
//            {
//                DSI_LOG_1(TR("%1 - Slot not found in SlotDetector V1. Starting V2 slot detection.").arg(this->name()));

//                DpiSlotsDetectorV2 detector2("rebaje",out);


//                if(!detector2.loadParamsFromXml(mDpiSlotDetectorConfig))
//                    return calculatesNoOk();
//                detector2.enableDebug();
//                detector2.setDebugPath(this->debugPath());
//                rebajes = detector2.detect();
//            }
			DSI_LOG_1_IF(isDebugEnable(),TR("%1 - Slot detection finished.").arg(this->name()));
		}
		if(mFissureDetection)
		{
			DpiFissureDetector fissureDetector(name(), out);
			if(!fissureDetector.loadFromXml(mDpiFissureDetectorConfig))
			{
				DSI_LOG_WARNING(this->metaObject()->className() << TR("Impossible load DpiCornerDetectorConfig from: ") << mDpiCornerDetectorConfig);
				return calculatesNoOk();
			}
			fissureDetector.enableDebug(isDebugEnable());
			fissureDetector.setDebugPath(this->debugPath());
			fissureDetector.setIgnorePoints(rebajes);
			fissureDetector.detect();
			mResultsTemp.append( fissureDetector.getOrangeResults());
			mResultsTemp.append( fissureDetector.getRedResults());
			if(fissureDetector.getRedResults().count())
			{
				mResultTemp = MEAS_HIGH;
				finalResult = false;
				if(fissureDetector.getFissureOnly())
				{
					DSI_LOG_3(TR("%1 -  Measurement %2 calculates finished (%3 ms)").arg(this->metaObject()->className()).arg(this->name()).arg(el.elapsed()));
					DSI_LOG_3(TR("%1 -  Measurement %2 result : %3").arg(this->metaObject()->className()).arg(this->name()).arg((finalResult==true) ? "OK" : "NO OK"));


					return calculatesNoOk();
				}
			}
			else
			{

				if(fissureDetector.getFissureOnly())
				{
					finalResult = true;
					DSI_LOG_3(TR("%1 -  Measurement %2 calculates finished (%3 ms)").arg(this->metaObject()->className()).arg(this->name()).arg(el.elapsed()));
					DSI_LOG_3(TR("%1 -  Measurement %2 result : %3").arg(this->metaObject()->className()).arg(this->name()).arg((finalResult==true) ? "OK" : "NO OK"));


					return calculatesOk();
				}
			}
		}
	}
	else
	{


		//busqueda rebaje. Solo en esquina exterior.
		if (mSearchSlots)
		{

            DSI_LOG_1(TR("%1 - Starting slot detection.").arg(this->name()));
            DpiSlotsDetector detector("rebaje",fixedData);



			if(!detector.loadParamsFromXml(mDpiSlotDetectorConfig))
				return calculatesNoOk();

			detector.enableDebug();
			detector.setDebugPath(this->debugPath());
			rebajes = detector.detect();
            if (rebajes.isEmpty())
			{
                DSI_LOG_1(TR("%1 - Starting slot detection V2.").arg(this->name()));

                DpiSlotsDetectorV2 detector2("rebaje",fixedData);

				detector2.enableDebug();
				detector2.setDebugPath(this->debugPath());
				rebajes = detector2.detect();
            }
            DSI_LOG_1(TR("%1 - Slot detection finished.").arg(this->name()));
		}

		out = fixedData.clone();
	}
	//*******************************************************************************
	std::vector<cv::Mat> channelsOut;
	cv::split(out,channelsOut);
	cv::Mat outz(out.rows,out.cols,CV_64F);
	cv::Mat outx(out.rows,out.cols,CV_64F);
	cv::Mat outy(out.rows,out.cols,CV_64F);
	cv::Mat outl(out.rows,out.cols,CV_64F);
	outx=channelsOut[0];
	outy=channelsOut[1];
	outz=channelsOut[2];
	outl=channelsOut[3];



	// Nos quedamos con la sección de la imagen que nos intereasa en base a radio y z
	DSI_LOG_3(TR("%1 - Cropping data.").arg(this->name()));

	cv::Mat grossData;
	cv::Mat precciseData;
	QPoint inicioGross = DpiCommon::GetSectionFromAtScanCylGross(out,grossData,mRmin-2, mRmax + 2, true);
	if(inicioGross==QPoint(-1,-1))
		return calculatesNoOk();
	std::vector<cv::Mat> channels1;
	cv::split(grossData,channels1);
	cv::Mat outxc1=  channels1[0];
	cv::Mat outyc1=  channels1[1];
	cv::Mat outzc1=  channels1[2];
	cv::Mat outlc1=  channels1[3];
	if(this->isDebugEnable() && DEBUG_FULL)
	{
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("outz1.raw"),'w',outzc1);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("outx1.raw"),'w',outxc1);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("outy1.raw"),'w',outyc1);
	}

	QPoint inicioPrecisse = DpiCommon::GetSectionFromAtScanCylPrecise(grossData,precciseData,mRmin, mRmax, mZmin,mZmax,true,true);
	if(inicioPrecisse==QPoint(-1,-1))
		return calculatesNoOk();
	std::vector<cv::Mat> channels;
	cv::split(precciseData,channels);
	DSI_LOG_3(TR("%1 Data cloud cropped.").arg(this->name()));
	cv::Mat outxc=  channels[0];
	cv::Mat outyc=  channels[1];
	cv::Mat outzc=  channels[2];
	cv::Mat outlc=  channels[3];

	if(this->isDebugEnable() && DEBUG_FULL)
	{
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("outz.raw"),'w',outzc);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("outx.raw"),'w',outxc);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("outy.raw"),'w',outyc);
	}
	QList<cv::Rect>holes;
	if(mFindHoles)
	{
		DpiHoleDetector holeDetector(name(),outxc.clone());
		holeDetector.enableDebug(this->isDebugEnable());
		holeDetector.setDebugPath(this->debugPath());
		holeDetector.loadFromXml(mDpiHoleDetectorConfig);
		holes = holeDetector.detect();
	}
	QVector3D normal(mPlanox,0,mPlanoz);
	QVector3D punto (mPuntox,M_PI,mPuntoz);
	QPlane3D plane(punto,normal);
	cv::Mat distance(outzc.rows,outzc.cols,CV_64F);
	for (int i=0; i <outzc.rows;i++)
	{
		for(int k =0; k<outzc.cols;k++)
		{
			QVector3D vector(outxc.at<double>(i,k),outyc.at<double>(i,k),outzc.at<double>(i,k));
			double r =vector.x();
			double z = vector.z();
			if(r >= mRmin-mParams.rMinLimit && r <= mRmax+mParams.rMaxLimit && z >= mZmin-mParams.zMinLimit && z <= mZmax+mParams.zMaxLimit)
				distance.at<double>(i,k) = plane.DistanceToPoint(vector);
			else
				distance.at<double>(i,k) = 0;

		}
	}
	DSI_LOG_1_IF(isDebugEnable(),TR("%1 Distances calculated.").arg(this->name()));
	if(isDebugEnable() && DEBUG_FULL)
	{
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("distance.raw"),'w',distance);
	}

	cv::Mat distanceAux(distance.rows+100*2,distance.cols,distance.type());
	composeMatrix(distance,distanceAux,100);
	HampelFilterVariant hampelFilter(mParams.filter_hampelWindow,mParams.filter_hampelSigma);
	cv::transpose(distanceAux,distanceAux);
	cv::Mat distanceHampel(distance.rows,distance.cols,CV_64F);
	cv::Mat distanceHampelAux(distanceAux.rows,distanceAux.cols,CV_64F);

	for(int i=0; i<distanceAux.rows;i++)
		hampelFilter.Apply(distanceAux.ptr<double>(i),distanceAux.cols,distanceHampelAux.ptr<double>(i));
	DSI_LOG_1_IF(isDebugEnable(),TR("%1 post hampel.").arg(this->name()));

	cv::transpose(distanceHampelAux,distanceHampelAux);
	memcpy(distanceHampel.ptr(), distanceHampelAux.ptr(100), sizeof (double)*distanceHampel.rows*distanceHampel.cols);


	if(isDebugEnable() && DEBUG_FULL)
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("distanceH.raw"),'w',distanceHampel);
	cv::Mat profundidades = minvert_plane *( distanceHampel-distance );
	cv::Mat validPoints(profundidades.rows,profundidades.cols,CV_8UC1);
	validPoints = distance > 0.01 * 0x01;

	if(isDebugEnable() && DEBUG_FULL)
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("profundidades.raw"),'w',profundidades);

	cv::Mat candidatos = (profundidades > mParams.detectionLimit_mm)/255; //configurar como parametro
	cv::Mat candidatos_aux(candidatos.rows,candidatos.cols,candidatos.type());


	if(this->isDebugEnable()) // Este lo queremos siempre si el debug está activo
	{

		cv::imwrite(QString(this->debugPath() + "/candidatosCONREBAJE.jpeg").toStdString(),candidatos*255);
		//ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("candidatosCONREBAJE.raw"),'w',candidatos);
		//ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("validPoints.raw"),'w',validPoints);
	}

	DSI_LOG_1_IF(isDebugEnable(),TR("%1 post profundidades.").arg(this->name()));

	for(int i=0; i<rebajes.size();i++)
	{
		int inicioRebajex =  std::max(rebajes[i].x-inicioGross.x()-inicioPrecisse.x(),0);
		int rebajewitdh =  rebajes[i].width-std::max(inicioGross.x()+inicioPrecisse.x()-rebajes[i].x,0);//std::min(rebajes[i].width,candidatos.cols-inicioRebajex-1);
		rebajewitdh = std::min(rebajewitdh,candidatos.cols-inicioRebajex-1);
		int rebajeheight;
		if (rebajes[i].y+rebajes[i].height<candidatos.rows-1)
			rebajeheight = rebajes[i].height;
		else
			rebajeheight = candidatos.rows-rebajes[i].y-1;
		if(rebajewitdh>0)
		{
			cv::Rect rebajes_rect(inicioRebajex,rebajes[i].y,rebajewitdh,rebajeheight);
			candidatos(rebajes_rect).setTo(0);
		}
		else
		{
			cv::Rect rebajes_rect(0,rebajes[i].y,candidatos.cols-1,rebajeheight);
			candidatos(rebajes_rect).setTo(0);
		}

	}
	for(auto hole : holes)
	{

		if(hole.width>0)
		{
			cv::Rect rebajes_rect(std::max(hole.x,0),std::max(hole.y,0),hole.width,hole.height);
			candidatos(rebajes_rect).setTo(0);
		}
		else
		{
			cv::Rect rebajes_rect(0,hole.y,candidatos.cols-1,hole.height);
			candidatos(rebajes_rect).setTo(0);
		}

	}

	DSI_LOG_1_IF(isDebugEnable(),TR("%1 post rebajes.").arg(this->name()));
	if(this->isDebugEnable() && DEBUG_FULL)
	{
		cv::imwrite(QString(this->debugPath() + "/candidatosSINREBAJE.jpeg").toStdString(),candidatos*255);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("candidatosSINREBAJE.raw"),'w',candidatos);
	}
	cv::Size  ksize=cv::Size(mParams.OpenKernel,mParams.OpenKernel);
	cv::Mat kernel=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
	cv::morphologyEx(candidatos,candidatos_aux,cv::MORPH_OPEN,kernel);
	ksize=cv::Size(mParams.filter_closingRatio,mParams.filter_closingRatio);
	kernel=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
	cv::morphologyEx(candidatos_aux,candidatos_aux,cv::MORPH_CLOSE,kernel);
	candidatos = candidatos & candidatos_aux;

	if(this->isDebugEnable()) // Este lo queremos siempre si el debug está activo
	{
		//ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("candidatosVALIDOS.raw"),'w',candidatos);
		cv::imwrite(QString(this->debugPath() + "/candidatosVALIDOS.jpeg").toStdString(),candidatos*255);

	}

	Blobs candidatosBlobs(candidatos,mParams.detection_minBlobSize,mParams.detection_maxBlobSize);


	BlobStats stats;
	int cols = outzc.cols;
	int n_blobs = candidatosBlobs.GetNBlobs();
	QList<QString> listaDefectos;

	cv::Mat debugDefectos(candidatos.rows,candidatos.cols,CV_8U);

	DSI_LOG_3(TR("%1 - Discarding  candidates.").arg(this->name()));

	for (int b=0; b<n_blobs; b++)
	{
		//TODO: relajar los calculos

		stats = candidatosBlobs.GetBlobStats<double>(b,outzc);

		std::vector<cv::Point>points= candidatosBlobs.GetBlobPoints(b);

		double* ptrx = (double*)(outxc.ptr());
		double* ptry = (double*)(outyc.ptr());
		double* ptrz = (double*)(outzc.ptr());
		int xmin_It=int(stats.minx_y)*cols+int(stats.minx);
		int ymin_It=int(stats.miny)*cols+int(stats.miny_x);
		int xmax_It=int(stats.maxx_y)*cols+int(stats.maxx);
		int ymax_It=int(stats.maxy)*cols+int(stats.maxy_x);



		double xcart_min=*(ptrx+xmin_It )*sin( *(ptry+xmin_It));
		double ycart_min=*(ptrx+xmin_It )*cos( *(ptry+xmin_It ) );
		double xcart_max=*(ptrx+ xmax_It)*sin( *(ptry+xmax_It ) );
		double ycart_max=*(ptrx+xmax_It )*cos( *(ptry+xmax_It ) );
		double zcart_max=*(ptrz+xmax_It );
		double zcart_min=*(ptrz+xmin_It);

		double xcart_miny=*(ptrx+ymin_It)*sin( *(ptry+ymin_It));
		double ycart_miny=*(ptrx+ymin_It )*cos( *(ptry+ymin_It) );
		double xcart_maxy=*(ptrx+ymax_It )*sin( *(ptry+ymax_It) );
		double ycart_maxy=*(ptrx+ymax_It)*cos( *(ptry+ymax_It ) );
		double zcart_maxy=*(ptrz+ymax_It );
		double zcart_miny=*(ptrz+ymax_It );
		//DIAMETRO EN XY-XZ
		double diametro1 = std::max( abs(ycart_max-ycart_min),sqrt( (xcart_max-xcart_min) * (xcart_max-xcart_min) + (zcart_max-zcart_min) * (zcart_max-zcart_min)));
		double diametro2 = std::max( abs(ycart_maxy-ycart_miny),sqrt( (xcart_maxy-xcart_miny) * (xcart_maxy-xcart_miny) + (zcart_maxy-zcart_miny) * (zcart_maxy-zcart_miny)));
		double diametro= std::max(diametro1,diametro2)*mParams.diameter_ratio;
		if (diametro>mParams.MaxDiameter*mParams.NebulaThreshold)
		{
			double profundidad_max=0;

			for(int i = int(stats.miny); i<stats.maxy; i++ )
			{
				for(int k = int(stats.minx); k<stats.maxx;k++)
				{
					if (!validPoints.at<uchar>(i,k))
						continue;
					double profundidad= profundidades.at<double>(i,k);
					if(profundidad<120)
					{
						profundidad_max=std::max(profundidad,profundidad_max);
					}
				}

			}
			profundidad_max*=mParams.depth_ratio;
			if(profundidad_max>mParams.MaxDepth*mParams.OrangeThreshold)
			{

				struct defecto newd;
				newd.diametro=diametro;
				newd.profundidad=profundidad_max;
				newd.zona=this->name();


				if (profundidad_max > mParams.MaxDepth*mParams.RedThreshold && diametro > mParams.MaxDiameter*mParams.RedThreshold)
				{
					newd.orange = false;
					mResultTemp = MEAS_HIGH;
					finalResult = false;
					DSI_LOG_1(TR("RED DEFECT IN X: %1 Y: %2").arg(stats.cdm.x()).arg(stats.cdm.y()));

				}
				else
				{
					newd.orange = true;
					DSI_LOG_1(TR("Oranje defect in X: %1 Y: %2").arg(stats.cdm.x()).arg(stats.cdm.y()));


				}
				listaDefectos.append(newd.toString());


			}

		}

	}
	for (int i = 0; i < listaDefectos.size(); i++)
	{
		mResultsTemp.append(listaDefectos.at(i));
		std::cout << "Defecto: " <<  listaDefectos.at(i).toStdString() << std::endl;
	}

	DSI_LOG_3(TR("%1 -  Measurement %2 calculates finished (%3 ms)").arg(this->metaObject()->className()).arg(this->name()).arg(el.elapsed()));
	DSI_LOG_3(TR("%1 -  Measurement %2 result : %3").arg(this->metaObject()->className()).arg(this->name()).arg((finalResult==true) ? "OK" : "NO OK"));


	return calculatesOk();
}

cv::Mat DpiCornerSurface::fixDataPosition(cv::Mat in)
{
	DSI_LOG_3(TR("%1 -Z correction enable:%2 .").arg(this->name()).arg(mZCorrectionEnable));

	if(mZCorrectionEnable)
	{
		DpiPositionCorrector corrector(this->name(),in);
		corrector.setDebugPath(this->debugPath());
		corrector.enableDebug(isDebugEnable());
		if(!corrector.loadFromMeasurementOptions(this->options()) || !corrector.calculateCorrection())
		{
			DSI_LOG_3(TR("%1 - Impossible to make Z correction  .").arg(this->name()).arg(mZCorrectionEnable));

			return in.clone();
		}
		cv::Mat out;
		corrector.fixData(in,out);
		if(this->isDebugEnable() && DEBUG_FULL)
			ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("data_out.raw"),'w',out);
		DSI_LOG_3(TR("%1 -  Z correction finished .").arg(this->name()));

		return out;
	}
	return in.clone();
}


bool DpiCornerSurface::composeMatrix(cv::Mat &original, cv::Mat &destino, int n_filas)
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
bool DpiCornerSurface::composeMatrixC4(cv::Mat &original, cv::Mat &destino, int n_filas)
{
	//final al principio
	if (destino.rows!= original.rows+2*n_filas || destino.cols!=original.cols || destino.type()!= original.type())
		return false;
	memcpy(destino.ptr<_data>(),original.ptr<_data>(original.rows-n_filas), sizeof (_data)*n_filas*original.cols);
	//medio a medio
	memcpy(destino.ptr<_data>(n_filas), original.ptr<_data>(),sizeof (_data)*original.rows*original.cols);
	//principio al final
	memcpy(destino.ptr<_data>(destino.rows-n_filas), original.ptr<_data>(),sizeof (_data)*n_filas*original.cols);

	return true;
}



void DpiCornerSurface::loadOptions()
{
	auto loadDoubleOption = [=](QString option, QString defValue) -> double
	{
		bool ok;
		double value;
		value = this->option(option, defValue).toDouble(&ok);
		if(!ok)
		{
			DSI_LOG_WARNING(TR("%1 - Failed load double option %2. Set to default value: %3")
							.arg(this->metaObject()->className()).arg(option).arg(defValue));
			value = defValue.toDouble();
		}
		return value;
	};

	auto loadIntOption = [=](QString option, QString defValue) -> int
	{
		bool ok;
		int value;
		value = this->option(option, defValue).toInt(&ok);
		if(!ok)
		{
			DSI_LOG_WARNING(TR("%1 - Failed load int option %2. Set to default value: %3")
							.arg(this->metaObject()->className()).arg(option).arg(defValue));
			value = defValue.toInt();
		}
		return value;
	};

	mRmin = loadDoubleOption(OPTION_RMIN,"0");
	mRmax = loadDoubleOption(OPTION_RMAX,"1000");
	mZmin = loadDoubleOption(OPTION_ZMIN,"-1000");
	mZmax = loadDoubleOption(OPTION_ZMAX,"1000");
	minvert_view = loadIntOption(invert,"-1");
	minvert_plane = loadIntOption(OPTION_INVERT_PLANE,"1");
	mPlanox = loadDoubleOption(OPTION_PLANO_X,"-1");
	mPlanoy = loadDoubleOption(OPTION_PLANO_Y,"0");
	mPlanoz = loadDoubleOption(OPTION_PLANO_Z,"-1");

	mPixelSemilla = loadIntOption(OPTION_PIXEL_SEMILLA,"1100");
	mZona = loadIntOption("zone","1");
	mPuntox = loadDoubleOption(OPTION_PUNTO_X,"142");
	mPuntoy = loadDoubleOption(OPTION_PUNTO_Y,"M_PI");
	mPuntoz = loadDoubleOption(OPTION_PUNTO_Z,"21");
	mRectifica = loadIntOption(OPTION_RECTIFICA,"0");
	mSearchSlots = loadIntOption(OPTION_SEARCH_SLOTS,"1");
	mFindHoles   = loadIntOption(OPTION_SEARCH_HOLEs,"0");
	mDpiHoleDetectorConfig = this->option(OPTION_HOLE_CONF);

	mDpiSlotDetectorConfig = this->option(OPTION_SLOT_CONF);
	mDpiFissureDetectorConfig = this->option(OPTION_FISSURE_CONF);

	mDpiCornerDetectorConfig = this->option(OPTION_CORNER_CONF);
	mRedDepth = loadDoubleOption(OPTION_READ_DEPTH,"0.5");
	mLimitDiameter = loadDoubleOption(OPTION_READ_DIAMETER,"0.5");
	mOrangeDepth = loadDoubleOption(OPTION_OR_DEPTH,"0.30");
	mFissureDetection = loadDoubleOption(OPTION_FISSURE_ON,"0");
	mZCorrectionEnable = this->option(OPTION_COORRECTION_ENABLE).compare("true",Qt::CaseSensitive) == 0;
}


void DpiCornerSurface::Rectifica_Imagen(cv::Mat &data,cv::Mat &out, int pixel_inicio_busqueda_arista,int nIgnorePairs,int *initPoints,int* endPoints)
{
	std::vector<cv::Mat> channels;
	cv::split(data,channels);
	//Creación de mapas
	cv::Mat ml = channels[3]; //mapa bruto
	cv::Mat mz = channels[2]; //mapa z
	cv::Mat mx = channels[0]; //mapa x
	cv::Mat my = channels[1]; //mapa y

	cv::Mat ventilado_s;
	cv::Rect zone;

	QVector<double> ox;
	QVector<double> oy;
	cv::Mat cornerMatrix(data.rows,data.cols,CV_8U);
	if (!DpiFindCorner::getRegion(data,zone,mParams.rminCorner,mParams.rmaxCorner,mParams.zminCorner,mParams.zmaxCorner,data.rows/5))
	{
		DSI_LOG_WARNING(TR("%1 - Not valid region found in data").arg(this->metaObject()->className()).arg(this->name()));
		return calculatesNoOk();

	}

	DpiFindCorner findcorner(name(),data,zone,mParams.gradMinValue,mParams.gradMaxValue);

	findcorner.enableDebug(this->isDebugEnable());
	findcorner.setDebugPath(this->debugPath());

	bool find= findcorner.FindCorner();
	if (!find)
	{
		DSI_LOG_WARNING(TR("%1 - Not corner found in data").arg(this->metaObject()->className()).arg(this->name()));
		return calculatesNoOk();
	}

	ventilado_s=findcorner.GetOutColVector();

	//modificamos los mapas para que el disco esté rectificado:

	for(int i =0; i<out.rows;i++)
	{
		int sum = int(ventilado_s.at<double>(i)-300);
		if(sum <0 )
			sum = 0;
		memcpy(out.ptr<_data>(i),data.ptr<_data>(i)+sum,sizeof (_data) * 1000);
	}

}

bool DpiCornerSurface::loadFromXml(QString xmlPath)
{
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml from ") <<xmlPath);
		return false;
	}
	config.SendToLog(true);

	QString ok;
	config.GetParameter("DetectionLimit_mm#DpiCornerSurface",&mParams.detectionLimit_mm,0.07);
	config.GetParameter("DepthFactor#DpiCornerSurface",&mParams.depth_ratio,1);
	config.GetParameter("DiameterFactor#DpiCornerSurface",&mParams.diameter_ratio,1);
	config.GetParameter("FilterHampelWindow#DpiCornerSurface",&mParams.filter_hampelWindow,150);
	config.GetParameter("FilterHampelSigma#DpiCornerSurface",&mParams.filter_hampelSigma,3);
	config.GetParameter("FilterClosingRatio#DpiCornerSurface",&mParams.filter_closingRatio,5);
	config.GetParameter("DetectionMinBlobSize#DpiCornerSurface",&mParams.detection_minBlobSize,5);
	config.GetParameter("DetectionMaxBlobSize#DpiCornerSurface",&mParams.detection_maxBlobSize,40000);
	config.GetParameter("OpenKernel#DpiCornerSurface",&mParams.OpenKernel,5);

	//rectification parameters
	if(mRectifica)
	{
	config.GetParameter("RmaxCorner#DpiCornerSurface",&mParams.rmaxCorner,149);
	config.GetParameter("RminCorner#DpiCornerSurface",&mParams.rminCorner,146.5);
	config.GetParameter("ZmaxCorner#DpiCornerSurface",&mParams.zmaxCorner,37);
	config.GetParameter("ZminCorner#DpiCornerSurface",&mParams.zminCorner,33);

	config.GetParameter("GradMaxValue#DpiCornerSurface",&mParams.gradMaxValue,20);
	config.GetParameter("GradMinValue#DpiCornerSurface",&mParams.gradMinValue,5);
	}
	//Límites de detección
	config.GetParameter("zMaxLimit#DpiCornerSurface",&mParams.zMaxLimit,5);
	config.GetParameter("zMinLimit#DpiCornerSurface",&mParams.zMinLimit,5);
	config.GetParameter("rMaxLimit#DpiCornerSurface",&mParams.rMaxLimit,5);
	config.GetParameter("rMinLimit#DpiCornerSurface",&mParams.rMinLimit,5);

	//pore criterion
	config.GetParameter("MaxDepth#PoreCriterion#DpiCornerSurface",&mParams.MaxDepth,0.5);
	config.GetParameter("MaxDiameter#PoreCriterion#DpiCornerSurface",&mParams.MaxDiameter,0.5);
	bool okb = config.GetParameter("RedThreshold#PoreCriterion#DpiCornerSurface",&mParams.RedThreshold,1);
	okb = config.GetParameter("OrangeThreshold#PoreCriterion#PoreCriterion#DpiCornerSurface",&mParams.OrangeThreshold,0.5);
	okb = config.GetParameter("NebulaThreshold#PoreCriterion#DpiCornerSurface",&mParams.NebulaThreshold,0.25);



	return true;

}

