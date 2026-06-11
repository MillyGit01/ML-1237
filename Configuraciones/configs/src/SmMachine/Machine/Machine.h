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
 * @file Machine.h
 * @author Daniel Pérez García
 * @date 2020/08/19
 * @brief Clase base principal de SmMachine
 */

#ifndef MACHINE_H
#define MACHINE_H

#include <QThread>
#include <QDateTime>
#include <QMap>
#include <QSharedPointer>
#include <QMutex>
#include <QElapsedTimer>

class DSIsensorConcurrentInterface;
class DSImotorInterface;

namespace Sm
{

class MeasurementPool;
typedef QSharedPointer<MeasurementPool> MeasurementPoolPtr;

class MachineSequence;
typedef QSharedPointer<MachineSequence> MachineSequencePtr;

class MachineKinematics;
typedef QSharedPointer<MachineKinematics> SmKinematicsPtr;

class Machine : public QThread
{
        Q_OBJECT

    public:
        enum MessageType { INFO, WARNING, ALARM };

    private:

        QString mName;							//!< Nombre de la máquina
        QString mMachineXmlConfigPath;			//!< Path a archivo de configuración xml de la máquina
        QString mMachineConfigsPath;			//!< Path a directorio de archivos de configuración de la máquina

        QString mMotorConfigPath;				//!< Path a archivo de configuración xml de los motores
        QString mKinematicsConfigPath;			//!< Path a archivo de configuración xml de la cinemática
        QStringList mSensorsConfigPath;			//!< Path a archivo de configuración xml de los sensores

        QString mScriptsFolder;					//!< Path a directorio de scripts
        QString mDataFolder;					//!< Path a directorio donde se guardarán los datos

        QString mCurrentScriptName;				//!< Nombre de la receta actual
        int mCurrentScriptId = -1;				//!< Id del script actual

        QDateTime mInitSeqDate;					//!< Fecha de inicio de última secuencia.
        QElapsedTimer mSequenceElapsed;			//!< Tiempo de ciclo de la última secuencia

        QMutex mRoutineMutex;					//!< Mutex de bloqueo de la rutina principal
        int mCurrentEntity = -1;				//!< Entidad de secuencia actual. Si el valor es negativo la secuencia no ha comenzado
        int mCurrentEntityAction = 0;			//!< Acción seleccionada de la entidad  se secuencia actual (mCurrentEntity)
        int mThreadSleep = 1;					//!< Marca la frecuencia del hilo principal 1ms -> 1kHz.
        bool mRunningFlag = false;				//!< Flag de inicio de hilo principal
        bool mAbortFlag = false;				//!< Flag de paro de secuencia
        bool mInitialized = false;				//!< Informa de si la máquina está inicializada
        bool mPaused = false;					//!< Máquina pausada. Si se recibe la orden de iniciar no se comenzará hasta que esta variable sea true.

    protected:
        DSImotorInterface* mMotorController = nullptr;
        QMap<int,DSIsensorConcurrentInterface*> mSensors;
        SmKinematicsPtr mKinematics = nullptr;
        MachineSequencePtr mSequence = nullptr;
        //QList<MeasurementPoolPtr> mParts;
        QList<MeasurementPoolPtr> mCalculatingParts;
        QList<MeasurementPoolPtr> mReadyParts;

    public:
        explicit Machine(const QString& xmlPath);
        virtual ~Machine()											{	release();	 }

        //!
        //! \brief initialize
        //! Inicializa la máquina cargando todos lo elementos dependiendes: sensores, motores, cinemática, etc.
        //! Esta función llama a la función virtual pura initializating para que la clase derivada cargue sus propios elementos.
        //! \return true = máquina inicializada correctamente false = fallo al inicializar la máquina
        //!
        bool initialize();

        //!
        //! \brief finalize
        //! Elimina todos los elementos dependientes creados durante la inicialización.
        //! Esta función llama a la función virtual pura finalizating() para que elimnine todos los elementos propios creados durante la inicialización.
        //! \warning !OJO! No llamar a esta función en el destructor de la clase derivada.
        //!
        void finalize();

