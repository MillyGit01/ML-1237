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
 * @file AtSensorBase.h
 * @author Daniel Pérez García
 * @date 2020/05/20
 */
#ifndef SENSOR_AT_BASE_H
#define SENSOR_AT_BASE_H

#include <15-DSIsensorConcurrentInterface/DSIsensorConcurrentInterface.h>
#include "AtSensorCore.h"
#include <QMap>

class QTimer;
class QSemaphore;
//!
//! \brief The AtSensorBase class
//! Esta clase crea y controla la clase de AtSensorCore que gestiona el sensor y actúa como consumidora de frames suministandoselos a la clase derivada.
//!
class AtSensorBase : public DSIsensorConcurrentInterface
{
		Q_OBJECT

	public:
		struct XYZW_FLOAT		{ float x; float y; float z; float w; };
		struct XYZW_DOUBLE		{ double x; double y; double z; double w; };
		struct XYZ_FLOAT		{ float x; float y; float z; };
		struct XYZ_DOUBLE		{ double x; double y; double z; };
		enum WatchdogBehavior	{ DEACTIVATED, CHECK_PARAMETERS, DISABLE_SENSOR };


	protected:
		AtSensorCore* mAt = nullptr;				//!< Clase de generación de frames
		ulong mProfileWidth = -1;                   //!< Ancho del perfil del sensor. \note Se lee internamente de la configuración del sensor
		QVector3D mInitPos;							//!< Posición inicial de adquisición
		QVector3D mInitOri;							//!< Orientación inicial de adquisición
		QString mXmlPath;							//!< Path a xml de configuración
		QMap<QString,QString> mScanSettings;		//!< Párametros de configuración a pasar al escaneo. \note Configurar antes de comenzar adquisición.
		bool mAcquiring = false;					//!< Flag de adquisición
		bool mForceStop = false;					//!< Flag de parada forzosa del sensor
		QSemaphore* mStopSemaphore = nullptr;		//!< Semáforo de control de espera de fin de adquisición.
		AtsInfo mAtInfo;							//!< Descripción del sensor a abrir
		// Watchdog params
		QTimer* mWatchdogTimer = nullptr;			//!< Timer de watchdog
		int mWatchdogTimeout = 60000 * 5;			//!< Tiempo de salto de watchdog
		WatchdogBehavior mWatchdogBehaviour = DEACTIVATED;		//!< Comportamiento de watchdog


	public:
		//!
		//! \brief AtSensorBase
		//! Constructor
		//! \param initXmlFile Archivo de configuración. En caso de no pasar al construir el objeto recordar llamar al método ::loadConfigFromXml().
		//!
		AtSensorBase(const QString& initXmlFile = QString());

		//!
		//! \brief ~AtSensorBase
		//! Destructor
		//!
		virtual ~AtSensorBase();
		//!
		//! \brief initialize
		//! Función de inicialización del sensor. Esta función es la encargada de crear el objeto del sensor mAt y abrirlo.
		//! \note La esctuctura mAtInfo debe estar cargada correctamente antes de llamar a esta función.
		//! \return
		//!
		int initialize() override;

		//!
		//! \brief close
		//! Esta función cierra el sensor eliminando el objeto mAt. Si una adquisición está en marcha se para y se espera a que esta haya finalizado.
		//! \return
		//!
		int close() override;


		//!
		//! \brief startAcquisition
		//! Función encargada de iniciar el hilo de adquisición de un nuevo escaneo.
		//! \param initialPositionIn Posición Inicial del sensor
		//! \param initialOrientationIn Orientaión inicial del sensor
		//! \param startAcquisitionDateTime Parámetro que sobrescribe la fehca de incio del escaneo
		//! \return Código de error
		//! \note Esta función intentará inicializar el sensor en caso de ser llamar antes de iniciarlo.
		//! \note La adquisición se inicia en un nuevo hilo por lo que no es inmediata (por lo normal < 1ms)
		//!
		//!
		int startAcquisition(QVector3D initialPositionIn, QVector3D initialOrientationIn,QDateTime startAcquisitionDateTime = QDateTime::currentDateTime()) override;

