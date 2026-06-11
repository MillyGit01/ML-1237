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
 * @file PluginModbusMotorNissan.cpp
 * @author Daniel Pérez García
 * @date 2021/05/31
 */

#include "PluginModbusMotorNissan.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <30-DSImotorInterface/Errors.h>

#include <QElapsedTimer>
#include <ModbusComm/ModbusComm.h>
#include <QThread>
#include <QElapsedTimer>

#define degrees2Radians(__DEGREES__) (__DEGREES__ * M_PI / 180.0)
#define radians2Degrees(__RADIANS__) (__RADIANS__ * 180.0 / M_PI)

//#define  MOTORCONTROLLER_DEBUG_ENABLE
#ifdef MOTORCONTROLLER_DEBUG_ENABLE
	#define  MOTORCONTROLLER_DEBUG_1(__STR__)  DSI_LOG_1(__STR__);
	#define  MOTORCONTROLLER_DEBUG_WARNING(__STR__)  DSI_LOG_WARNING(__STR__);
	#define  MOTORCONTROLLER_DEBUG_ERROR(__STR__)  DSI_LOG_ERROR(__STR__);
#else
	#define  MOTORCONTROLLER_DEBUG_1(__STR__)
	#define  MOTORCONTROLLER_DEBUG_WARNING(__STR__)
	#define  MOTORCONTROLLER_DEBUG_ERROR(__STR__)
#endif

static bool PluginModbusMotorNissanFirstLoad = true;
void* NewMotor(const char* init_xml_filename)
{
	if(PluginModbusMotorNissanFirstLoad)
	{
		LogManager::factoryLogManager()->EscribirTexto(string("NissanMotorPlugin Compiled: ")+ string(__DATE__) + string(" on ") + string(__TIME__), LogManager::log_log1, true);
		PluginModbusMotorNissanFirstLoad = false;
	}
	PluginModbusMotorNissan* motor = new PluginModbusMotorNissan(init_xml_filename);
	DSI_LOG_1(TR("Nissan motor controlled created from file ") << init_xml_filename);
	return (void*) motor;
}


PluginModbusMotorNissan::PluginModbusMotorNissan(const char* config) : DSImotorInterface(config)
{
	QString path(config);
	if(!config)
	{
		CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("MotorsConfig#General#Configuration", &path);
	}

	DSI_LOG_1(TR("%1 - Configuration loading from %2").arg(this->metaObject()->className()).arg(path));
	readXmlFile(path);
}

int PluginModbusMotorNissan::InitController()
{
	mComm = ModbusComm::factory();
	if(!mComm)
	{
		DSI_LOG_WARNING(TR("%1 - Impossible create Modbuscomm"));
		return MOTOR_ERR_INIT;
	}
	if(!mComm->isConnected())
	{
		mComm->connectDevice();
	}
	return MOTOR_NO_ERROR;
}

int PluginModbusMotorNissan::SearchLimits(const char *idMotor)
{
	(void) idMotor;
	return MOTOR_NO_ERROR;
}


int PluginModbusMotorNissan::MoveTo(float new_pos, bool wait, const char *idMotor, bool sync)
{
	if(!mMotors.contains(idMotor))
	{
		DSI_LOG_WARNING(TR("Motor with id %1 has not been found").arg(idMotor));
		return MOTOR_PARAM_INVALID;
	}

	quint16 reg = mComm->holdingRegister(mOrderRegister);
	ModbusComm::deactiveBit(reg, mGoBit);
	mComm->writeHoldingRegisters(mOrderRegister,reg);

	NissanModbusMotor& m = mMotors[idMotor];

	FLOATB posFixed;
	posFixed.val = new_pos + m.zeroPosition;
	if(m.invertPosition)
		posFixed.val = -posFixed.val;

	if(posFixed.val < m.minPosition || posFixed.val > m.maxPosition)
	{
		DSI_LOG_WARNING(TR("Motor %1 target position(%2) out of ranges [%3 - %4]").arg(m.name).arg(posFixed.val).arg(m.minPosition).arg(m.maxPosition));
		return MOTOR_PARAM_INVALID;
	}

	m.position.val = new_pos;

	mCommandAck = false;
	mCommandWait = false;

	mComm->writeHoldingRegisters(m.position_register, posFixed.valShort[1] <<  posFixed.valShort[0]);
	mComm->writeHoldingRegisters(m.speed_register, m.speed.valShort[1] << m.speed.valShort[0]);
	mComm->writeHoldingRegisters(m.accel_register, m.accel.valShort[1] << m.accel.valShort[0]);

	if(sync)
		return MOTOR_NO_ERROR;


	if(wait)
		return WaitFinish(-1);

	return MOTOR_NO_ERROR;
}

