/****************************************************************************
* Copyright (c) 2021   DSI PLUS                                              *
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
 * @file DSIscanCamera.h
 * @author Daniel Pérez García
 * @date 2021/10/28
 */


#ifndef DSISCANCAMERA_H
#define DSISCANCAMERA_H

#include "DSIscanConcurrent.h"


struct CameraFrame
{
		QDateTime time;
		cv::Mat cvImg;
		int width = -1;
		int height = -1;
		uint64_t timeStamp = 0;
		size_t payload = 0;
		bool isValid() { return !cvImg.empty(); }
};

class CameraScanBase : public DSIscanConcurrent
{
		Q_OBJECT
		QList<CameraFrame> mFrames;
		QMutex mFrameMutex;

	protected:
		bool mAsync = false;
		bool mRunning = false;
		bool mAbort = false;
		bool mReady = false;

	public:
		explicit CameraScanBase (const QString& name, const QString& type = "Generic", DSIsensorConcurrentInterface *sensor = nullptr)
			: DSIscanConcurrent(name,type,sensor) {}

		virtual ~CameraScanBase() { }

		void addFrame(CameraFrame frame)
		{
			QMutexLocker locker(&mFrameMutex);

			if(mAsync && !this->isRunning() && !mFrames.count())
			{
				this->start();
				mRunning = true;
			}

			if(mAsync)
				mFrames.append(frame);
			else
				this->newFrameAdded(frame);
		}

		CameraFrame takeFrame()
		{
			CameraFrame frame;
			QMutexLocker locker(&mFrameMutex);
			if(mFrames.count())
				frame = mFrames.takeFirst();
			return frame;
		}

		void clearFrames()
		{
			QMutexLocker locker(&mFrameMutex);
			mFrames.clear();
		}

		virtual bool isReady() override				{ return mReady; }
		void abort() override						{	}
		void setAsyncMode(bool enable = true)		{ mAsync = enable; }

	protected:
		void finishScan() override					{ mReady = true; }
		virtual void newFrameAdded(CameraFrame frame) { (void) frame; } // Implementar en caso de
};

typedef QSharedPointer<CameraScanBase>  CameraScanBasePtr;

#endif // DSISCANCAMERA_H
