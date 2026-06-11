/****************************************************************************
* Copyright (c) 2021  DSI PLUS                                              *
*                                                                           *
* All rights reserved.                                                      *
*                                                                           *
* Redistribution and use in source and/or binary forms, with or without     *
* modification, are NOT permitted without specific prior written permission.*
*                                                                           *
* Redistributions in binary form must reproduce the above copyright	        *
* notice, this list of conditions and the following disclaimer in the       *
* documentation and/or other materials provided with the distribution.      *
*                                                                           *
* Neither the name of DSI+ nor the names of its contributor                 *
* may be used to endorse or promote products derived from this              *
* software without specific prior written permission.                       *
*                                                                           *
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS       *
* "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT         *
* LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR     *
* A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT      *
* OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,     *
* SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT           *
* LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,     *
* DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON         *
* ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR        *
* TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF        *
* THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH      *
* DAMAGE.                                                                   *
 ****************************************************************************/

/**
 * @file AtScanBase.cpp
 * @author Daniel Pérez García
 * @date 2020/05/20
 */
#include "AtScanBase.h"

// Librerías DSI
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <15-Camera/ReadWriteMatRaw.h>
#include <QFile>
#include <QDir>
#include <QElapsedTimer>
#include <QDomDocument>


#define TAG_SCAN "ScanFile"
#define TAG_NAME "Name"
#define TAG_TYPE "Type"
#define TAG_TURN_RESOLUTION "TurnResolution"
#define TAG_PROFILE_RESOLUTION "ProfileResolution"
#define TAG_DC2 "DC2"
#define TAG_DC1 "DC1"
#define TAG_DC0 "DC0"
#define TAG_DATE "Date"
#define TAG_DC2_DATA_TYPE "DataFormat"

AtScanBase::AtScanBase(QString name, QString type, ulong profileResolution)
	: DSIscanConcurrent(name,type), mProfileResolution(profileResolution)
{
	DSI_LOG_1(TR("AtScanBase with name: %1 (type: %2 - Profile resolution: %3) created.").arg(name).arg(type).arg(profileResolution));
}

AtScanBase::~AtScanBase()
{
	DSI_LOG_1(TR("%1 - Scan with name %2 deleted").arg(this->metaObject()->className()).arg(this->name()));
}

void AtScanBase::addFrame(AtFrameData frame)
{
	QMutexLocker locker(&mMutex);
	// Si no tiene frames se inicia el hilo  de cálculos
	if(!mFrames.count())
		this->start();
	mFrames.append(frame);
	//DSI_LOG_1(TR("Frame added to AtScan %1").arg(mName));
}

AtFrameData AtScanBase::takeFrame()
{
	AtFrameData frame;
	QMutexLocker locker(&mMutex);
	if(mFrames.count())
	{
		frame = mFrames.takeFirst();
		//DSI_LOG_1(TR("Frame taked from AtScan %1").arg(mName));
	}
	return frame;
}

void AtScanBase::clearFrames()
{
	QMutexLocker locker(&mMutex);
	mFrames.clear();
	DSI_LOG_1(TR("Frames AtScan %1 cleared!").arg(mName));
}


bool AtScanBase::loadScan(QString path)
{
	QElapsedTimer el;
	el.start();

	CProcesaConfiguracionXml xml;
	if(!path.endsWith(".scan"))
	{
		DSI_LOG_WARNING(TR("%1 - Scan file extension has to be \".scan \"").arg(this->metaObject()->className()));
		return false;
	}
	if(!xml.LoadFile(path))
	{
		bool ok = true;
		QString date, dc0, dc1, dc2;
		int dataType;

		ok &= xml.GetParameter(TAG_PROFILE_RESOLUTION + QString("#") + TAG_SCAN, &this->mProfileResolution,0);
		ok &= xml.GetParameter(TAG_DC2 + QString("#") + TAG_SCAN, &dc2);

		ok &= xml.GetParameter(TAG_DC2_DATA_TYPE + QString("#") + TAG_SCAN, &dataType,0);   // TODO: Provisional hasta cambiar todo a floats
		xml.GetParameter(TAG_DC1 + QString("#") + TAG_SCAN, &dc1);
		xml.GetParameter(TAG_DC0 + QString("#") + TAG_SCAN, &dc0);

		QString dataFormat;
		xml.GetParameter(TAG_DC0 + QString("#") + TAG_SCAN, &dataFormat);
		ok &= xml.GetParameter(TAG_DATE + QString("#") + TAG_SCAN, &date);


		if(!ok)
		{
			DSI_LOG_WARNING(TR("%1 - Impossible load scan. Some tag is wrong or missing").arg(this->metaObject()->className()));
			return false;
		}

		if(!scanFileDataToLoad(&xml))
		{
			DSI_LOG_WARNING(TR("%1 - Impossible load scan. Some tag is wrong or missing in derivate class").arg(this->metaObject()->className()));
			return false;
		}
		this->mCreatedDate = QDateTime::fromString("yyyy-MM-dd_hh.mm.ss.zzz");


		QFileInfo info(path);
		QStringList absPath = path.split("/");
		absPath.removeLast();

		QString datapath = absPath.join("/") + "/" + dc2;
		if(!dc2.isEmpty() && !ReadWriteMatRaw::ReadMatRaw(datapath,0,&mData))
		{
			DSI_LOG_WARNING(TR("Impossible load data  to scan  %1 data from %2").arg(mName).arg(datapath));
			return false;
		}
		if(mData.type() != dataType)
			mData.convertTo(mData,dataType);  //TODO: Provisional. La idea es que los datos vengan directamente en float


		datapath = absPath.join("/") + "/" + dc1;
		if(!dc1.isEmpty() && !ReadWriteMatRaw::ReadMatRaw(datapath,0,&mData1))
		{
			DSI_LOG_WARNING(TR("Impossible load data  to scan  %1 data from %2").arg(mName).arg(datapath));
			return false;
		}

		datapath = absPath.join("/") + "/" + dc0;
		if(!dc0.isEmpty() && !ReadWriteMatRaw::ReadMatRaw(datapath,0,&mData0))
		{
			DSI_LOG_WARNING(TR("Impossible load data  to scan  %1 data from %2").arg(mName).arg(datapath));
			return false;
		}
		DSI_LOG_1(TR("Data in scan %1 loaded! (Load time: %2 ms) ").arg(mName).arg(el.elapsed()));

		mReady = true;
		return true;
	}
	return false;
}

