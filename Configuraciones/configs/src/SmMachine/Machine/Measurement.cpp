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
 * @file Measurement.cpp
 * @author Daniel Pérez García
 * @date 2020/08/19
 * @brief Clase base Measurement
 */

#include "Measurement.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <QLibrary>
#include <QDir>
#include <QDomElement>
#include <QElapsedTimer>

#include  <SmMachine/Machine/MeasurementPool.h>
#include "MeasurementWidget.h"
#include "MeasurementWidget.h"

#define TAG_MEASUREMENT "Measurement"
#define TAG_ENTITY		"Entity"
#define ATTR_NAME		"name"
#define ATTR_TYPE		"type"
#define ATTR_ASYNC		"async"
#define ATTR_OPTIONS	"options"
#define ATTR_DEBUG		"debug"
#define ATTR_NOMINAL	"nominal"
#define ATTR_MINVALUE	"minvalue"
#define ATTR_MAXVALUE	"maxvalue"
#define ATTR_REFVALUE	"refvalue"
#define ATTR_FIX		"fix"
#define ATTR_MIN_CONTROL	"mincontrol"
#define ATTR_MAX_CONTROL	"maxcontrol"
#define ATTR_OFFSET		"offset"
#define ATTR_EVALUATE		"evaluate"
#define ATTR_ENABLE		"enable"
#define ATTR_AUXILIARY	"auxiliary"