        //!
        //! \brief pause
        //! Pausa el comienzo de nuevas secuencias sin detener la rutina principal.
        //! \note Cuando se llama a esta función cuando una secuencia está en marcha la secuencia no es abortada.
        //!
        void pause()								{	mPaused = true;		}

        //!
        //! \brief resume
        //! Reanuada el comienzo de nuevas secuencias.
        //! \warning ¡OJO! Tener en cuenta que si en el momento que se reanuda se está recibiendo la orden de inicio la secuencia comenzará inmediatamente.
        //!
        void resume()								{	mPaused = false;	}


        //!
        //! \brief startMachine
        //! Lanza la rutina principal
        //!
        void startMachine();

        //!
        //! \brief stopMachine
        //! Detiene la rutina princiapal
        //!
        void stopMachine();


        //!
        //! \brief readXml
        //! Función encargada de cargar la configuración básica de la máquina desde un archivo xml.
        //! \param xmlPath path al xml de configuración
        //! \note En caso de sobrecargar esta función llamar a la función base en la llamada para que la configuración se cargue correctamente.
        //! \return true = ok - false = fallo al cargar el xml
        //!
        virtual bool readXml(QString xmlPath);



        //!
        //! \brief getUI
        //! Función virtual encargada de devolver el UI de la aplicación.
        //! En caso de no sobrecargar se devuelve nullptr, por lo que se recomienda comprobar el puntero devuelto antes de usarlo.
        //! \param parent Padre de widget
        //! \return  widget de la máquina
        //!
        virtual QWidget* getUI(QWidget* parent = nullptr)	{	(void) parent; return nullptr;	}


        //! Getters simples
        bool isInitialized() const					{	return mInitialized;	 }
        bool isSequenceStarted() const				{	return mCurrentEntity != -1; }
        bool isPaused() const						{	return mPaused;		}
        bool isAborting() const						{	return mAbortFlag; }
        QString getName() const						{	return mName; }
        QString getScriptName()						{	return mCurrentScriptName; }
        int  getCurrentEntity() const				{	return mCurrentEntity;	}
        QString getScriptsPath() const				{	return mScriptsFolder;	}
        QString getCurrentScripthPath() const		{	return mCurrentScriptName;	}
        QString getConfigsPath() const				{	return mMachineConfigsPath;		}
        qint64 getSequenceElapsed() const			{	return mSequenceElapsed.elapsed();	}
        int getCurrentScriptId() const				{	return mCurrentScriptId;	}
        QDateTime getInitSeqDate() const			{	return mInitSeqDate; }
        QMap<int, QString> getAvailableScripts() const;
        DSIsensorConcurrentInterface *getSensor(int id) const;
        int getSensorCount() const;


        //!
        //! \brief setScript
        //! Esta función define la receta a cargar. ¡OJO! No carga la receta, la receta se carga una vez se recibe la orden de inicio.
        //! \param scriptId identificación de la receta
        //! \return  true
        //!
        bool setScript(int scriptId);


    private:
        //!
        //! \brief run
        //! Hilo de la rutina principal de la aplicación. Se lanza mediante la función startMachine()
        //!
        void run() override;

        //!
        //! \brief prepareSequenceExec
        //! Función encargada de cargar la receta seleccionada.
        //! \return  true = receta cargada correctament false = error al cargar la receta
        //!
        virtual bool prepareSequenceExec();


        //!
        //! \brief calculatesExec
        //! Comprueba si los cálculos de algunas de las secuencias han terminado.
        //!
        virtual void calculatesExec();


        virtual void entityExec();


        //!
        //! \brief abortExec
        //! Función encarga de parar y controlar la secuencia en caso de que sea necesario abortarla.
        //!
        virtual void abortExec();

        //!
        //! \brief release
        //! Cierra y elimina todos los objetos creados por la clase Machine.
        //! \return
        //!
        bool release();

        //!
        //! \brief releaseMeasurements
        //! Libera la las mediadas de memoria.
        //!
        void releaseMeasurements();


