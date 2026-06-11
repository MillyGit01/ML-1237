/********************************************************************
============================================================================
 Name		: DSIsensorConcurrentInterface.cpp
 Author	  : Dani / Jorge (DSI+)
 Version	 : 1.0
 Date		 : 12/03/2020
 Copyright   : 2020 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2016, DSI+

						   All rights reserved.

							   Redistribution and use in source and/or binary forms, with or without
		modification, are NOT permitted without specific prior written permission.

	Redistributions in binary form must reproduce the above copyright
	notice, this list of conditions and the following disclaimer in the
			documentation and/or other materials provided with the distribution.

			   Neither the name of DSI+ nor the names of its contributors
			   may be used to endorse or promote products derived from this
		   software without specific prior written permission.

		   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
		   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
	LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
	A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
	OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
	SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
																LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
												 DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
	ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
	TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
	THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
		DAMAGE.

			********************************************************************/
#include "DSIsensorConcurrentInterface.h"
#include <QFile>
#include <QLibrary>
#include <QDir>
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>

#include <QElapsedTimer>
DSIsensorConcurrentInterface* DSIsensorConcurrentInterface::NewSensor(const char *init_xml_file)
{
	QFile fid(init_xml_file);
	if(!fid.open(QFile::ReadOnly))
	{
		LogManager::factoryLogManager()->EscribirTexto(TR("Error reading sensor xml config file").toStdString()+DOSPTOS+init_xml_file, LogManager::log_error, true);
		return nullptr;
	}
	QString content = fid.readAll();
	fid.close();
	QString typeString;
	CProcesaConfiguracionXml config_tmp;
	config_tmp.LoadData(content);

	if(config_tmp.GetParameter("Type#Sensor", &typeString))
	{
		QString path;
		CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Plugin_Path#General#Configuration", &path);
		path = path + QDir::separator() + typeString;
		QLibrary *plugin = new QLibrary(path);
		if(!plugin->load())
		{
			DSI_LOG_WARNING(TR("Plugin %1 load failed.%2.").arg(typeString).arg(plugin->errorString()));
			return nullptr;
		}
		CreateSensor ns = (CreateSensor) plugin->resolve("NewSensor");
		if(ns == nullptr)
		{
			DSI_LOG_ERROR(TR("Sensor wasn't loaded, no 'CreateSensor' method found"));
			return nullptr;
		}
		DSIsensorConcurrentInterface *sensor = ns(init_xml_file);
		if(sensor != nullptr)
			return sensor;
	}else{
		DSI_LOG_WARNING(TR("Sensor type not found in XML or format error in file")+DOSPTOS_COMILLAS_INICIO+init_xml_file+COMILLAS_FIN);
	}

	return nullptr;
}

bool DSIsensorConcurrentInterface::FreeSensor(DSIsensorConcurrentInterface *sensor)
{
	if(sensor)
		delete sensor;
	return true;
}

DSIsensorConcurrentInterface::DSIsensorConcurrentInterface(QString name, int id)
	: mSensorName(name), mSensorId(id)
{

}





