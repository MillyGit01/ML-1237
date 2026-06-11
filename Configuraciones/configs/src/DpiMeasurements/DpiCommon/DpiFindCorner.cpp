#include "DpiFindCorner.h"
#include <QPoint>
#include <03-DSIplusUtil/MathUtil.h>
#include <02-AuxFunctions/SavGolayFilter.h>
#include <02-AuxFunctions/HampelFilterVariant.h>
#include <03-DSIplusUtil/LogCompose.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <QFile>
#include <04-Xml/procesaconfiguracionxml.h>
#include <DpiCommon.h>
#include <03-DSIplusUtil/AuxFn.h>
#include "Defines.h"


bool DpiFindCorner::FindCorner()
{
	if(!FindCorner(mInData,mInRegion,mMinValue,mMaxValue,mOutPoints,mParams,mOutColVector,&mCornerMatrix))
		return false;
	int added = int(mInData.rows/5);
	for (QPoint p : mOutPoints)
	{
		mox.append(p.x());
		moy.append(p.y());
	}
	QVector<double> mox_s(mox.length());
	if (mParams.smoothCorner)
	{

		if(mox.length() < 40) //TODO: poner como parámetro
		{
			DSI_LOG_WARNING(TR("Not enough corner points in  data"));
			return false;
		}
		int golWindow;
		if(int(mox.length()/20)%2==0)   //ARREGLAR ESTO PARA QUE VALGA PARA TODOS LOS TAMAÑOS
			golWindow = int(mox.length()/20)+1;
		else
			golWindow = int(mox.length()/20);


		SavGolayFilter<double> golfventilado(golWindow,2);
		golfventilado.Apply(mox.data(),mox.length(),mox_s.data());
        if(mParams.debug && DEBUG_FULL)
		{
			QFile fid(mParams.debug_filePath+ "/mox_s.txt");
			QFile::OpenModeFlag flags = (false)?QFile::Append:QFile::WriteOnly;
			if(!fid.open(flags))
			{
				LogManager::factoryLogManager()->EscribirTexto((TR("Opening file")+DOSPTOS_COMILLAS_INICIO+mParams.debug_filePath+ "/mox_s.txt"+COMILLAS_FIN).toStdString(), LogManager::log_warning, true);
			}
			QString linea("%1 \n");
			for(auto pto : mox_s)
				fid.write(linea.arg(pto).toLatin1());
			fid.close();
		}
	}
	else
	{
		mox_s = mox;
	}
		mOutColVector=-1*cv::Mat::ones(mInData.rows,1,CV_64F);


		//cv::Mat colVectorAux=-1*cv::Mat::ones(mInData.rows+2*added,1,CV_64F);
		if(mOutPoints.isEmpty())
			return false;
		QPointF antPoint = QPointF(mox_s[0],moy[0]);

		for(int i=0; i<mox_s.length();i++)
		{
			mOutColVector.at<double>(moy[i],0) = mox_s[i];
			for (int row = antPoint.y(); row < moy[i];row++ )
			{
				mOutColVector.at<double>(row,0) = (antPoint.x()+mox_s[i])/2;
			}
			antPoint = QPointF(mox_s[i],moy[i]);
		}
		double vectorV=mOutColVector.at<double> (mOutColVector.rows-1,0);
		double vectorV2=mOutColVector.at<double> (mOutColVector.rows-2,0);
		double vectorV3=mOutColVector.at<double> (0,0);
		if (mOutColVector.at<double> (mOutColVector.rows-1,0) < 0)
			mOutColVector.at<double> (mOutColVector.rows-1,0) = mOutColVector.at<double> (mOutColVector.rows-2,0);
		if (mOutColVector.at<double> (0,0) < 0)
			mOutColVector.at<double> (0,0) = mOutColVector.at<double> (1,0);

		vectorV=mOutColVector.at<double> (mOutColVector.rows-1,0);
		vectorV2=mOutColVector.at<double> (mOutColVector.rows-2,0);
		vectorV3=mOutColVector.at<double> (0,0);
		if(mOutColVector.ptr()!=nullptr)
		{

			double median = Median(mOutColVector.ptr<double>(),mOutColVector.cols*mOutColVector.rows);
			for(int i=0; i<mOutColVector.rows;i++)
			{
				if(abs(mOutColVector.at<double>(i,0)-median)>mParams.maxCornerDesviation) //TODO: poner como parámetro
				{
					mOutColVector.at<double>(i,0)=median;
				}
			}
            if(mParams.debug && DEBUG_FULL)
				ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("/FindCornerCorner1.raw"),'w',mOutColVector);

			cv::Mat colVectorExpanded(mOutColVector.rows+2*added,mOutColVector.cols,mOutColVector.type());
			DpiCommon::composeMatrix(mOutColVector,colVectorExpanded,added);

			cv::Mat outColVector_s(colVectorExpanded.rows,colVectorExpanded.cols,colVectorExpanded.type());
			HampelFilterVariant hampelFilter(int(mOutColVector.cols*mOutColVector.rows/10),1.5);
			hampelFilter.Apply(colVectorExpanded.ptr<double>(),colVectorExpanded.rows,outColVector_s.ptr<double>());
			//golfventilado.Apply(colVectorExpanded.ptr<double>(),colVectorExpanded.rows*colVectorExpanded.cols,outColVector_s.ptr<double>());
			memcpy(mOutColVector.ptr(), outColVector_s.ptr(added), sizeof (double)*mOutColVector.rows*mOutColVector.cols);


			//mOutColVector=outColVector_s.clone();
            if(mParams.debug && DEBUG_FULL)
				ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("/FindCornerCorner_s.raw"),'w',mOutColVector);
		}
		else
			return false;

		mox=mox_s;

        if(mParams.debug && DEBUG_FULL)
		{
			QFile fid(mParams.debug_filePath+ "/mox.txt");
			QFile::OpenModeFlag flags = (false)?QFile::Append:QFile::WriteOnly;
			if(!fid.open(flags))
			{
				LogManager::factoryLogManager()->EscribirTexto((TR("Opening file")+DOSPTOS_COMILLAS_INICIO+mParams.debug_filePath+ "/mox.txt"+COMILLAS_FIN).toStdString(), LogManager::log_warning, true);
			}
			QString linea("%1\n");
			for(auto pto : mox)
				fid.write(linea.arg(pto).toLatin1());
			fid.close();
			ReadWriteMatRaw::WriteMatRaw(QString().append(mParams.debug_filePath).append("/FindCornerCorner.raw"),'w',mOutColVector);
		}

	return  true;
}

