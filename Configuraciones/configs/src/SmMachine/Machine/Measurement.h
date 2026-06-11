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
 * @file Measurement.h
 * @author Daniel Pérez García
 * @date 2020/08/19
 * @brief Clase base  Measurement
 */

#ifndef MEASUREMENT_H
#define MEASUREMENT_H

#include <15-DSIsensorConcurrentInterface/DSIsensorConcurrentInterface.h>
#include <Machine/MachineEntity.h>
#include <QThread>
#include <QVariant>
#include <QMap>

class QDomElement;

namespace Sm {

class MeasurementPool;
class  Measurement : public QThread
{
		Q_OBJECT

	public:
		enum MeasurementResult { MEAS_CORRECT_MIN_LIMITCONTROL = -2, MEAS_CORRECT_MAX_LIMITCONTROL = -1, MEAS_CORRECT = 0, MEAS_LOW, MEAS_HIGH, MEAS_INVALID};

		struct Info
		{
				QString name;
				QString type;
				bool async = false;
				float nominal = 0;
				float minValue = 0;
				float maxValue = 0;
				float minControlLimit = 0;
				float maxControlLimit = 0;
				float referenceVal = std::numeric_limits<float>::quiet_NaN();
				QMap<QString,QString> options;
				bool debug = false;
				bool fix = false;
				float offsetValue = 0;
				bool evaluate = true;
				bool auxiliary = false;
				bool enable = true;
				QString debugPath;
		};

		QStringList mResults;						// En caso de querer controlar usar generatexmlresults()
		MeasurementResult mResult = MEAS_INVALID;	// En caso de querer controlar usar evaluateResult()
		qreal mResultValue  = 0;
		QList<Measurement*> mMeasurements;
		QList<MachineEntityPtr> mEntities;
		QStringList mRequiredEntitiesList;
		QStringList mRequiredMeasurementsList;
		bool fReady = false;
		bool fCalculated = false;
		bool fAbort = false;

	protected:
		Info mInfo;
		MeasurementPool* mParentPool = nullptr;

	public:
		Measurement(const QString& name = QString(), const QString& type = QString(), MeasurementPool* parentPool = nullptr);
		virtual ~Measurement();

		void startCalculate(const QList<MachineEntityPtr>& entities, const QList<Measurement*>& measurements);
		void setParentPool(MeasurementPool* pool)				{	mParentPool = pool; }
		void  abort()											{   fAbort = true;		}
		bool isReady() const									{   return fReady;				}
		bool isCalculated()	 const								{   return fCalculated;			}
		void setRequiredEntities(const QStringList& entities)	{   mRequiredEntitiesList = entities;		}
		QStringList requiredEntities() const					{   return mRequiredEntitiesList;		}
		QStringList requiredMeasurements() const				{   return mRequiredMeasurementsList;	}
		QStringList resultsData() const							{   return mResults;			}
		MeasurementResult result() const						{	return mResult;				}
		qreal  resultValue() const								{	return mResultValue;		}
		void setResultValue(qreal value)						{	mResultValue = value;}
		void setResult(MeasurementResult result)				{	mResult = result;	}

	protected:
		virtual void calculatesOk();
		virtual void calculatesNoOk();
		virtual void calculate() = 0;
		void run() override;
		QList<MachineEntityPtr> entities() { return mEntities; }
		QList<Measurement*> measurements() { return mMeasurements; }
		typedef Measurement* (*CreateMeasurement)();

	signals:
		void sgStartingCalculates();
		void sgCalculated(QString name, QVariantList resultsData);

	public:
		QString  name()	const						{	return mInfo.name;				}
		float referenceValue() const				{	return mInfo.referenceVal;		}
		float nominalValue() const					{	return mInfo.nominal;			}
		float maxValue() const						{	return mInfo.maxValue;			}
		float minValue() const						{	return mInfo.minValue;			}
		float minControLimitValue() const			{	return mInfo.minControlLimit;	}
		float maxControlLimitValue() const			{	return mInfo.maxControlLimit;	}
		bool isAsync() const						{   return mInfo.async;				}
		bool isFixup() const						{	return mInfo.fix;				}
		float offsetValue() const					{	return mInfo.offsetValue;		}
		bool isDebugEnable() const					{	return mInfo.debug;				}
		QString type() const						{   return mInfo.type;				}
		QString debugPath() const					{	return mInfo.debugPath;			}
		bool isEnable() const						{	return mInfo.enable;			}
		bool isEvaluable() const					{	return mInfo.evaluate;			}
		bool isAuxiliary() const					{	return mInfo.auxiliary;				}
		QString option(QString option, QString defaultValue = QString()) const;
		QMap<QString,QString> options() const { return mInfo.options; };

		void setName(const QString& name)			{	mInfo.name = name;		}
		void setAsyncMode(bool async)				{   mInfo.async = async;	}
		void setDebugPath(QString path);
		void enableDebug(bool enable = true)		{	mInfo.debug = enable;	}
		void disableDebug(bool disable = true)		{	mInfo.debug = !disable;	}
		void setOptions(QMap<QString, QString> options);
		void setOffsetValue(qreal value)			{	mInfo.offsetValue = value; }
		void setEnable(bool enable)					{	mInfo.enable = enable; }
		void setEvaluable(bool evaluate)			{	mInfo.evaluate = evaluate; }
		void setAuxiliary(bool ghost)				{	mInfo.auxiliary = ghost;		}
		virtual QWidget* getHandleWindget(QWidget* parent = nullptr);
		virtual QDomElement createXmlMeasTag(QDomDocument* doc);

	private:
		bool isAllLoaded();
		bool checkEntities();
		virtual void evaluateResult();							// Sobrecargar en caso de querer evaluar la medida en base a otros criterios (Poros)
		virtual bool createXmlResultTag() { return false; }		// Sobrecargar en caso de querer personalizar el tag xml para la medida y retornar true
		QMap<QString, QString> parseOptions(QString options);
		bool parseMeasurement(QDomElement* e);

	public:
		static Measurement* LoadPlugin(const QString& pluginType, const QString& pluginPath, MeasurementPool* poolParent = nullptr);
		static Measurement* LoadPlugin(QDomElement &e, QString pluginsPath, MeasurementPool* poolParent = nullptr);

		friend class MeasurementWidget;
};

}

#endif // MEASUREMENT_H