namespace Sm {


Measurement::Measurement(const QString& name, const QString& type, MeasurementPool *parentPool)
	: QThread() , mParentPool(parentPool)
{
	mInfo.name = name;
	mInfo.type = type;
}

Measurement::~Measurement()
{

}

void Measurement::setOptions(QMap<QString, QString> options)
{
	mInfo.options = options;
}

QWidget* Measurement::getHandleWindget(QWidget* parent)
{
	QWidget* gui = new MeasurementWidget(this, parent);
	return gui;
}

void Measurement::setDebugPath(QString path)
{
	path = path.replace("á","a").replace("é","e").replace("í","i").replace("ó","o").replace("ú","u");
	path = path.replace("ñ","ny");
	mInfo.debugPath = path;
}

bool Measurement::parseMeasurement(QDomElement *e)
{
	mRequiredEntitiesList.clear();
	mInfo.options.clear();

	mInfo.name = e->attribute(ATTR_NAME);
	mInfo.type = e->attribute(ATTR_TYPE);
	mInfo.nominal = e->attribute(ATTR_NOMINAL,"0").toFloat();
	mInfo.minValue = e->attribute(ATTR_MINVALUE,"0").toFloat();
	mInfo.maxValue = e->attribute(ATTR_MAXVALUE,"0").toFloat();
	mInfo.minControlLimit = e->attribute(ATTR_MIN_CONTROL,QString::number(mInfo.minValue)).toFloat();
	mInfo.maxControlLimit = e->attribute(ATTR_MAX_CONTROL,QString::number(mInfo.maxValue)).toFloat();
	mInfo.offsetValue = e->attribute(ATTR_OFFSET,"0").toFloat();
	mInfo.fix = e->attribute(ATTR_FIX,"false").compare("true",Qt::CaseInsensitive) == 0;
	mInfo.evaluate = e->attribute(ATTR_EVALUATE,"true").compare("true",Qt::CaseInsensitive) == 0;
	mInfo.enable = e->attribute(ATTR_ENABLE,"true").compare("true",Qt::CaseInsensitive) == 0;
	mInfo.auxiliary = e->attribute(ATTR_AUXILIARY,"false").compare("true",Qt::CaseInsensitive) == 0;
	mInfo.referenceVal = e->attribute(ATTR_REFVALUE,"-10000000000").toFloat();

	if(qFuzzyCompare(-10000000000,mInfo.referenceVal))
		mInfo.referenceVal  = std::numeric_limits<float>::quiet_NaN();

	if(mInfo.minValue > mInfo.nominal)
		mInfo.minValue = mInfo.nominal;

	if(mInfo.maxValue < mInfo.nominal)
		mInfo.maxValue = mInfo.nominal;

	if(mInfo.minControlLimit < mInfo.minValue)
		mInfo.minControlLimit = mInfo.minValue;

	if(mInfo.maxControlLimit > mInfo.maxValue)
		mInfo.maxControlLimit = mInfo.maxValue;

	mInfo.async = e->attribute(ATTR_ASYNC,"false").compare("true",Qt::CaseInsensitive) == 0;
	mInfo.debug = e->attribute(ATTR_DEBUG,"false").compare("true",Qt::CaseInsensitive) == 0;

	if(e->hasAttribute(ATTR_OPTIONS))
		mInfo.options = parseOptions(e->attribute(ATTR_OPTIONS));

	QDomNode n = e->firstChild();

	while(!n.isNull())
	{
		QDomElement et = n.toElement();

		if(et.nodeName().compare(TAG_ENTITY,Qt::CaseSensitive) == 0)
			mRequiredEntitiesList.append(n.toElement().text());
		else if(et.nodeName().compare(TAG_MEASUREMENT,Qt::CaseSensitive) == 0)
			mRequiredMeasurementsList.append(n.toElement().text());
		else
			DSI_LOG_WARNING(TR("%1 - Found unknown tag %2 in measurement %3 while loading script.").arg(this->metaObject()->className()).arg(et.nodeName()).arg(mInfo.name));
		n = n.nextSibling();
	}

	if(!mRequiredEntitiesList.count() && !mRequiredMeasurementsList.count())
	{
		DSI_LOG_WARNING(TR("%1 - Measurement %1 hasnt got entities or dependant measurements").arg(this->metaObject()->className()).arg(mInfo.name));
		return false;
	}

	//TODO: Si no se tiene el minimo de entidades requeridas dar fallo
	DSI_LOG_1(TR("Measurement %1 parsed correctly.").arg(mInfo.name));
	return true;
}

QString Measurement::option(QString option, QString defaultValue) const
{
	return mInfo.options.value(option.trimmed(),defaultValue);
}


void Measurement::startCalculate(const QList<MachineEntityPtr>& entities,const QList<Measurement*>& measurements)
{
	mEntities = entities;
	mMeasurements = measurements;
	if(mInfo.debug)
	{
		QString name  = mInfo.name;
		name.replace("á","a").replace("é","e").replace("í","i").replace("ó","o").replace("ú","u");
		name = name.replace("ñ","ny");
		mInfo.debugPath.append(QDir::separator()).append(name).append(QDir::separator());
		QDir dir(mInfo.debugPath);
		if(!dir.exists())
			dir.mkpath(".");
	}
	if(mInfo.async)
		this->start();
	else
	{
		if(!checkEntities())
		{
			DSI_LOG_WARNING(TR("%1 - Something happened in the measurement %2 calculation.")
							.arg(this->metaObject()->className()).arg(this->name()));
			calculatesNoOk();
		}
		if(isAllLoaded())
			calculate();
	}
}


bool Measurement::checkEntities()
{
	for(auto entity : mEntities)
	{
		if(entity->isReady())
			continue;

		if(!entity->isCalculating())
			entity->calculate();

		QElapsedTimer el;
		el.start();
		while(entity->isCalculating())
		{
			if(el.elapsed() > 60000)
			{
				DSI_LOG_WARNING(TR("%1 - Entity %2 calculates timeout!. Impossible finish calcualtes of measurement %3.")
								.arg(this->metaObject()->className()).arg(entity->name()).arg(this->name()));
				return false;
			}

			QThread::msleep(10);
		}
		if(!entity->isReady())
			return false;
	}
	return true;
}


Measurement *Measurement::LoadPlugin(const QString& pluginType, const QString& pluginPath, MeasurementPool *poolParent)
{
	QLibrary* plugin = new QLibrary(pluginPath + QDir::separator() + pluginType);
	if(!plugin->load())
	{
		DSI_LOG_WARNING(TR("%Impossible load plugin %1. Error: %2").arg(pluginType).arg(plugin->errorString()));
		return nullptr;
	}
	CreateMeasurement nc = (CreateMeasurement)(plugin->resolve("NewMeasurement"));
	if(!nc)
	{
		DSI_LOG_WARNING(TR("Measurement was't loaded. NewMeasurement() method found"));
		return nullptr;
	}
	Measurement* m = nc();

	m->setParentPool(poolParent);

	if(!m)
	{
		DSI_LOG_WARNING(TR("Measurement was't created. Error unknowed"));
		return nullptr;
	}
	return m;
}

Measurement *Measurement::LoadPlugin(QDomElement &e, QString pluginsPath, MeasurementPool *poolParent)
{

	if(!e.hasAttribute(ATTR_NAME) || !e.hasAttribute(ATTR_TYPE))
	{
		DSI_LOG_WARNING(TR("%1: measurement tag hasn't got name or type attributte.").arg(Q_FUNC_INFO));
		return nullptr;
	}

	Measurement* m = Measurement::LoadPlugin(e.attribute(ATTR_TYPE),pluginsPath,poolParent);

	if(m)
		m->parseMeasurement(&e);

	return m;
}

QMap<QString, QString> Measurement::parseOptions(QString options)
{
	QMap<QString, QString> out;

	options = this->mParentPool->overrideParameters(options);
	QStringList optStr = options.split(";", QString::SkipEmptyParts);
	for(QString currentOpt : optStr)
	{
		QStringList o = currentOpt.split(":", QString::SkipEmptyParts);
		if(o.length() == 2)
		{
			out.insert(o.at(0).trimmed(),o.at(1).trimmed());
		}
	}
	return out;
}

void Measurement::calculatesOk()
{
	evaluateResult();
	if(!createXmlResultTag() && !mInfo.auxiliary)
	{
		QString tag = QString("<Measurement name =\"%1\" type =\"%2\" value = \"%3\" nominal = \"%4\" minvalue = \"%5\""
							  " maxvalue = \"%6\" mincontrol = \"%7\" maxcontrol = \"%8\" result = \"%9\" limitcontrol = \"%10\" offset=\"%11\"/>")
				.arg(name()).arg(mInfo.type).arg(mResultValue).arg(nominalValue()).arg(minValue()).arg(maxValue()).arg(minControLimitValue()).arg(maxControlLimitValue())
				.arg(mResult <= 0 ? "1" : "0").arg(mResult < 0 ? "1": "0").arg(mInfo.offsetValue);
		mResults.append(tag);
	}
	fReady = true;
	fCalculated = true;
	DSI_LOG_1(TR("%1 - Calculates of %2 ready!. Result = %3.").arg(this->metaObject()->className()).arg(this->mInfo.name).arg(mResult <= 0 ? "OK" : "NO OK."));
}

void Measurement::calculatesNoOk()
{
	mResult = MEAS_INVALID;
	if(!createXmlResultTag() && !mInfo.auxiliary)
	{
		QString tag = QString("<Measurement name =\"%1\" type =\"%2\" value = \"%3\" nominal = \"%4\" minvalue = \"%5\""
							  " maxvalue = \"%6\" mincontrol = \"%7\" maxcontrol = \"%8\" result = \"%9\" limitcontrol = \"%10\" offset=\"%11\"/>")
				.arg(name()).arg(mInfo.type).arg(mResultValue).arg(nominalValue()).arg(minValue()).arg(maxValue()).arg(minControLimitValue()).arg(maxControlLimitValue())
				.arg(mResult <= 0 ? "1" : "0").arg(mResult < 0 ? "1": "0").arg(mInfo.offsetValue);
		mResults.append(tag);
	}
	fReady = true;
	fCalculated = false;
	DSI_LOG_WARNING(TR("%1 - Calculates of %2 failed. Aborting measuremente calculates.").arg(this->metaObject()->className(),this->mInfo.name));
}

void Measurement::run()
{
	if(!checkEntities())
	{
		DSI_LOG_WARNING(TR("%1 - Something happened in the measurement %2 calculation.")
						.arg(this->metaObject()->className(),this->name()));
		calculatesNoOk();
	}

	if(isAllLoaded())
		calculate();
}

void Measurement::evaluateResult()
{
	double fixedValue = mResultValue;

	fixedValue += mInfo.offsetValue;

	mResultValue = fixedValue;

	if(mInfo.auxiliary)
	{
		mResult = MEAS_CORRECT;
		mInfo.evaluate = false;
		return;
	}

	if(isnan(fixedValue))
	{
		mResult = MEAS_INVALID;
		return;
	}

	if(fixedValue < minControLimitValue())
	{
		mResult = MEAS_CORRECT_MIN_LIMITCONTROL;
		if(fixedValue < minValue())
			mResult = MEAS_LOW;
	}
	else if(fixedValue > maxControlLimitValue())
	{
		mResult = MEAS_CORRECT_MAX_LIMITCONTROL;
		if(fixedValue > maxValue())
			mResult = MEAS_HIGH;
	}
	else
		mResult = MEAS_CORRECT;

}

QDomElement Measurement::createXmlMeasTag(QDomDocument* doc)
{
	QDomElement root = doc->createElement(TAG_MEASUREMENT);
	root.setAttribute(ATTR_NAME,name());
	root.setAttribute(ATTR_TYPE,mInfo.type);
	root.setAttribute(ATTR_NOMINAL,QString::number(nominalValue(),'f',3));
	root.setAttribute(ATTR_MINVALUE,QString::number(minValue(),'f',3));
	root.setAttribute(ATTR_MAXVALUE,QString::number(maxValue(),'f',3));
	root.setAttribute(ATTR_MIN_CONTROL,QString::number(minControLimitValue(),'f',3));
	root.setAttribute(ATTR_MAX_CONTROL,QString::number(maxControlLimitValue(),'f',3));
	root.setAttribute(ATTR_OFFSET,QString::number(mInfo.offsetValue,'f',3));
	root.setAttribute(ATTR_FIX,mInfo.fix ? "true" : "false");
	root.setAttribute(ATTR_REFVALUE,mInfo.referenceVal);
	root.setAttribute(ATTR_ENABLE,mInfo.enable);
	root.setAttribute(ATTR_EVALUATE,mInfo.evaluate);
	root.setAttribute(ATTR_AUXILIARY,mInfo.auxiliary);

	QString options;
	for(const QString& option : mInfo.options.keys())
	{
		options.append(option);
		options.append(":");
		options.append(mInfo.options.value(option));
		options.append(";");
	}
	root.setAttribute(ATTR_OPTIONS,options);
	root.setAttribute(ATTR_DEBUG,mInfo.debug ? "true" : "false");
	root.setAttribute(ATTR_ASYNC,mInfo.async ? "true" : "false");
	for(const QString& entity : mRequiredEntitiesList)
	{
		auto e = doc->createElement(TAG_ENTITY);
		root.appendChild(e);
		QDomText textName = doc->createTextNode(entity);
		e.appendChild(textName);
	}
	return root;
}

bool Measurement::isAllLoaded()
{
	if(mRequiredEntitiesList.count() != mEntities.count() || mRequiredMeasurementsList.count() != mMeasurements.count())
	{
		DSI_LOG_ERROR(TR("%1 - Not enought entities or dependent measurements in  measurement %2.").arg(this->metaObject()->className(),name()));
		return false;
	}
	return true;
}


}
