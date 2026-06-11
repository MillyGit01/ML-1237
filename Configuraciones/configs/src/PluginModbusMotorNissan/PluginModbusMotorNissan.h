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
 * @file PluginModbusMotorNissan.h
 * @author Daniel Pérez García
 * @date 2021/07/07
 */

#ifndef PLUGINMODBUSMOTORNISSAN_H
#define PLUGINMODBUSMOTORNISSAN_H

#include <30-DSImotorInterface/DSImotorInterface.h>
#include "PluginModbusMotorNissan_global.h"
#include "NissanModbusMotor.h"
#include <QMap>

extern "C" { void* NewMotor(const char* init_xml_filename); }

class ModbusComm;

class PLUGINMODBUSMOTORNISSAN_EXPORT PluginModbusMotorNissan : public DSImotorInterface
{
		ModbusComm* mComm = nullptr;
		QMap<QString, NissanModbusMotor> mMotors;
		int mStatusRegister = 0;
		int mAckBit = 0;
		int mInPosBit = 0;
		int mOrderRegister = 0;
		int mGoBit = 0;
		int mTurnBit = 0;

		bool mCommandWait = false;
		bool mCommandAck = false;


		bool mAllInPosition = true;

	public:
		PluginModbusMotorNissan(const char *config = nullptr);
		int InitController() override;
		int SearchLimits(const char *idMotor = "0") override;
		int MoveTo(float new_pos, bool wait = false, const char *idMotor = "0", bool sync = false) override;
		int WaitFinish(int timeoutMs) override;
		int WaitFinish(int timeoutMs, const char* idMotor) override;
		int LimitActive(const char *idMotor = "0") override;
		int GetSpeed(float *velocity, const char *idMotor = "0") override;
		int SetSpeed(float velocity, const char *idMotor = "0") override;
		int GetAcceleration(float *accel, const char *idMotor = "0") override;
		int SetAcceleration(float accel, const char *idMotor = "0") override;
		int GetPosition(float *pos, const char *idMotor = "0") override;
		float GetPositionCarrera(float position, const char *idMotor = "0") override;
		int Stop(const char *idMotor = "0") override;
		float GetLongitudCarrera(const char *idMotor = "0") override;
		int SetScanStep(float step) override;
		int MoveSync() override;
		void ShowConfigDialog() override;
		int disable(const char *idMotor = "0")  override;
		int enable(const char *idMotor = "0") override;
		QStringList GetIdMotors() override;
		virtual int Reset(const char *idMotor) override;
		virtual int DisableManualControl(bool disable) override;
		virtual qreal GetMeasurementSpeed(const char *idMotor) override;

		bool getAllinPosition()		{return mAllInPosition;}

	private:
		bool readXmlFile(QString path);
};

#endif // PLUGINMODBUSMOTORNISSAN_H