		//!
		//! \brief stopAcquisition
		//! Función encargada de detener la adquisición. Está función queda bloqueada hasta que el hilo de adquisición termine.
		//! \return Código de error
		//!
		int stopAcquisition() override;

		//!
		//! \brief forceStop
		//! Fuerza la parada  del sensor. La principal diferencia es que el escaneo en marcha es descartado.
		//! \return
		//!
		int forceStop() override;


		//!
		//! \brief waitAcquisitionFinish
		//! Esta función comprueba si el hilo principal está en marcha devolviendo true si es así.
		//! \param timeout Timeout máximo de espera (Protegido a > 1ms)
		//! \return  Devuelve true si el sensor ha terminado
		//! \note Esta función cobra sentido cuando la parada del sensor está controlado por el propio sensor, por ejemplo: cuenta de perfiles, tiempo.
		//! Por el momento estos casos se han de controlar a través de una clase derivada.
		//!
		bool waitAcquisitionFinish(int timeout = 10000) override;

		//!
		//! \brief setParam
		//! Función encarga de configurar los parámetros externamente.
		//! \param name Nombre del parámetro
		//! \param value Valor del parámetro
		//! \param writeLog Imprime al modificación del parámetro
		//! \return Código de error
		//! \\note En caso de querer pasar parámetros al escaneo estos han de comenzar por "scan::"
		//! \\note En caso de querer limpiar los parámetros del escaneo usar "scan::clearScanSettings"
		//!
		int setParam(QString name, QString value, bool writeLog = true) override;

		//!
		//! \brief getParam
		//! Devuleve el parámetro solicitado.
		//! \param name
		//! \return Valor del parámetro en QVariant
		//! \warning Es recomendable comprobar si el QVariant devuelto es válido y del tipo esperado.
		//!
		QVariant getParam(QString name) const;


		//!
		//! \brief getUI
		//! Devuelve el widget de control y visualización del sensor.
		//! \param parent Objeto padre del widget en caso de ser necesario
		//! \return  QWidget
		//! \note
		//!
		QWidget* getUI(QWidget* parent = nullptr) override;

		//!
		//! \brief loadConfigFromXml
		//! \param xmlPath Path al archivo de configuración
		//! \return Devuelve true si la carga ha sido correcta
		//!
		virtual bool loadConfigFromXml(const QString& xmlPath);

		//!
		//! \brief getFramesSinceStarted
		//! Devuelve el número de frames desde el comienzo de la adquisición
		//! \return Número de frames
		//!

		int getFramesSinceStarted() const;

	protected:
		//!
		//! \brief started
		//! Función virtual pura que informa a la clase derivada del comienzo de una nueva adquisición.
		//! \note En esta función se recomienda crear el escaneo del tipo deseado
		//!
		virtual void started(int aoisCount)  = 0;

		//!
		//! \brief stopped
		//! Función virtual pura que informa a la clase derivada de la finalización de la adquisición.
		//!
		virtual void stopped()  = 0;

		//!
		//! \brief newAcquisition
		//! Está función virtual pura llama a la clase derivada cada vez que recibe un nuevo frame del AT
		//! \param frame Nuevo frame adquirido
		//! \note En esta función se recomienda alimentar al escaneo creado
		//! \note En caso de realizar cálculos en esta función tener en cuenta que se puede ralentizar el consumo de frames en caso de que el tiempo de estos sea excesivo.
		//!
		virtual void newAcquisition(AtFrame frame) = 0;

	private:
		//!
		//! \brief run
		//! Hilo principal de adquisición encarga de consumir frames del core y suministrarselos a las clases derivadas.
		//!
		void run() override;

	private slots:
		//!
		//! \brief onWatchDog
		//! Slot que lanza la acción del watchdog
		//!
		void onWatchDog();



};


#endif // SENSOR_AT_BASE_H

