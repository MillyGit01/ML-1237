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
 * @file AtSensorCore.h
 * @author Daniel Pérez García
 * @date 2020/05/20
 */
#ifndef SENSOR_AT_KERNEL_H
#define SENSOR_AT_KERNEL_H

#include "AtSensorChunkData.h"

#include <QThread>
#include <QDateTime>
#include <QVector3D>
#include <QElapsedTimer>

#include <cvb/_cexports/c_core.h>
#include <cvb/_cexports/c_core_3d.h>
#include <cvb/_cexports/c_img.h>
#include <cvb/device_factory.hpp>
#include <cvb/core_3d.hpp>
#include <opencv2/opencv.hpp>


//#define __AT_FLOAT_DATA_TYPE__
#ifdef __AT_FLOAT_DATA_TYPE__
typedef float AtDataType;
struct CVC3DPointF;
typedef Cvb::CExports::CVC3DPointF AtCVC3DPoint;
#else
typedef double AtDataType;
struct CVC3DPointD;
typedef Cvb::CExports::CVC3DPointD AtCVC3DPoint;
#endif


class CVQtDisplay;
class CVQtImage;
class QTimer;


struct CV3DPointsComposite;

typedef std::shared_ptr<AtCVC3DPoint> AtCVC3DPointPtr;
typedef std::shared_ptr<Cvb::StreamImage> StreamImgPtr;
typedef std::shared_ptr<CV3DPointsComposite> AtCV3DPointsCompositePtr;


#define CVC_ERROR_FROM_HRES(h)   ((h) & 0x7FFFFFFF)

struct CV3DPointsComposite
{
		AtCVC3DPoint *points;
		Cvb::CExports::CVCOMPOSITE composite;
		size_t size;

		~CV3DPointsComposite()
		{
			Cvb::CExports::ReleaseObject(composite);
		}
};


struct AtFrameData
{
		QDateTime time;
		Cvb::ImagePtr img_dc0 = nullptr;
		Cvb::ImagePtr img_dc1 = nullptr;
		Cvb::ImagePtr img_dc2 = nullptr;        // Imagen z en todos los modos
		Cvb::Calibrator3DPtr calibrator = nullptr;
		cv::Mat cvImg_dc2;
		cv::Mat cvImg_dc1;
		cv::Mat cvImg_dc0;
		int pointsCount = -1;
		AtCV3DPointsCompositePtr pointsComposite = nullptr;
		bool isValid() { return pointsCount != -1; }
		const std::type_info& getDataType() { return typeid(AtDataType); }
		QList<AtSensorChunkData::AcqInfo> chunkData;
};
typedef	QList<AtFrameData> AtFrame;



//!
//! \brief The AtsInfo struct
//! Estructura de configuración del sensor
//!
struct AtsInfo
{
		QString settingsFolder;
		QString binPath;
		int port;
		int serial;
		int timeoutAcquisition_ms = 50000000;	//TODO: añadir posibilidad de carga por xml
};

class QMutex;
class QSemaphore;

//!
//! \brief The AtSensorCore class
//! Clase principal del sensor AT. Se encarga de la interacción con la librería del sensor y de producir y almacenar los frames de resultado a consumir por AtSensorBase.
//!
class AtSensorCore: public QThread
{
		Q_OBJECT

	public:
		enum DCchannel { DC0 = 0x01, DC1 = 0x02, DC2 = 0x04};
		Q_DECLARE_FLAGS(DCchannels, DCchannel)

	private:
		Cvb::DevicePtr mDevice = nullptr;			//!< Objeto device de control del sensor
		Cvb::Calibrator3DPtr mCalib = nullptr;		//!< Objeto de calibración del sensor
		bool mAcquiring = false;					//!< Flag de adquisición.
		bool mTestMode = false;						//!< Flag de modo test. Solo visualización.
		AtsInfo mAtInfo;							//!< Descripción del sensor a abrir
		bool mPointsOutputEnable = true;			//!< Habilitar/deshabilitar generación de puntos xyx calibrados

		qreal mProfilesRate;
		DCchannels mOutChannels = DC2;				//!< Canales a adquirir
		int mChannelsCount = 0;
		int mOutAoisCount = 1;						//!< Número de Aois a adquirir
		int mProfilesPerFrame = -1;                 //!< Tamaño del frame
		int mProfileWidth;
		int mPayloadSize = 0;
		bool mChunkMode = false;
		QList<AtFrame> mBuffer;						//!< Buffer de frames adquiridos
		AtFrame mLastFrame;
		int mOverloadedSize = 10;					//!< Número de frames en buffer a partir del cúál se comienza a lanzar warning.
		QMutex* mBufferMutex;						//!< Mutex de protección de buffer
		QSemaphore* mStopSemaphore;					//!< Semáforo de espera a finalización de adquisición

		QVector3D mInitPos = QVector3D(0,0,0);		//!< Posición inicial de adquisición
		QVector3D mInitOri = QVector3D(0,0,0);		//!< Orientación inicial de adquisición

		int mCountFrame = 0;						//!< Cuenta de frames total desde inicio de adquisición

	public:
		//!
		//! \brief AtSensorCore
		//! Constructor
		//! \param info Información para busqueda y configuración del sensor
		//!
		explicit AtSensorCore(AtsInfo info);

		//!
		//! \brief ~AtSensorCore
		//! Destructor
		//!
		~AtSensorCore();

		//!
		//! \brief startAcquisition
		//! Función de cominenzo de adquisición.
		//! \note La adquisición es lanzada en un nuevo hilo por lo que puede exisitir un pequeño delay en el comienzo (< 1ms por lo normal)
		//! \return Devuelve false en caso de no poder abrir el dispositivo
		//!
		bool startAcquisition();

