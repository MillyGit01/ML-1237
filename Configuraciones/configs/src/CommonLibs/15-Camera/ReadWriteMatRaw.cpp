#include "ReadWriteMatRaw.h"
#include <QDebug>
#include <QThread>
#include <errno.h>
#include <03-DSIplusUtil/LogCompose.h>

bool ReadWriteMatRaw::ReadMatRaw(const QString &filename, int indexInFile, cv::Mat *mout)
{
	char header[9];
	int nrows,ncols;
	int index=0;

	FILE* fid=fopen(filename.toLatin1().constData(),"rb");
	for (int count=0; fid == nullptr && count<5;count++)
	{
		QThread::msleep(100);
		DSI_LOG_WARNING(TR("Impossible open raw file ") << filename << ".Retriying...");
		fid=fopen(filename.toLatin1().constData(),"rb");
	}
	if (fid == nullptr)
	{
		DSI_LOG_WARNING(TR("Impossible open raw file %1. Error: %2 (%3).").arg(filename).arg(errno).arg(strerror(errno)));
		return false;
	}
	header[8]='\0';
	while (index<=indexInFile)
	{
		fread(header,1,8,fid);
		if (strcmp(header,"IMG_INFO") != 0)
		{
			DSI_LOG_WARNING(TR("Raw file (%1) hasn't got header info").arg(filename));
			fclose(fid);
			return false;
		}
		fread(&nrows,1,4,fid);
		fread(&ncols,1,4,fid);

		unsigned cv_type,bytes;
		char type[5];
		type[4]=0;
		fread(type,1,4,fid);
		if (strcmp(type,"FL4B")==0)
		{
			cv_type=CV_32FC1;
			bytes=4;
		}
		else if (strcmp(type,"SI4B")==0)
		{
			cv_type=CV_32SC1;
			bytes=4;
		}
		else if (strcmp(type,"UI1B")==0)
		{
			cv_type=CV_8UC1;
			bytes=1;
		}
		else if (strcmp(type,"FL8B")==0)
		{
			cv_type=CV_64FC1;
			bytes=8;
		}
		else if (strcmp(type,"UI2B")==0)
		{
			cv_type=CV_16UC1;
			bytes=2;
		}
		else if (strcmp(type,"F38B")==0)
		{
			cv_type=CV_64FC3;
			bytes=8*3;
		}
		else if (strcmp(type,"F34B")==0)
		{
			cv_type=CV_32FC3;
			bytes=4*3;
		}
		else if (strcmp(type,"F48B")==0)
		{
			cv_type=CV_64FC4;
			bytes=8*4;
		}
		else if (strcmp(type,"F44B")==0)
		{
			cv_type=CV_32FC4;
			bytes=4*4;
		}
		else
		{
			fclose(fid);
			DSI_LOG_WARNING(TR("Raw file type(%1) hasn't been implemented.").arg(type));
			return false;
		}

		if (index<indexInFile)
			fseek(fid,nrows*ncols*bytes,SEEK_CUR);
		else
		{
			mout->release();
//			qDebug() << "cv::Mat refs " << (mout->u ? mout->u->refcount : 0);
			*mout=cv::Mat(nrows,ncols,cv_type);
			for (int irow=0;irow<nrows;irow++)
				fread(mout->ptr(irow),bytes,ncols,fid);
		}
		index++;

	}


	fclose(fid);
	return true;
}

bool ReadWriteMatRaw::ReadMatRaw(const QString &filename, int indexFrom, int indexTo, int indexStep, cv::Mat *mout)
{
	char header[9];
	int nrows,ncols;
	int index=0;

	FILE* fid=fopen(filename.toLatin1().constData(),"rb");
	for (int count=0;fid==NULL && count<5;count++)
	{
		QThread::msleep(100);
		fid=fopen(filename.toLatin1().constData(),"rb");
	}
	if (fid==NULL)
	{
		printf("Error %d - %s\n", errno,strerror(errno));
		return false;
	}
	header[8]='\0';

	*mout=cv::Mat();
	int expected_nrows=(indexTo-indexFrom+indexStep)/indexStep;
	int irow=0;

	while (index<=indexTo)
	{
		int read=fread(header,1,8,fid);
		if (read<8)
			break;
		if (strcmp(header,"IMG_INFO")!=0)
		{
			fclose(fid);
			return false;
		}
		fread(&nrows,1,4,fid);
		fread(&ncols,1,4,fid);

		unsigned cv_type,bytes;
		char type[5];
		type[4]=0;
		fread(type,1,4,fid);
		if (strcmp(type,"FL4B")==0)
		{
			cv_type=CV_32FC1;
			bytes=4;
		}
		else if (strcmp(type,"SI4B")==0)
		{
			cv_type=CV_32SC1;
			bytes=4;
		}
		else if (strcmp(type,"UI1B")==0)
		{
			cv_type=CV_8UC1;
			bytes=1;
		}
		else if (strcmp(type,"FL8B")==0)
		{
			cv_type=CV_64FC1;
			bytes=8;
		}
		else if (strcmp(type,"UI2B")==0)
		{
			cv_type=CV_16UC1;
			bytes=2;
		}
		else if (strcmp(type,"F38B")==0)
		{
			cv_type=CV_64FC3;
			bytes=8*3;
		}
		else if (strcmp(type,"F34B")==0)
		{
			cv_type=CV_32FC3;
			bytes=4*3;
		}
		else if (strcmp(type,"F48B")==0)
		{
			cv_type=CV_64FC4;
			bytes=8*4;
		}
		else if (strcmp(type,"F44B")==0)
		{
			cv_type=CV_32FC4;
			bytes=4*4;
		}
		else
		{
			fclose(fid);
			DSI_LOG_WARNING(TR("Raw file type %1 hasn't been implemented.").arg(type));
			return false;
		}

		if (index>=indexFrom && ((index-indexFrom) % indexStep==0))
		{
			if (mout->empty())
				*mout=cv::Mat(expected_nrows,ncols,cv_type);

			if (irow<expected_nrows)
			{
				fread(mout->ptr(irow),bytes,ncols,fid);
				irow++;
			}
		}
		else
			fseek(fid,nrows*ncols*bytes,SEEK_CUR);
		index++;

	}

	mout->resize(irow);
	fclose(fid);
	return true;
}