bool AtScanBase::saveScan(QString path)
{
	if(!mReady)
	{
		DSI_LOG_1(TR("%1 - Scan %2 isn't ready yet. Waiting 5 seconds to save it.").arg(this->metaObject()->className(),mName));
		QElapsedTimer el;
		el.start();
		while(!mReady)
		{
			if(el.elapsed() > 5000)
			{
				DSI_LOG_WARNING(TR("%1 - Impossible save  data scan of the scan %2. Scan isn't ready.").arg(this->metaObject()->className(),mName));
				return false;
			}
			QThread::msleep(100);
		}
	}

	QString fileName = this->mName;
	fileName = fileName.replace("á","a").replace("é","e").replace("í","i") .replace("ó","o").replace("ú","u");
	fileName = fileName.replace("ñ","ny");
	QString scanFile = fileName + ".scan";

	QFile file(path + scanFile);

	if(file.open(QFile::WriteOnly | QFile::Text))
	{
		QDomDocument doc;
		QDomProcessingInstruction xmlHeaderPI = doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"UTF-8\"" );
		doc.appendChild(xmlHeaderPI);
		QDomElement root = doc.createElement(TAG_SCAN);
		doc.appendChild(root);


		auto createChild = [](QDomElement& parent, QString  tagName, QString tagtext)
		{
			QDomDocument doc = parent.parentNode().toDocument();
			QDomElement element = doc.createElement(tagName);
			parent.appendChild(element);
			QDomText textName = doc.createTextNode(tagtext);
			element.appendChild(textName);
		};

		createChild(root,TAG_NAME,this->mName);
		createChild(root,TAG_TYPE,this->mType);
		createChild(root,TAG_PROFILE_RESOLUTION,QString::number(this->mData.cols));
		createChild(root,TAG_DC2,!mData.empty() ? (fileName + "_dc2.raw") : "");
		createChild(root,TAG_DC1,!mData1.empty() ? (fileName + "_dc1.raw") : "");
		createChild(root,TAG_DC0,!mData0.empty() ? (fileName + "_dc0.raw") : "");
		createChild(root,TAG_DC2_DATA_TYPE,QString::number(mData.type()));
		createChild(root,TAG_DATE,this->mCreatedDate.toString("yyyy-MM-dd_hh.mm.ss.zzz"));

		QMap<QString,QString> extraInfo = scanFileDataToSave();

		for(int i = 0; i < extraInfo.count(); i++)
			createChild(root,extraInfo.keys()[i],extraInfo.values()[i]);

		QTextStream stream(&file);
		stream << doc.toString();

		file.close();

		DSI_LOG_1(TR("Saving results in %1 ...").arg(path));

		mSavePath = path + QDir::separator();

		QElapsedTimer el;
		el.start();

		cv::Mat out;
		mData.convertTo(out,CV_32FC4);
        bool ok = ReadWriteMatRaw::WriteMatRaw(mSavePath + fileName +"_dc2.raw",'w',out);

		if(!mData0.empty())
			ReadWriteMatRaw::WriteMatRaw(mSavePath + fileName +"_dc0.raw",'w',mData0);

		if(!mData1.empty())
			ReadWriteMatRaw::WriteMatRaw(mSavePath + fileName +"_dc1.raw",'w',mData1);

		if(ok)
			DSI_LOG_1(TR("%1 - Points of scan %2 saved in %3 (%4 ms)").arg(this->metaObject()->className()).arg(mName).arg(path).arg(el.elapsed()));
		else
			DSI_LOG_WARNING(TR("%1 - Save of points %2 saved failed").arg(this->metaObject()->className()).arg(mName).arg(path).arg(el.elapsed()));

		return ok;
	}

	return false;
}





























