    protected:
        //!
        //! \brief initialization
        //! Esta función virtual pura llama a la clase derivada una vez ha terminado la inicialización básica de SmMachine.
        //! En la implementación de esta función se recomienda inicializar todos los sistemas controlados por la clase derivada: comunicaciones, sensores ajenos a la medición, etc
        //! \note En caso de no ser necesario su uso retornar true directamente.
        //! \return false = Inicialización de la derivada fallida  - true - Inicialización de la derivada correcta
        //!
        virtual bool initializating() = 0;

        //!
        //! \brief finalizating
        //! Esta función virtual pura llama a la clase derivada cuando se está cerrando la máquina para que elimine todos los elementos propios creados durante la inicialización.
        //!
        virtual void finalizating() = 0;

        //!
        //! \brief startingMachineRoutine
        //! Esta función virtual pura llama a la clase derivada una vez comienza el hilo principal de la ejecución.
        //! En la implementación de esta función se recomienda dejar todos los elementos en condiciones iniciales
        //! \note En caso de no ser necesario su uso retornar true directamente.
        //! \return false = Fallo en clase derivada, se sale del hilo principal  - true - Todo OK. Continua ejecución.
        //!
        virtual bool startingMachineRoutine() = 0;

        //!
        //! \brief stoppingMachineRoutine
        //! Esta función virtual pura llama a la clase derivada cuando el hilo principal está a punto de cerrarse
        //! En la implementación de esta función se recomienda dejar todos los elementos en condiciones iniciales
        //!
        virtual void stoppingMachineRoutine() = 0;

        //!
        //! \brief checkingStatus
        //! Esta función virtual pura llama a la clase derivada en cada iteración del bucle de control.
        //! En la implementación de esta función  se controla el estado de la máquina: comunicaciones perdidas, alarmas.
        //! Además se recomienda su uso para todo tipo de comprobaciones periódicas de la máquina aunque sean ajenas al estado de la máquina.
        //! \note Si se devuelve no ok y la secuencia está en marcha se abortará atuomáticamente.
        //! \note  Si se devuelve no ok ,la secuencia no ha comenzado y se recibe la orden de inicio la secuencia no comenzará.
        //! \note  Recordar que está función de encuentra en el bucle de control por lo que todas las operaciones internas han de ser los más rápidas posible y no bloquear el hilo de ejecución en ningún momento.
        //! \return false = Estado no ok  - true - Estado ok
        //!
        virtual bool checkingStatus() = 0;

        //!
        //! \brief startSequenceCondition
        //! Esta función virtual pura llama a la clase derivada en cada iteración del bucle de control siempre y cuando la secuencia no haya comenzado
        //! En la implementación de esta función  se controla el inicio de la secuencia de medición. Las condiciones de estado (auto, manual, pruebas, etc) han de ser controladas por la clase derivada.
        //! \note  Se recomienda llamar a la función setScript dentro de está función ya que es un buen momento para controlar el cambio de recetas.
        //! \note  Recordar que está función de encuentra en el bucle de control por lo que todas las operaciones internas han de ser los más rápidas posible y no bloquear el hilo de ejecución en ningún momento.
        //! \return false = no comenzar secuencia - true - Comenzar secuencia
        //!
        virtual bool startSequenceCondition() = 0;


        //!
        //! \brief startingSequence
        //! Función virtual que informa a la clase derivada de que la secuencia ha comenzado.
        //! \note En caso de ser necesario se puede abortar la secuencia llamando a la función abortSequence()
        //!
        virtual void startingSequence() { };
        //!
        //! \brief finishingSequence
        //! Función virtual que informa a la clase derivada de que la secuencia ha terminado.
        //!
        virtual void finishingSequence() { };

        //!
        //! \brief abortingSequence
        //! Función virtual que informa a la clase derivada que la secuencia ha abortado. En esta función se recomienda restaurar la clase derivada a condiciones iniciales.
        //!
        virtual void abortingSequence(){ };