int PluginModbusMotorNissan::WaitFinish(int timeoutMs)
{
	QElapsedTimer el;
	el.start();

    if(timeoutMs < 1)
        timeoutMs=60000;

    do
	{
		quint16 statusRegister = mComm->inputRegister(mStatusRegister);;
        //bool ack = ModbusComm::readBit(statusRegister,mAckBit);
//		if(ack || mCommandAck)
//		{
//			if(!mCommandAck)
//			{
//				quint16 befValue = mComm->holdingRegister(mOrderRegister);
//				quint16 afterValue = ModbusComm::deactiveBit(befValue,quint16(mGoBit));
//				MOTORCONTROLLER_DEBUG_1(QString("%1 - ack received! . %4 -> %5").arg(this->metaObject()->className()).arg(QString::number(befValue,2)).arg(QString::number(afterValue,2)));
//				mComm->writeHoldingRegisters(mOrderRegister,afterValue);
//				mCommandAck = true;
//			}

			bool inpos = ModbusComm::readBit(statusRegister,mInPosBit);
            MOTORCONTROLLER_DEBUG_1(QString("%1 - PLC in pos: %4. %5.").arg(this->metaObject()->className()).arg(QString::number(statusRegister,2)).arg(inpos ? "Waiting Ack" : "Waiting in position."));
			if(inpos)
			{
				DSI_LOG_1(this->metaObject()->className() << " - PLC in pos...");
                MOTORCONTROLLER_DEBUG_1(QString("%1 - PLC in pos.").arg(this->metaObject()->className()));
				bool allInPosition = true;
				for(auto motor : mMotors.values())
				{
					float targetPosition = motor.position.val;

					if(motor.invertPosition)
						targetPosition = -targetPosition;

					float currentPosition;
					GetPosition(&currentPosition,motor.id.toStdString().c_str());

					if(motor.movementType == NissanModbusMotor::ROTATION)
						currentPosition = radians2Degrees(currentPosition);
					allInPosition &= (fabs(double(targetPosition - currentPosition)) <= 0.1);
					if(!(fabs(double(targetPosition - currentPosition)) <= 0.05))
						DSI_LOG_WARNING(TR("%1 - Position in motor %2 reached with too much offset %3").arg(this->metaObject()->className()).arg(motor.name).arg(targetPosition - currentPosition));
				}
//				if(allInPosition)
//				{
//                    DSI_LOG_1(this->metaObject()->className() << " - SMC in pos...");
//					mCommandWait = false;
//					return MOTOR_NO_ERROR;
//				}
                mCommandWait = false;
                return MOTOR_NO_ERROR;
            }

		QThread::msleep(25);
	} while(el.elapsed() < timeoutMs);

	return MOTOR_TIMEOUT;
}

int PluginModbusMotorNissan::WaitFinish(int timeoutMs, const char *idMotor)
{
	(void) timeoutMs;
	(void) idMotor;
	DSI_LOG_WARNING(TR("%1 - Función no implementada.").arg(this->metaObject()->className()) << Q_FUNC_INFO);
	return MOTOR_ERR_COMMAND;
}

int PluginModbusMotorNissan::LimitActive(const char *idMotor)
{
	(void) idMotor;
	return MOTOR_ERR_COMMAND;
}

int PluginModbusMotorNissan::GetSpeed(float *velocity, const char *idMotor)
{
	if(mMotors.contains(idMotor))
	{
		NissanModbusMotor m = mMotors[idMotor];
		*velocity = m.speed.val;
		return MOTOR_NO_ERROR;
	}
	return  MOTOR_PARAM_INVALID;
}

int PluginModbusMotorNissan::SetSpeed(float velocity, const char *idMotor)
{
	if(mMotors.contains(idMotor))
	{
		NissanModbusMotor& m = mMotors[idMotor];
		m.speed.val = velocity;
		return MOTOR_NO_ERROR;
	}
	return  MOTOR_PARAM_INVALID;
}

int PluginModbusMotorNissan::GetAcceleration(float *accel, const char *idMotor)
{
	if(mMotors.contains(idMotor))
	{
		NissanModbusMotor m = mMotors[idMotor];
		*accel = m.accel.val;
		return MOTOR_NO_ERROR;
	}
	return  MOTOR_PARAM_INVALID;
}

int PluginModbusMotorNissan::SetAcceleration(float accel, const char *idMotor)
{
	if(mMotors.contains(idMotor))
	{
		NissanModbusMotor& m = mMotors[idMotor];
		m.accel.val = accel;
		return MOTOR_NO_ERROR;
	}
	return  MOTOR_PARAM_INVALID;
}

