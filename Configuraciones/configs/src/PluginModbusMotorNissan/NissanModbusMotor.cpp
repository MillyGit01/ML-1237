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
 * @file NissanModbusMotor.cpp
 * @author Daniel Pérez García
 * @date 2021/07/07
 */
#include "NissanModbusMotor.h"

#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>

NissanModbusMotor::NissanModbusMotor(QString xmlPath)
{
	readXmlConfig(xmlPath);
	position.val = 0;
	speed.val = 0;
	accel.val = 0;
}

bool NissanModbusMotor::isConfigured()
{
	return this->configured;
}

bool NissanModbusMotor::readXmlConfig(QString path)
{
	CProcesaConfiguracionXml configuracion;
	if(configuracion.LoadFile(path))
	{
		DSI_LOG_WARNING(TR("Impossible load NissanModbusMotor config from ") << path);
		return false;
	}
	QStringList values;
	QMap<QString, QString> attrs;
	QString value;
	configuracion.GetParameter("Motor",&value,&attrs);

	if(!(attrs.contains("id") && attrs.contains("name") && attrs.contains("type")))
	{
		DSI_LOG_WARNING(TR("Not enought attributes in motor config (id, name,type)"));
		return false;
	}

	this->id = attrs["id"];
	this->name = attrs["name"];
	QString type = attrs["type"].trimmed();
	if(type.compare("Translation",Qt::CaseInsensitive) == 0)
		this->movementType = MovementType::TRANSLATION;
	else if(type.compare("Rotation",Qt::CaseInsensitive) == 0)
		this->movementType = MovementType::ROTATION;
	else
	{
		DSI_LOG_WARNING(TR("Movement type undefined"));
		return false;
	}

	bool ok = true;
	QString boolean;

	ok &= configuracion.GetParameter("MaxSpeed#Motor",&this->max_speed,0);
	ok &= configuracion.GetParameter("MaxAccel#Motor",&this->max_accel,0);
	ok &= configuracion.GetParameter("MinPosition#Motor",&this->minPosition,0);
	ok &= configuracion.GetParameter("MaxPosition#Motor",&this->maxPosition,1000);
	ok &= configuracion.GetParameter("ZeroOffset#Motor",&this->zeroPosition,0);
	ok &= configuracion.GetParameter("InvertOrder#Motor",&boolean);
	ok &= configuracion.GetParameter("PositionRegister#Motor",&this->position_register,0);
	ok &= configuracion.GetParameter("SpeedRegister#Motor",&this->speed_register,0);
	ok &= configuracion.GetParameter("AccelRegister#Motor",&this->accel_register,0);
	ok &= configuracion.GetParameter("GetPositionRegister#Motor",&getPositionRegister,0);

	this->invertPosition = boolean.compare("true",Qt::CaseSensitive) == 0 ? true : false;
	this->configured = ok;

	if(!ok)
	{
		DSI_LOG_WARNING(TR("Any parameter is wrong in Nissan motor load from xml: %1").arg(path));
		return false;
	}

	return  true;
}