        //!
        //! \brief startingEntity
        //! Función virtual que informa a la clase derivada de que se ha comenzado una nueva entidad.
        //! \note En caso de ser necesario se puede abortar la secuencia llamando a la función abortSequence()
        //!
        virtual void startingEntity() { };

        //!
        //! \brief finishingEntity
        //! Función virtual que informa a la clase derivada de que se ha finalizado una entidad
        //! \note En caso de ser necesario se puede abortar la secuencia llamando a la función abortSequence()
        //!
        virtual void finishingEntity() { };

        //!
        //! \brief abortingAction
        //! Función virtual que informa a la clase derivada de que una acción está abortando
        //!
        virtual void abortingAction() { };

        //!
        //! \brief measurementsReady
        //! Esta función virtual pura llama a la clase derivada cuando se han terminado los cálculos de una secuencia y le pasa el  MeasurementPoolPtr (Puntero inteligente) con los resultados.
        //! Una vez se sale de la función el MeaurementPoolPtr es eliminado a menos que sea almacenado por la clase derivada
        //! \note Recordar que los cálculos trabajan en su propio hilo y estos terminan de manera totalmente asincrona a su secuencia.
        //! \param m MeasurementPool que ha terminado los cálculos.
        //!
        //!
        virtual void measurementsReady(MeasurementPoolPtr m) = 0;

        //!
        //! \brief settingNewScript
        //! Función virtual que informa de que se ha cargado una nueva receta. Util para cargar otro tipo de información ajena a la secuencia o medidas pero útil para la clase derivada (achivo .info por ejemplo)
        //! \param scriptId	Número de identificación del script
        //! \param name	Nombre del script
        //! \param pathFolder Directorio del script
        //! \return true = ok , false = cancelar carga del nuevo script
        //!
        virtual bool settingNewScript(int scriptId, QString name, QString pathFolder) { Q_UNUSED(scriptId) Q_UNUSED(name) Q_UNUSED(pathFolder) return true; }

        //!
        //! \brief defineSequenceName
        //! Función virtual que devuelve el nombre de la secuencia actual lo que definirá el nombre de los archivos de guardado. Si se retorna un QString vacio el nombre de la secuencia pasa a ser el del script.
        //!
        virtual QString defineSequenceName()		{ return QString(); }


        //!
        //! \brief emitMachineMessage
        //! Función encarga de lanzar mensaje de máquina según MachineErrors.h. Tambien se puede y se recomienda enviar mensaje de máquina desde la clase derivada.
        //! \param mssg	Contenido del mensaje
        //! \param type Tipo de mensaje
        //!
        void emitMachineMessage(const QString& mssg, Machine::MessageType type = Machine::INFO) { emit sgMachineMessage(mssg, type);}

        //!
        //! \brief lockRoutine
        //! Bloquea la rutina principal al inicio del ciclo
        //!
        void lockRoutine()		{	mRoutineMutex.lock();	}

        //!
        //! \brief unlockRoutine
        //! Desbloquea la rutina principal al inicio del ciclo
        //!
        void unlockRoutine()	{	mRoutineMutex.unlock();	}

        //!
        //! \brief abortSequence
        //! Aborta la secuencia actual
        //!
        void abortSequence()	{	mAbortFlag = true;	}

        //!
        //! \brief abortRunning
        //! Aborta la rutina principal
        //!
        void abortRoutine()		{	mAbortFlag = true; mRunningFlag = false;		}

    signals:
        /**
        * Grupo de señales para informar a clases externas.
        * Se recomienda realizar la conexión en Qt::DirectConnection.
        **/
        void sgInitialize();
        void sgStarted();
        void sgStopped();
        void sgSequenceStarted();
        void sgSequenceFinished();
        void sgSequenceAborted();
        void sgEntityStarted(int);
        void sgEntityFinished(int);
        void sgMeasurementReady();
        void sgMachineMessage(QString message, Machine::MessageType type = Machine::INFO);

        friend class MachineAction;
};
}
#endif // MACHINE_H
