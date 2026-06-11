#include "DpiFissureDetector.h"
#include <DpiCommon/DpiFindCorner.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <02-AuxFunctions/HampelFilterVariant.h>
#include <QElapsedTimer>
#include <vector>
#include <Blobs.h>
#include <DpiCommon.h>
#include <math.h>
#include "Defines.h"


bool DpiFissureDetector::detect()
{
	if(!splitFilterData())
		return false;
	searchFissuresExec();
	return true;
}

bool DpiFissureDetector::splitFilterData()
{
	//-->clonar los datos de entrada
	cv::Mat data;
	data = mInData.clone();
	//--> buscar la arista que se quiere inspeccionar
	cv::Rect zone;
	cv::Mat cornerMatrix(data.rows,data.cols,CV_8U);
	if (!DpiFindCorner::getRegion(data,zone,mParams.rminCorner,mParams.rmaxCorner,mParams.zminCorner,mParams.zmaxCorner,int(data.rows/5)))//20,24
	{
		DSI_LOG_WARNING(TR("%1 - Not valid region found in data").arg(this->metaObject()->className()).arg(this->mMeasName));
		return false;

	}

	DpiFindCorner findcorner(this->mMeasName,data,zone,mParams.gradMinValue,mParams.gradMaxValue);

	findcorner.enableDebug(mParams.debug);
	findcorner.setDebugPath(this->debugPath());

	bool find= findcorner.FindCorner();
	if (!find)
		DSI_LOG_WARNING(TR("%1 - Not corner found in data").arg(this->metaObject()->className()).arg(this->mMeasName));


	cv::Mat outColVector = findcorner.GetOutColVector();
    if(mParams.debug && DEBUG_FULL)
			ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD1-arista_superior.raw"),'w',outColVector);
	//----> Recortar zona deseada
		//calcular máximo y mínimo de la arista
	double minVal;
	double maxVal;
	cv::minMaxLoc(outColVector,&minVal,&maxVal);
		//recortar por el margen
	int minPixel = std::round(minVal+mParams.infLimit);
	int maxPixel = std::round(maxVal + mParams.supLimit);
	cv::Rect roi(minPixel,0,maxPixel-minPixel,mInData.rows);
	mROI = roi;
	std::vector<cv::Mat> channels;
	cv::split(mInData,channels);
	//Creación de mapa
	mRadiusCoord = channels[0];
	mAngleCoord = channels[1];
	mDepthCoord = channels[2];
	mSensorCoord = channels[3];
	cv::Mat filteredIm(mDepthCoord.rows,mDepthCoord.cols,CV_64F);
	cv::Mat binIm(mDepthCoord.rows,mDepthCoord.cols,CV_8U);
	cv::Rect inspectionZone(minPixel,0,maxPixel-minPixel,mDepthCoord.rows);
	data=mDepthCoord(inspectionZone).clone();
	//--> binarizar la zona
	if(mParams.method == GRAD)
	{
		DpiFindCorner::CalculateGrad(mDepthCoord,filteredIm,mParams.gradKernelSize,mParams.gradKernelSize);
		binIm = filteredIm > mParams.binGradThreshole;
	}
	if(mParams.method == HAM)
	{
		HampelFilterVariant hampelFilter(mParams.hampelWindow,mParams.hampelSigma);
		cv::transpose(filteredIm,filteredIm);
		cv::transpose(mDepthCoord,mDepthCoord);
		for(int i=0; i<mDepthCoord.rows;i++)
			hampelFilter.Apply(mDepthCoord.ptr<double>(i),mDepthCoord.cols,filteredIm.ptr<double>(i));
		cv::transpose(filteredIm,filteredIm);
		cv::transpose(mDepthCoord,mDepthCoord);
		binIm = (mDepthCoord-filteredIm)>mParams.binHamThreshole;
	}
    if(mParams.debug && DEBUG_FULL)
	{
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD2-imagen_binaria.raw"),'w',binIm);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD3-imagen_binaria_recortada.raw"),'w',binIm(inspectionZone).clone());
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD4-imagen_filtrada.raw"),'w',filteredIm);
	}
	//--> filtrar masas de puntos con menos de tres pixeles en alguna direccion
	if (mParams.filtSmallMass)
	{
		cv::Size  ksize=cv::Size(3,3);
		cv::Mat kernel=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
		cv::morphologyEx(binIm,binIm,cv::MORPH_OPEN,kernel);
		//y se recupera el tamaño original:
		ksize=cv::Size(3,3);
		kernel=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
		cv::morphologyEx(binIm,binIm,cv::MORPH_CLOSE,kernel);
		//aumentar el tamaño de los defectos para que los pixeles de la frontera esten dentro del disco
		ksize=cv::Size(5,5);
		kernel=cv::getStructuringElement(cv::MORPH_ELLIPSE,ksize);
		cv::morphologyEx(binIm,binIm,cv::MORPH_DILATE,kernel);
	}
	mFilteredData = binIm.clone();
    if(mParams.debug && DEBUG_FULL)
	{
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD5-imagen_binaria_2.raw"),'w',binIm);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD6-imagen_binaria_recortada_2.raw"),'w',binIm(inspectionZone).clone());
	}
	return  true;

}

