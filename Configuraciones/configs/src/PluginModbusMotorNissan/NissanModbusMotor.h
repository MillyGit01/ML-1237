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
 * @file NissanModbusMotor.h
 * @author Daniel Pérez García
 * @date 2021/07/07
 */

#ifndef NISSANMODBUSMOTOR_H
#define NISSANMODBUSMOTOR_H
#include <QString>
#include <ModbusComm/ModbusCommSettings.h>

class NissanModbusMotor
{
		enum MovementType { UNDEFINED, TRANSLATION, ROTATION } mType;

		QString id;
		QString name;
		FLOATB position;
		FLOATB speed;
		FLOATB accel;

		float max_speed = 0;
		float max_accel = 0;
		int position_register  = 0;
		int position_bit = 0;
		int speed_register  = 0;
		int speed_bit = 0;
		int accel_register  = 0;
		int accel_bit = 0;
		int getPositionRegister = 0;
		float minPosition = 0;
		float maxPosition = 0;
		float zeroPosition = 0;
		bool invertPosition = false;

		MovementType movementType;

		bool commnadGo = false;
		bool commandWait = false;
		bool commandAck = false;

		bool configured = false;

	public:
		NissanModbusMotor(QString xmlPath = QString());
		bool isConfigured();
	private:
		bool readXmlConfig(QString path);
		friend class PluginModbusMotorNissan;

};

#endif // NISSANMODBUSMOTOR_H
