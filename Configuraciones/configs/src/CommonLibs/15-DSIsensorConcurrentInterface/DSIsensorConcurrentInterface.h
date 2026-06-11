/********************************************************************
============================================================================
 Name		: DSIsensorConcurrentInterface.h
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
#ifndef DSIsensorConcurrentInterface_H
#define DSIsensorConcurrentInterface_H

#include "DSIscanConcurrent.h"
#include <QVector3D>
#include <QMutex>

class DSIsensorConcurrentInterface;

#define SENSOR_NO_ERROR	 0
#define SENSOR_PLUGIN_ERROR -1
#define SENSOR_ERR_INIT -2
#define SENSOR_ERR_OPEN -3

#define SENSOR_PARAM_NOT_FOUND -10
#define SENSOR_FUNCTION_NOT_IMPLEMENTED -100

/**
 * @brief The DSIsensorConcurrentInterface class Clase base para la creación de plugins para sensores de medición.
 *  Está versión se basa en la ya existente DSIsensorInteface dándole la opción de realizar cálculos de forma paralela a la adquisición. En está versión los datos son almacenados en un objeto
 *  SensorScanPtr el cúal los tratra y los usa en un hilo a parte.  Es importante recordar que cada vez se inicia una adquisición se ha de generar un nuevo escaneo pisando el último, si nadie lo
 *  ha captura este se elimina automáticamente.
 *  Al comenzar la adquisición se pasa como parámetro la posición del sensor para que el plugin que deriva esta clase asigne la medición a un punto en el mundo real. El sensor debe estar conectado a los encoders de los desplazamientos
 *  para tener en cuenta los movimientos y giros, de esta forma no es necesario sincronización en la adquisición con la lectura de las posiciones de los motores.
 *  El offset que se pasa como parámetro es una corrección para la medición del sensor, si es un palpador podrá ser la corrección de la esfera de palpado, si es HC o triangulación
 *  la corrección en la medición de distancia.
 */


class DSIsensorConcurrentInterface : public QThread
{
		Q_OBJECT

	public:
		static DSIsensorConcurrentInterface* NewSensor(const char *init_xml_file);
		static bool FreeSensor(DSIsensorConcurrentInterface* gauge);

		DSIsensorConcurrentInterface(QString name = QString(), int id = -1);
		virtual  ~DSIsensorConcurrentInterface() { }

		virtual int initialize()  = 0;
		virtual int close() = 0;
        virtual int startAcquisition(QVector3D startPos, QVector3D startOri, QDateTime = QDateTime::currentDateTime()) = 0;					//!< Comienza la adquisición y medida, se debe reimplementar en las clases derivadas. Los valores de los parámetros indican la posición del sensor en el momento de inicio de la adquisición y su orientación.
		virtual int stopAcquisition() = 0;															//!< Para la adquisición y medida, se debe reimplementar en las clases derivadas. Se pasa la orientación final por si no hubiera datos de encoder y fuera necesario interpolar.
		virtual int setParam(QString name, QString value, bool writeLog = true) = 0;				//!< Pasamos cualquier parámetro y que sea el plugin quien lo interprete.
		virtual int forceStop()		 { return stopAcquisition(); }									//!< Fuerza la parada del sensor para los casos en que el sensor no detiene la adquisición entre escaneos.
		virtual bool waitAcquisitionFinish(int timeout = 10000)	 { (void) timeout; return false; }  //!< Función de bloqueo a la espera de la finalización de la adquisición

		virtual QVector3D startPosition() const				{ return mStartPosition; }
		virtual QVector3D startOrientation() const			{ return mStartOrientation; }
		virtual QVector3D offset() const					{ return mOffsetPosition; }

		virtual void setStartPosition(QVector3D pos)		{ mStartPosition = pos; }
		virtual void setStartOrientation(QVector3D ori)		{ mStartOrientation = ori; }
		virtual void setOffet(QVector3D offset)				{ mOffsetPosition = offset;}

		void setOutputRawFilePath(QString outputFilenameIn)	{this->mOutputFilename = outputFilenameIn;}	 //!< Si se pone un nombre válido comienza a escribir en la siguiente muestra, si se pone un nombre vacío para de escribir en la siguiente muestra
		void setSensorName(QString name)					{	this->mSensorName = name;   }
		void getSensorId(int id)							{	this->mSensorId = id; }
		void setScanName(QString name)						{	this->mScanName = name; }					   //!< Nombre del escaneo

		QString getSensorName() const						{	return this->mSensorName;   }
		int getSensorId() const								{	return this->mSensorId; }
		QVector3D standOff() const							{	return mStandoff;   }

		virtual const SensorScanPtr getLastScan() const
		{
			QMutexLocker locker(&mScansMutex);
			return mLastScan;
		}

		virtual const SensorScanPtr takeLastScan()
		{
			QMutexLocker locker(&mScansMutex);
			if(!mScans.isEmpty())
				return mScans.takeLast();
			return nullptr;
		}

		virtual const SensorScanPtr takeNextScan()
		{
			QMutexLocker locker(&mScansMutex);
			if(!mScans.isEmpty())
				return mScans.takeFirst();
			return nullptr;
		}

		virtual const QList<SensorScanPtr> getLastScans() const
		{
			QMutexLocker locker(&mScansMutex);
			const QList<SensorScanPtr> scans = mScans;
			return scans;
		}

		virtual const QList<SensorScanPtr> takeLastScans()
		{
			QMutexLocker locker(&mScansMutex);
			const QList<SensorScanPtr> scans = mScans;
			mScans.clear();
			return scans;
		}
		void releaseScans()	{ takeLastScans(); }
		virtual QWidget* getUI(QWidget* parent = nullptr)	{	(void) parent; return nullptr;  }			   //!< Devuelve el QWidget de la inteface referenciado al padre aportado. Si no tiene interface devolver nullptr;

	protected:
		virtual void addScan(SensorScanPtr scan)
		{
			QMutexLocker locker(&mScansMutex);
			mLastScan = scan;
			mScans.append(scan);
		}


	signals:
		void sgNewScan(SensorScanPtr scan);

	protected:
		typedef DSIsensorConcurrentInterface* (*CreateSensor)(const char*);
		mutable QMutex mScansMutex;
		QList<SensorScanPtr> mScans;            //!< Cuando se acceda a esta variable se ha de proteger con el mutex mScansMutex;
		SensorScanPtr mLastScan;
		QString mSensorName;
		quint8 mSensorId;
		QString mScanName;
		QString mOutputFilename;
		QVector3D mStandoff;
		QVector3D mStartPosition;
		QVector3D mStartOrientation;
		QVector3D mOffsetPosition;
		int mTimeoutRecover;
        QDateTime mStartedDateTime;
};

#endif // DSIsensorConcurrentInterface_H