void DpiFissureDetector::searchFissuresExec()
{
	QElapsedTimer el;
	el.start();
	std::vector<cv::Mat> channels;

	cv::Mat dataCart = mInData.clone();
	cv::split(dataCart,channels);
	DSI_LOG_1_IF(mParams.debug,TR("%1 - Measurement: %2. Starting the searching of blobs").arg(this->metaObject()->className()).arg(this->mMeasName));


	cv::Mat filteredDataCropped = mFilteredData(mROI).clone();
	cv::Mat sensorCoorCropped = mSensorCoord(mROI).clone();

	//ignore points
	if (mParams.ignorePoints)
	{
		for(auto rebaje : mIgnorePoints)
		{
			int inicioRebajex = 0;// std::max(rebajes[i].x-inicioGross.x()-inicioPrecisse.x(),0);
			int rebajewitdh =  filteredDataCropped.cols;//std::min(rebajes[i].width,candidatos.cols-inicioRebajex-1);
			int rebajeheight;
			if (rebaje.y+rebaje.height<filteredDataCropped.rows)
				rebajeheight = rebaje.height;
			else
				rebajeheight = filteredDataCropped.rows-rebaje.y;

			cv::Rect rebajes_rect(inicioRebajex,rebaje.y,rebajewitdh,rebajeheight);

			filteredDataCropped(rebajes_rect).setTo(0);
		}
	}




	Blobs  fissureCandidates(filteredDataCropped/255,mParams.minBlobSize,mParams.maxBlobSize);
	cv::Mat validCoords(filteredDataCropped.rows,filteredDataCropped.cols,CV_8UC1);
	validCoords = sensorCoorCropped > 10000;
	fissureCandidates.setValidCoords(validCoords);
	fissureCandidates.setFilterValidPoints(true);
	int blobCount = fissureCandidates.GetNBlobs();
	BlobStats stats;
	int cols = mDepthCoord(mROI).cols;
    if(mParams.debug && DEBUG_FULL)
	{
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD10-outx.raw"),'w',channels[0]);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD11-outy.raw"),'w',channels[1]);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD12-outz.raw"),'w',channels[2]);

		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD10-outxr.raw"),'w',channels[0](mROI).clone());
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD11-outyr.raw"),'w',channels[1](mROI).clone());
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD12-outzr.raw"),'w',channels[2](mROI).clone());

		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD7-imagen_binaria_recortada_3.raw"),'w',filteredDataCropped);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD8-imagen_binaria_3.raw"),'w',mFilteredData);
		ReadWriteMatRaw::WriteMatRaw(QString().append(this->debugPath()).append("FD9-imagen_blobs.raw"),'w',fissureCandidates.GetBlobImage());
	}
	//sacar imagen de los Blobs candidatos aquí

	for (int bIt = 0; bIt < blobCount; bIt++)
	{
		 DpiPore::Clasification poreClasification;

		DpiPore pore(bIt+1,mParams.poreCriterion);
		pore.setDepthOffset(0);
		pore.setDiameterOffset(0);

		stats = fissureCandidates.GetBlobStats<double>(bIt,mDepthCoord(mROI).clone());

		std::vector<cv::Point>blobPoints= fissureCandidates.GetBlobPoints(bIt);

		double xcart_max = channels[2](mROI).at<double>(stats.maxx_y,stats.maxx);
		double xcart_min = channels[2](mROI).at<double>(stats.minx_y,stats.minx);
		double zcart_max = channels[0](mROI).at<double>(stats.maxx_y,stats.maxx);
		double zcart_min = channels[0](mROI).at<double>(stats.minx_y,stats.minx);
		double ycart_min = channels[1](mROI).at<double>(stats.miny,stats.miny_x)*2*M_PI*(xcart_max+xcart_min)/2;
		double ycart_max = channels[1](mROI).at<double>(stats.maxy,stats.maxy_x)*2*M_PI*(xcart_max+xcart_min)/2;

		//DIAMETRO EN XY
		double diameterx = abs(ycart_max-ycart_min);
		double diametery = abs(xcart_max-xcart_min);
		double diameter= std::max(diameterx,diametery);
		double depth = std::max(diameterx,abs(zcart_max-zcart_min));

		if(abs(stats.maxy-stats.miny)<3 || abs(stats.maxx-stats.minx)<3)
			continue;
		pore.setDiameter(diameter);
		pore.setDepth(-depth);

		if(pore.diameterClasification() < DpiPore::ORANGE)        // Si el defecto en díametro es más pequeño que lo estipulado como naranaja no hace falta mirar la profundidad
		{
			continue;                                           // Se continúa con el siguiente poro
		}
		else
		{
			poreClasification = pore.poreClasification();
		}
		if(poreClasification == DpiPore::RED)
		{
			DSI_LOG_1_IF(mParams.debug,TR("%1 - Measurement: %2. Red defect found with radius: %3 mm and depth: %4 mm, position x: %5 y:%6")
						 .arg(this->metaObject()->className()).arg(mMeasName).arg(pore.diameter()).arg(pore.depth()).arg(stats.cdm.x()).arg(stats.cdm.y()));
			mRedDefects.append(pore);
		}
		else if(poreClasification == DpiPore::ORANGE)
		{
			mOrangeDefects.append(pore);
		}
		else if(poreClasification == DpiPore::GREEN)
		{
			mGreenPores.append(pore);
			continue;
		}
	}



}