bool DpiFindCorner:: FindCorner(const cv::Mat &inData, const cv::Rect &inRegion, double minValue, double maxValue, QVector<QPoint>&outPoints, Params params, cv::Mat &outColVector, cv::Mat* outCornerMatrix)
{
	std::vector<cv::Mat> channels;
	cv::split(inData,channels);
	//Creación de mapa
	cv::Mat map = channels[params.channel]; //mapa bruto
	cv::Mat grad(map.rows,map.cols,CV_64F);
	if(!CalculateGrad(map,grad,params.hHalfSize,params.vSize))
		return false;


	if (params.doubleConv)
	{
		cv::Mat grad2(grad.rows,grad.cols,CV_64F);
		if( !CalculateGrad(grad,grad2,params.hHalfSize,params.vSize))
			return false;
		grad=grad2.clone();
	}
    if(params.debug && DEBUG_FULL)
		ReadWriteMatRaw::WriteMatRaw(QString().append(params.debug_filePath).append("/FindCornerGrad.raw"),'w',grad);

	int maxrow = std::min(inRegion.y+inRegion.height,map.rows);
	int maxcol = std::min(inRegion.x+inRegion.width,map.cols);


	//if (outCornerMatrix)
	//*outCornerMatrix = (abs(grad) > minValue & abs(grad) < maxValue) * 0x01;

	for (int r = inRegion.y;r<maxrow;r++)
	{
		double maxGradValue = 0;
		int col = -1;
		double value;
		for(int c=inRegion.x;c<maxcol;c++)
		{
			value = abs(grad.at<double>(r,c));
			if (value > minValue && value < maxValue)
			{
				if (value > maxGradValue)
				{
					maxGradValue=value;
					col=c;
				}
			}

		}
		if(col>-1)
		{
			outPoints.append(QPoint(col,r));
		}



	}

    if(params.debug && DEBUG_FULL)
	{
		QFile fid(params.debug_filePath+ "/outPoints.txt");
		QFile::OpenModeFlag flags = (false)?QFile::Append:QFile::WriteOnly;
		if(!fid.open(flags))
		{
			LogManager::factoryLogManager()->EscribirTexto((TR("Opening file")+DOSPTOS_COMILLAS_INICIO+params.debug_filePath+ "/outPoints.txt"+COMILLAS_FIN).toStdString(), LogManager::log_warning, true);
		}
		QString linea("%1 %2 \n");
		for(auto pto : outPoints)
			fid.write(linea.arg(pto.x()).arg(pto.y()).toLatin1());
		fid.close();
	}
	if (outPoints.isEmpty())
	{
		DSI_LOG_WARNING(TR("Doesn't find corner points in  data"));
		return false;
	}
	else
		return true;
}