int PluginModbusMotorNissan::GetPosition(float *pos, const char *idMotor)
{
	if(mMotors.contains(idMotor))
	{
		NissanModbusMotor m = mMotors[idMotor];

		qint16 newReg;
		quint16 reg = mComm->inputRegister(m.getPositionRegister);
		memcpy(&newReg,&reg,sizeof(quint16));

		*pos = float(newReg) / 100 - m.zeroPosition;
		if(m.invertPosition)
			*pos = -*pos;
		// *pos = m.position.val;

		//    DSI_LOG_1(TR("Motor %1 position = %2").arg(m.name).arg(*pos));

		if(m.movementType == NissanModbusMotor::ROTATION)
			*pos = degrees2Radians(*pos);

		return MOTOR_NO_ERROR;
	}
	return  MOTOR_PARAM_INVALID;
}

float PluginModbusMotorNissan::GetPositionCarrera(float position, const char *idMotor)
{
	(void) position;
	(void) idMotor;
	return 0;
}

int PluginModbusMotorNissan::Stop(const char *idMotor)
{
	(void) idMotor;
	mCommandAck = false;
	mCommandWait = false;
	return MOTOR_NO_ERROR;
}

float PluginModbusMotorNissan::GetLongitudCarrera(const char *idMotor)
{
	(void) idMotor;
	return 0;
}

int PluginModbusMotorNissan::SetScanStep(float step)
{
	(void) step;
	return  MOTOR_NO_ERROR;
}

int PluginModbusMotorNissan::MoveSync()
{
	quint16 reg = mComm->holdingRegister(mOrderRegister);
	reg = ModbusComm::activeBit(reg,quint16(mGoBit));
	mComm->writeHoldingRegisters(mOrderRegister,reg);
	reg = mComm->holdingRegister(mOrderRegister);
	mCommandWait = true;

	return  MOTOR_NO_ERROR;
}

void PluginModbusMotorNissan::ShowConfigDialog()
{
	return;
}

int PluginModbusMotorNissan::disable(const char *idMotor)
{
	(void) idMotor;
	return MOTOR_NO_ERROR;
}

int PluginModbusMotorNissan::enable(const char *idMotor)
{
	(void) idMotor;
	return MOTOR_NO_ERROR;
}

QStringList PluginModbusMotorNissan::GetIdMotors()
{
	QStringList list;
	for(auto m : mMotors.keys())
	{
		list.append(m);
	}
	return list;
}

int PluginModbusMotorNissan::Reset(const char *idMotor)
{
	(void) idMotor;
	return MOTOR_NO_ERROR;
}

bool PluginModbusMotorNissan::readXmlFile(QString path)
{
	if(path.isEmpty())
	{
		DSI_LOG_WARNING(TR("Impossible to load motor controller xml configuration. Path to file is empty.").arg(path));
		return MOTOR_ERR_INIT;
	}
	CProcesaConfiguracionXml configuracion;
	if(configuracion.LoadFile(path))
	{
		DSI_LOG_WARNING(TR("Impossible to load motor controller xml configuration from %1").arg(path));
		return MOTOR_ERR_INIT;
	}

	//QMap<QString, QString> attrs;
	QString motorsConfigPath;
	configuracion.GetParameter("MotorsConfigPath#Motor",&motorsConfigPath);

	QStringList values;
	configuracion.GetParameter("Motor#Motor",&values);
	for(auto name : values)
	{
		NissanModbusMotor config(motorsConfigPath + "/" + name + ".xml");
		if(config.isConfigured())
		{
			this->mMotors.insert(config.id, config);
		}
		else
		{
			DSI_LOG_WARNING(TR("Imposible to load motor configuration from %1").arg(name));
			this->mMotors.clear();
			return MOTOR_PARAM_INVALID;
		}
	}

	bool ok = true;
	ok &= configuracion.GetParameter("StatusRegister#Motor",&mStatusRegister,0);
	ok &= configuracion.GetParameter("OrderRegister#Motor",&mOrderRegister,0);
	ok &= configuracion.GetParameter("StatusBit_InPosition#Motor",&mInPosBit,0);
	ok &= configuracion.GetParameter("StatusBit_Ack#Motor",&mAckBit,0);
	ok &= configuracion.GetParameter("OrderBit_Goto#Motor",&mGoBit,0);
	ok &= configuracion.GetParameter("OrderBit_Turn#Motor",&mTurnBit,0);
	if(!ok)
	{
		DSI_LOG_WARNING(TR("%1 - Some parameters was not loaded correctly from %2").arg(this->metaObject()->className()).arg(path));
		return MOTOR_PARAM_INVALID;
	}
	DSI_LOG_1(TR("%1 - Configuration loaded!.").arg(this->metaObject()->className()));
	return MOTOR_NO_ERROR;
}

int PluginModbusMotorNissan::DisableManualControl(bool disable)
{
	(void) disable;
	return MOTOR_NO_ERROR;
}

qreal PluginModbusMotorNissan::GetMeasurementSpeed(const char *idMotor)
{
	return MOTOR_NO_ERROR;
}