bool ReadWriteMatRaw::WriteMatRaw(const QString &filename, char mode_a_or_w, const cv::Mat &m_in, float sleepPercent)
{
	char mode[]="-b";
	char text[]="IMG_INFO";
	mode[0]=mode_a_or_w;
	FILE* fid = fopen(filename.toLatin1().constData(),mode);
	if (fid == nullptr)
	{
		DSI_LOG_WARNING(TR("Impossible open raw file %1. Error: %2 (%3).").arg(filename).arg(errno).arg(strerror(errno)));
		return false;
	}

	fwrite(text,1,8,fid);

	int rows_coded=m_in.rows;
	int cols_coded=m_in.cols;
	fwrite(&rows_coded,sizeof(int),1,fid);
	fwrite(&cols_coded,sizeof(int),1,fid);

	char type[]="XXXX";
	switch (m_in.type())
	{
	case CV_32FC1:
		strcpy(type,"FL4B");
		break;
	case CV_32SC1:
		strcpy(type,"SI4B");
		break;
	case CV_8UC1:
		strcpy(type,"UI1B");
		break;
	case CV_16UC1:
		strcpy(type,"UI2B");
		break;
	case CV_64FC1:
		strcpy(type,"FL8B");
		break;
	case CV_64FC3:
		strcpy(type,"F38B");
		break;
	case CV_32FC3:
		strcpy(type,"F34B");
		break;
	case CV_64FC4:
		strcpy(type,"F48B");
		break;
	  case CV_32FC4:
		strcpy(type,"F44B");
		break;
	default:
		fclose(fid);
		return false;
	}

	fwrite(type,1,4,fid);

	sleepPercent = std::max<float>(std::min<float>(sleepPercent / 100.0,1.0),0.1);
	int rowsToSleep = sleepPercent * m_in.rows;
	int rowsToNextSleep = 0;
	for (int i_row=0; i_row<m_in.rows ;i_row++, rowsToNextSleep++)
	{
		fwrite(m_in.ptr(i_row),1,m_in.step[0],fid);
		if(rowsToNextSleep == rowsToSleep)
		{
			QThread::msleep(50);
			rowsToNextSleep = 0;
		}
	}
	fclose(fid);
	return true;

}

bool ReadWriteMatRaw::WriteMatRaw(const QString& filename, char mode_a_or_w, const cv::Mat& min, bool do_it)
{
	if(do_it)
		return ReadWriteMatRaw::WriteMatRaw(filename,mode_a_or_w,min);
	else
		return false;
}

template<typename T>
bool ReadWriteMatRaw::ReadMatTxt(const QString &filename,int rowStart,int rowEnd,int colStart, int colEnd, cv::Mat *mout)
{
	return false;

	if (typeid(T)==typeid(int))
	{
		*mout=cv::Mat(rowEnd-rowStart+1,colEnd-colStart+1,CV_32SC1);
	}
	else if (typeid(T)==typeid(float))
	{
		*mout=cv::Mat(rowEnd-rowStart+1,colEnd-colStart+1,CV_32FC1);
	}
	else
	   return false;

	FILE* fid=fopen(filename.toLatin1().constData(),"r");
	if (fid==NULL)
		return false;

	char line[4096];
	bool isOk=true;
	for (int iline=0;iline<=rowEnd;iline++)
	{
		fgets(line,4096,fid);
		if (iline>=rowStart)
		{

		}
	}
	fclose(fid);
	return isOk;
}

template bool ReadWriteMatRaw::ReadMatTxt<float>(const QString &filename,int rowStart,int rowEnd, int colStart, int colEnd, cv::Mat *mout);
template bool ReadWriteMatRaw::ReadMatTxt<int>(const QString &filename,int rowStart,int rowEnd, int colStart, int colEnd, cv::Mat *mout);