QStringList DpiFissureDetector::getRedResults()
{
	QStringList results;
	for(auto pore : mRedDefects)
	{
		results.append(pore.generateXml(mMeasName,"Fissure"));
	}
	return results;
}

QStringList DpiFissureDetector::getOrangeResults()
{
	QStringList results;
	for(auto pore : mOrangeDefects)
	{
		results.append(pore.generateXml(mMeasName,"Fissure"));
	}
	return results;
}

bool DpiFissureDetector::loadFromXml(QString xmlPath)
{
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml from ") <<xmlPath);
		return false;
	}
	config.SendToLog(true);

	QString ok;
	config.GetParameter("infLimit#DpiFissureDetector",&mParams.infLimit,10);
	config.GetParameter("supLimit#DpiFissureDetector",&mParams.supLimit,20);
	config.GetParameter("fissureOnly#DpiFissureDetector",&mParams.fissureOnly,0);
	config.GetParameter("method#DpiFissureDetector",&mParams.method,GRAD);
	config.GetParameter("minNumPix#DpiFissureDetector",&mParams.minBlobSize,10);
	config.GetParameter("maxNumPix#DpiFissureDetector",&mParams.maxBlobSize,100000);
	config.GetParameter("gradKernelSize#DpiFissureDetector",&mParams.gradKernelSize,10);
	config.GetParameter("hampelWindow#DpiFissureDetector",&mParams.hampelWindow,150);
	config.GetParameter("RminCorner#DpiFissureDetector",&mParams.rminCorner,146.5);
	config.GetParameter("RmaxCorner#DpiFissureDetector",&mParams.rmaxCorner,149);
	config.GetParameter("ZmaxCorner#DpiFissureDetector",&mParams.zmaxCorner,37);
	config.GetParameter("ZminCorner#DpiFissureDetector",&mParams.zminCorner,33);

	config.GetParameter("GradMaxValue#DpiFissureDetector",&mParams.gradMaxValue,80);

	config.GetParameter("GradMinValue#DpiFissureDetector",&mParams.gradMinValue,10);

	config.GetParameter("MaxDiameter#PoreCriterion#DpiFissureDetector",&mParams.poreCriterion.maxDiameter,2);
	config.GetParameter("MaxDepth#PoreCriterion#DpiFissureDetector",&mParams.poreCriterion.maxDepth,0.5);
	config.GetParameter("RedThreshold#PoreCriterion#DpiFissureDetector",&mParams.poreCriterion.redThreshold,1);
	config.GetParameter("OrangeThreshold#PoreCriterion#DpiFissureDetector",&mParams.poreCriterion.orangeThreshold,0.5);
	config.GetParameter("NebulaThreshold#PoreCriterion#DpiFissureDetector",&mParams.poreCriterion.nebulaThreshold,0.2);



	return true;
}