bool DpiFindCorner::CalculateGrad(const cv::Mat &inMatrix,cv::Mat &outGrad, int hHalfSize, int vSize)
{
	cv::Mat Kernel(hHalfSize*2,vSize,CV_64F);
	GetDevKernel(hHalfSize,vSize,Kernel);
	//Kernel={-1, -1, -1, -1, -1, -1, -1, 1, 1, 1, 1, 1, 1, 1};

	bool ok = convolve1D((double*)inMatrix.ptr(),(double*)outGrad.ptr(),outGrad.cols*outGrad.rows,(double*)Kernel.ptr(),Kernel.cols);
	return ok;
}
void DpiFindCorner::GetDevKernel(int inHHalfsize, int inVsize, cv::Mat &outKernel)
{
	cv::Mat auxKernel;
	auxKernel=cv::Mat::ones(inVsize,inHHalfsize,outKernel.type());
	std::vector<cv::Mat> matrix = {
		-1*auxKernel,
		auxKernel,
	};
	cv::hconcat(matrix,outKernel);
}

bool DpiFindCorner::getRegion(const cv::Mat &inData, cv::Rect &outRegion, qreal rmin, qreal rmax,qreal zmin,qreal zmax,int step)
{

	if(inData.empty())
	{
		DSI_LOG_WARNING(TR("%1 - input data empty").arg(Q_FUNC_INFO));
		return false;
	}

	cv::Mat kIn = inData.clone();
	//QUITAR
	std::vector<cv::Mat> channelsOut;
	cv::split(kIn,channelsOut);
	cv::Mat outz(kIn.rows,kIn.cols,CV_64F);
	cv::Mat outx(kIn.rows,kIn.cols,CV_64F);
	cv::Mat outy(kIn.rows,kIn.cols,CV_64F);
	outx=channelsOut[0];
	outy=channelsOut[1];
	outz=channelsOut[2];


	int minc = kIn.cols;
	int maxc = 0;

	for(int r= 0; r < kIn.rows; r+=step)
	{
		double* line = kIn.ptr<double>(r);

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
	}
        if(minc>maxc)
        {

            DSI_LOG_WARNING(TR("%1 - Not valid region found in data (max<min)").arg(Q_FUNC_INFO));
            return false;
        }

		outRegion=cv::Rect(minc,0,maxc-minc,kIn.rows);

		return true;

}
bool DpiFindCorner::GetOutPointsXY(QVector<double> &outx, QVector<double> &outy)
{
	if(mox.isEmpty() || moy.isEmpty())
	{
		DSI_LOG_WARNING(TR("corner points vector is empty."));
		return false;
	}
	else
	{

		outx=mox;
		outy=moy;
        if(mParams.debug  && DEBUG_FULL)
		{
			QFile file(mParams.debug_filePath+"/puntos.txt");

			if(file.open(QIODevice::WriteOnly))
			{
				for(int point = 0; point< outx.length();point ++)
				{
					QString pointStr = QString("%1 %2\n").arg(outx.at(point)).arg(outy.at(point));
					file.write(pointStr.toStdString().c_str());
				}
				file.close();
			}
		}
		return true;
	}

}

bool DpiFindCorner::loadFromXml(QString xmlPath)
{
	CProcesaConfiguracionXml config;
	if(config.LoadFile(xmlPath))
	{
		DSI_LOG_WARNING(this->metaObject()->className() << TR(" - Impossible load xml from ") <<xmlPath);
		return false;
	}

    return true;
}
