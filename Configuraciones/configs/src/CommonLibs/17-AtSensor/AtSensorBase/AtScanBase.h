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
 * @file AtScanBase.h
 * @author Daniel Pérez García
 * @date 2020/05/20
 */
#ifndef ATSCANBASE_H
#define ATSCANBASE_H


#include <15-DSIsensorConcurrentInterface/DSIscanConcurrent.h>
#include <17-AtSensor/AtSensorBase/AtSensorBase.h>
#include <QMap>

class CProcesaConfiguracionXml;
class AtScanBase : public DSIscanConcurrent
{
		Q_OBJECT

	public:
		enum ScanDirection { NEGATIVE, POSITIVE };

	protected:
		QList<AtFrameData> mFrames;
		QMutex mMutex;

		int mProfileResolution = 0;
		ulong mCurrentFrameCount = 0;

		bool mAbort = false;
		bool mReady = false;
		bool mRunning = true;

		cv::Mat mData0;
		cv::Mat mData1;

	public:
		AtScanBase(QString name, QString type, ulong profileResolution);
		virtual ~AtScanBase() override;

		void addFrame(AtFrameData frame);
		AtFrameData takeFrame();
		void clearFrames();

		ulong currentPoint()					{	return mScanPointsCount; }
		int profileResolution()					{	return mProfileResolution; }
		ulong currentFrame()					{	return mCurrentFrameCount; }

		virtual void abort() override			{	mAbort = true;  }
		virtual bool isReady() override			{	return mReady; }
		virtual void finishScan() override		{	mRunning = false;  }
		virtual bool loadScan(QString path) override;
		virtual bool saveScan(QString path) override;
		cv::Mat getData0() const { return mData0;	}
		cv::Mat getData1() const { return mData1;	}
		cv::Mat getData2() const { return mData;	}

	protected:
		virtual QMap<QString,QString> scanFileDataToSave() { return  QMap<QString,QString>(); }
		virtual bool scanFileDataToLoad(CProcesaConfiguracionXml* xml) { (void) xml; return  true; }

};

typedef QSharedPointer<AtScanBase> AtScanBasePtr;

#endif // ATSCANBASE_H