		//!
		//! \brief stopAcquisition
		//! Función de finalización de adquisición.
		//! \note Esta función queda bloqueada a la espera de que el hilo de adquisición se cierre completamente.
		//! \return
		//!
		bool stopAcquisition();

		//!
		//! \brief openDevice
		//! Está función busca y prepara el dispositivoi para su uso en base a los parámetros de AtInfo
		//! \return
		//!
		bool openDevice();

		//!
		//! \brief isReady
		//! Comprueba si el dispositivo está abierto
		//! \return
		//!
		bool isReady()              {   return mDevice != nullptr;  }

		//!
		//! \brief isAcquiring
		//! Comprueba si el el flag mAcquiring está activo.
		//! \return
		//!
		bool isAcquiring()          {   return mAcquiring;  }


		//!
		//! \brief takeFrame
		//! Saca  y devuelve el siguiente frame del buffer de adquisición.
		//! \note En caso de no existir frame devuelve un frame invalido. Se recomienda comprobar si el frame es válido antes de su uso.
		//! \return Frame devuelto.
		//!
		AtFrame takeFrame();

		//!
		//! \brief getBufferFrameCount
		//! Devuelve el número de frames pendientes en el buffer de adquisición.
		//! \return
		//!
		int getBufferFrameCount();

		//!
		//! \brief getFrameSinceStart
		//! Devuelve el número de frames adquiridos desde el inicio de la adquisición.
		//! \return
		//!
		int getFrameSinceStart()       {   return mCountFrame;}

		//!
		//! \brief getParameter
		//! Devuelve el parámetro solicitado en formato QVariant
		//! \param name Nombre del parámetro
		//! \return Valor del parámetro
		//! \note En caso de no encontrar el parámetro se devuelve un QVariant inválido.
		//!
		QVariant getParameter(QString name);

		//!
		//! \brief getCalibrator
		//! Clase de calibración configurada del sensor.
		//! \return
		//!
		Cvb::Calibrator3DPtr  getCalibrator()		{	return mCalib;		}


		qreal getProfilesRate() const				{	return mProfilesRate;	}

		//!
		//! \brief getOutputChannels
		//! Devuelve los canales activos.
		//! \return
		//!
		DCchannels getOutputChannels() const		{	return mOutChannels;	}


		int getProfilesPerFrame() const             { return mProfilesPerFrame;  }


		int getAoisCount() const						{ return mOutAoisCount; }


		int getChannelsCount() const { return mChannelsCount; }

		//!
		//! \brief getInitialPosition
		//! Devuelve la posición inicial de adquisición.
		//! \return
		//!
		QVector3D getInitialPosition() const		{	return mInitPos;	}

		//!
		//! \brief getInitialOrientation
		//! Devuelve la orientación inicial de adquisición.
		//! \return
		//!
		QVector3D getInitialOrientation() const		{	return mInitOri;	}

		//!
		//! \brief setInitPosition
		//! Define la posición y orientación inicial de adquisición.
		//! \param pos Posición inicial
		//! \param ori Orientacion inicial
		//! \note Tanto la posición como la orientación inicial no pueden ser redefinidas durante la adquisición.
		//!
		void setInitPosition(QVector3D pos, QVector3D ori);

		//!
		//! \brief setParameter
		//! Define el valor del parámetro solicitado
		//! \param name Nombre del parámetro
		//! \param value Valor del parámetro en formato QString
		//! \param writeLog Informa del parámetro cambiado por log.
		//! \return
		//!
		bool setParameter(QString name, QString value = "-1", bool writeLog = true);

		//!
		//! \brief setDiscardFrames
		//! Activa el modo test por el cual solo se toman frames sin añadirlos al buffer. Útil para configuraciones previas.
		//! \param discard
		//!
		void setTestMode(bool enable)		{ mTestMode = enable; }


		//!
		//! \brief CreateDevice
		//! Función estática encargada de crear y abrir el sensor especificado
		//! \param serial	Serial del sensor a crear
		//! \param binPath Path al bin de configuración
		//! \param port Puerto del sensor
		//! \return Devuelve el puntero inteligente del sensor
		//!
		static Cvb::DevicePtr CreateDevice(int serial, QString binPath, int port);


		//!
		//! \brief SplitImage
		//! Divide la imagen recibida del sensor segun número de aois y canales.
		//! \param in
		//! \param chanels  Canales activos
		//! \param aoisCount Número de aois
		//! \return
		//!
		static QList<QMap<QString, Cvb::ImagePtr>>  SplitImage(Cvb::ImagePtr in, int width, int height, int frameSize,  DCchannels chanels, int aoisCount = 1);


	private:
		//!
		//! \brief run
		//! Hilo principal de adquisición
		//!
		void run() override;

		//!
		//! Función que añade frames al buffer. Uso interno exclusivo.
		//! \brief addFrame
		//! \param result
		//!
		void addFrame(AtFrame result);

		//!
		//! \brief configureDevice
		//! \return
		//!

		//!
		//! \brief loadSensorAtSettings
		//! Carga la configuración del sensor desde el archivo configurado en AtInfo
		//! \return
		//!
		bool loadSensorAtSettings();

		//!
		//! \brief saveSensorAtSettings
		//! Sobrescribe el archivo de configuración cargado desde AtInfo con la configuración actual.
		//! \return
		//!
		bool saveSensorAtSettings();

		void readStartupParameters();

	signals:
		void sg_deviceOpened();
		void sg_deviceClosed();
		void sg_acquisitionStarted();
		void sg_acquisitionStopped();

		friend class AtSensorUI;
		friend class AtSensorOptionsUI;
};
Q_DECLARE_OPERATORS_FOR_FLAGS(AtSensorCore::DCchannels)

#endif // PLUGINSENSORAT_H
