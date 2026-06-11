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
 * @file Machine.cpp
 * @author Daniel Pérez García
 * @date 2020/08/19
 */

#include "Machine.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <30-DSImotorInterface/DSImotorInterface.h>
#include <15-DSIsensorConcurrentInterface/DSIsensorConcurrentInterface.h>
#include <QVector3D>
#include <QDir>
#include <SmMachine/MachineKinematics/MachineKinematics.h>
#include "MeasurementPool.h"
#include "MachineScriptReader.h"
#include "MachineSequence.h"
#include "MachineEntity.h"
#include "MachineAction.h"
#include "MachineErrors.h"


//#define  ACTION_DEBUG_ENABLE
#ifdef ACTION_DEBUG_ENABLE
#define  ACTION_DEBUG(__STR__)  DSI_LOG_1(__STR__);
#else
#define  ACTION_DEBUG(__STR__)
#endif


namespace Sm {

Machine::Machine(const QString& xmlPath)
{
    readXml(xmlPath);
    qRegisterMetaType<Sm::Machine::MessageType>("MessageType");
    qRegisterMetaType<Sm::Machine::MessageType>("Machine::MessageType");
    qRegisterMetaType<Sm::Machine::MessageType>("Sm::Machine::MessageType");
}

bool Machine::initialize()
{

    DSI_LOG_1(TR("Initializing machine ") << mName << "...");
    emitMachineMessage(I00_00_01);
    if(mInitialized)
    {
        DSI_LOG_WARNING(TR("%1 - System is already initialized.").arg(this->metaObject()->className()));
        return false;
    }
    auto cancelInitialization = [&]()
    {

        DSI_LOG_1(TR("Aborting machine ") << mName << " initialization.");
        mInitialized = false;
        release();
    };

    DSI_LOG_1(TR("Creating sensors..."));
    for(int i = 0; i < mSensorsConfigPath.count(); i++)
    {
        DSIsensorConcurrentInterface* sensor = DSIsensorConcurrentInterface::NewSensor(QString(mMachineConfigsPath + mSensorsConfigPath.at(i)).toStdString().c_str());
        if(!sensor)
        {
            cancelInitialization();
            emitMachineMessage(E00_01_01,Machine::ALARM);
            return false;
        }
        if(mSensors.contains(sensor->getSensorId()))
        {
            delete  sensor;
            cancelInitialization();
            return false;
        }
        mSensors.insert(sensor->getSensorId(),sensor);
    }
    if(mMotorController)
    {
        DSI_LOG_WARNING(TR("%1 - Motor controller is already initialized").arg(this->metaObject()->className()));
        cancelInitialization();
        emitMachineMessage(E00_01_00,Machine::ALARM);
        return false;
    }


    if(!mMotorConfigPath.isEmpty())
    {
        DSI_LOG_1(TR("Creating motor controller..."));
        mMotorController = DSImotorInterface::NewMotor(QString(mMachineConfigsPath + mMotorConfigPath).toStdString().c_str());

        if(!mMotorController)
        {
            cancelInitialization();
            emitMachineMessage(E00_01_00,Machine::ALARM);
            return false;
        }
    }

    if(!mKinematics.isNull())
    {
        DSI_LOG_WARNING(TR("%1 - Kinematics is already loaded").arg(this->metaObject()->className()));
        cancelInitialization();
        emitMachineMessage(E00_01_00,Machine::ALARM);
        return false;
    }

    DSI_LOG_1(TR("Loading kinematics machine..."));
    mKinematics = SmKinematicsPtr(new MachineKinematics());

    if(!mKinematics->readXmlFromFile(QString(mMachineConfigsPath +  mKinematicsConfigPath)))
    {
        cancelInitialization();
        emitMachineMessage(E00_01_03,Machine::ALARM);
        return false;
    }
    DSI_LOG_1(TR("Initializing sensors..."));
    for(auto sensor: mSensors)
    {
        if(sensor->initialize())
        {
            cancelInitialization();
            emitMachineMessage((E00_01_04).arg(sensor->getSensorName()),Machine::ALARM);
            return false;
        }
    }

    if(mMotorController)
    {
        DSI_LOG_1(TR("Initializing motor controller..."));
        if(mMotorController->InitController())
        {
            cancelInitialization();
            emitMachineMessage(E00_01_05,Machine::ALARM);
            return false;
        }
    }

    DSI_LOG_1(TR("Initializing machine inheritances..."));
    if(!initializating())
    {
        cancelInitialization();
        return false;
    }

    emit sgInitialize();
    mInitialized = true;
    DSI_LOG_1(TR("%1 - Machine %1 initialized!").arg(mName));
    emitMachineMessage(I00_00_02);
    return true;
}

void Machine::finalize()
{
    this->finalizating();
    release();
    mInitialized = false;
}

bool Machine::release()
{
    mRunningFlag = false;

    DSI_LOG_1(TR("Releasing machine with name ") << mName << "...");

    if(!this->wait(10000))
    {
        DSI_LOG_WARNING(Q_FUNC_INFO << TR("Thread is going to be forced to close!"));
        this->terminate();
    }

    DSI_LOG_1(TR("Releasing motors..."));
    if(mMotorController)
    {
        mMotorController->Stop("-1");
        QThread::msleep(100);
        delete mMotorController;
        mMotorController = nullptr;
    }

    DSI_LOG_1(TR("Releasing sensors..."));
    if(this->wait(10000))
    {
        for(auto sensor: mSensors)
        {
            sensor->stopAcquisition();
            sensor->wait(10000);
            delete sensor;
        }
        mSensors.clear();
    }
    DSI_LOG_1(TR("Releasing kinematics..."));
    mKinematics = nullptr;

    DSI_LOG_1(TR("Releasing sequence..."));
    mSequence = nullptr;

    DSI_LOG_1(TR("Releasing measurements..."));
    releaseMeasurements();

    DSI_LOG_1(TR("Machine %1 released!").arg(mName));
    return true;
}

void Machine::startMachine()
{
    if(!mInitialized)
    {
        DSI_LOG_WARNING(TR("Impossible init auto mode. First initialize the system."));
        return;
    }
    if(mRunningFlag)
    {
        DSI_LOG_WARNING(TR("Auto mode is already running"));
        return;
    }
    mRunningFlag = true;
    this->start();
}

void Machine::stopMachine()
{
    mRunningFlag = false;
}

QMap<int,QString> Machine::getAvailableScripts() const
{
    return MachineScriptReader::getAvailableScripts(mScriptsFolder);
}


bool Machine::setScript(int scriptId)
{
    if(mCurrentEntity != -1)  //TODO Proteger mejor con qmutex
    {
        DSI_LOG_WARNING(TR("Impossible set new script. Sequence is running"));
        return false;
    }
    DSI_LOG_1(TR("Checking new script with id %1").arg(scriptId));
    QMap<int,QString> scripts = getAvailableScripts();

    QList<int> keys = scripts.keys();

    if(!keys.contains(scriptId))
    {
        DSI_LOG_WARNING(TR("%1 - Script with id %2 hasnt been found.").arg(this->metaObject()->className()).arg(scriptId));
        return false;
    }

    if(MachineScriptReader::checkscript(scriptId,mScriptsFolder,this))
    {
        DSI_LOG_1(TR("Current Script: %1 (id: %2).").arg(scripts.value(scriptId)).arg(scriptId));
        mCurrentScriptName = scripts.value(scriptId);

        if(mCurrentScriptId != scriptId)
        {
            if(!settingNewScript(scriptId,mCurrentScriptName,mScriptsFolder))
                return false;
        }

        mCurrentScriptId = scriptId;
        return true;
    }
    emitMachineMessage(E00_02_02,Machine::ALARM);
    DSI_LOG_1(TR("Script %1 invalid to be loaded!").arg(scripts.value(scriptId)));
    return false;
}


bool Machine::readXml(QString xmlPath)
{
    if(mRunningFlag)
    {
        DSI_LOG_WARNING(TR("%1 - Impossible to load configuration file from %2. Machine is running.").arg(this->metaObject()->className()).arg(xmlPath));
        return false;
    }

    CProcesaConfiguracionXml config;
    if(config.LoadFile(xmlPath))
    {
        DSI_LOG_WARNING(TR("%1 - Impossible to load configuration file from %2").arg(this->metaObject()->className()).arg(xmlPath));
        return false;
    }

    bool ok = true;
    ok &= config.GetAttribute("MachineConfig","name",&mName);
    ok &= config.GetAttribute("MachineConfig","path",&mMachineConfigsPath);
    config.GetParameter(QString("ThreadSleep#MachineConfig"),&mThreadSleep,1);
    ok &= config.GetParameter("MotorsConfig#MachineConfig",&mMotorConfigPath);
    ok &= config.GetParameter("Kinematics#MachineConfig",&mKinematicsConfigPath);
    ok &= config.GetParameter("ScriptsFolder#MachineConfig",&mScriptsFolder);
    mSensorsConfigPath.clear();
    ok &= config.GetParameter("Sensor#MachineConfig",&mSensorsConfigPath);

    mMachineXmlConfigPath = xmlPath;

    if(ok)
        DSI_LOG_1(TR("Machine configuration loaded successfully!"));
    else
        DSI_LOG_WARNING(TR("Machine configuration load from %1 failed!").arg(xmlPath));

    return ok;
}

DSIsensorConcurrentInterface *Machine::getSensor(int id) const
{
    if(!mSensors.contains(id))
        return nullptr;
    return dynamic_cast<DSIsensorConcurrentInterface*> (mSensors[id]);
}

int Machine::getSensorCount() const
{
    return mSensors.count();
}

void Machine::run()
{
    DSI_LOG_1(TR("Machine %1 - execution thread started.").arg(this->getName()));

    // 1 - Se informa a la clase derivada de que la rutina comienza
    if(!startingMachineRoutine())
        return;

    emit sgStarted();

    mCurrentEntity = -1;

    bool lastMachineStatus = false;
    while(mRunningFlag)
    {
        QThread::msleep(mThreadSleep);
        QMutexLocker locker(&mRoutineMutex);

        // 2 - Se pregunta a la clase derivada el estado de la máquina
        bool machineIsOk = checkingStatus();

        if(!lastMachineStatus && machineIsOk)
            this->emitMachineMessage(I00_00_00,Machine::INFO);

        lastMachineStatus = machineIsOk;


        // 3 - Si la máquina no está ok y la secuencia está en marcha se aborta
        if(!machineIsOk && this->isSequenceStarted())
            this->abortSequence();

        // 4 - Se comprueba si se ha de abortar la secuencia actual en caso de haber comenzado
        if(this->isAborting())
        {
            if(this->isSequenceStarted())
            {
                this->abortExec();
                emit sgSequenceAborted();
                continue;
            }
            else
                mAbortFlag = false;
        }

        // 5 - Se comprueba si han terminado los cálculos
        calculatesExec();

        // 6 - Se comprueba si la secuencia actual ha terminado
        if(!mSequence.isNull() && mCurrentEntity >= mSequence->entitiesCount())
        {
            if(mCalculatingParts.count() == 0)
            {
                DSI_LOG_ERROR(TR("%1 - Dont exist measuremtpool!").arg(this->metaObject()->className()));
                continue;
            }
            mCalculatingParts.last()->setEntitiesFinished();
            this->emitMachineMessage(I00_00_05);
            emit sgSequenceFinished();
            this->finishingSequence();

            DSI_LOG_1(TR("%1 (Machine %2) - Sequence %3 finished (%4 ms).").arg(this->metaObject()->className()).arg(this->getName())
                      .arg(mSequence->name()).arg(mSequenceElapsed.elapsed()));

            DSI_LOG_1(TR("%1 (Machine %2) - Waiting for sequence start.").arg(this->metaObject()->className()).arg(this->getName()));
            mCurrentEntity = -1;
            continue;
        }

        // 7 - Si la máquina no ha comenzado la secuencia se comprueba si la clase derivada quiere iniciarla
        if(!this->isSequenceStarted())
        {
            if(machineIsOk && startSequenceCondition() && !mPaused)
            {
                if(!prepareSequenceExec())
                    continue;
                emitMachineMessage(I00_00_04);
                mSequenceElapsed.start();
                mCurrentEntity = 0;
                mCurrentEntityAction = 0;
                DSI_LOG_1(TR("Machine %1 sequence started!.").arg(this->getName()));
                startingSequence();
                emit sgSequenceStarted();
                mSequence->resetStartDate();
                emit sgEntityStarted(mCurrentEntity);
                DSI_LOG_1(TR("--------------  Starting entity %1/%2 -------------- ").arg(mCurrentEntity+1).arg(mSequence->entitiesCount()));
            }
            continue;
        }

        // 8 - Si la máquina ha comenzado se llama a la función de ejecución de entidades
        this->entityExec();
    }
    stoppingMachineRoutine();
    releaseMeasurements();
    emit sgStopped();

    DSI_LOG_1(TR("Machine %1 - execution thread stopped.").arg(this->getName()));
}

bool Machine::prepareSequenceExec()
{
    MachineSequencePtr kseq = MachineSequencePtr(new MachineSequence(this));

    auto scripts = getAvailableScripts();
    QString scriptFileBeginning = mScriptsFolder + QDir::separator() + QString::number(scripts.key(mCurrentScriptName))+"_" + mCurrentScriptName+ QDir::separator() + mCurrentScriptName;
    DSI_LOG_1(TR("Loading script scans from : %1").arg(scriptFileBeginning  + ".seq"));
    if(!kseq->readFile(scriptFileBeginning + ".seq"))
    {
        DSI_LOG_WARNING(scriptFileBeginning + ".seq " + TR("failed"));
        abortSequence();
        emitMachineMessage(E00_02_00,Machine::ALARM);
        return false;
    }

    mInitSeqDate = QDateTime::currentDateTime();
    QString name = defineSequenceName();

    if(name.isEmpty())
        name = mCurrentScriptName;

    MeasurementPoolPtr kmeas = MeasurementPoolPtr(new MeasurementPool(name));

    DSI_LOG_1(TR("Loading script measurements from : %1").arg(scriptFileBeginning  + ".meas"));
    if(!kmeas->loadScript(scriptFileBeginning + ".meas"))
    {
        DSI_LOG_WARNING(scriptFileBeginning + ".meas " + TR("failed"));
        emitMachineMessage(E00_02_01,Machine::ALARM);
        abortSequence();
        return false;
    }

    kseq->setName(mCurrentScriptName);
    mSequence = kseq;

    mCalculatingParts.append(kmeas);
    kmeas->startProccessing();

    return true;
}

void Machine::calculatesExec()
{
//	int pools2Process = mParts.count();
//	for(int i = 0; i < pools2Process; i++)
//	{
//		if(mParts[i]->isMesurementsCalculted() && mParts[i]->isEntitiesFinished())
//		{
//			MeasurementPoolPtr pool = mParts.takeAt(i);
//			measurementsReady(pool);
//			emitMachineMessage((I00_00_03).arg(pool->name()).arg((pool->getResult() == MeasurementPool::CORRECT) ? "OK" : "NO OK"));
//			DSI_LOG_1(TR("Measurements %1 calculated").arg(pool->name()));
//			break;
//		}
//	}
    // Se recorren todos los pool que se están calculando
        for (auto p = mCalculatingParts.begin(); p != mCalculatingParts.end();)
        {
            if((*p)->isMesurementsCalculted() && (*p)->isEntitiesFinished())
            {
                /// En caso de que los cálculos esten listos se cambian a otra lista a la espera de que el hilo termine (por ejemplo puede estar guardando los escaneos)
                measurementsReady(*p);
                mReadyParts.append(*p);
                QString resultStr = (*p)->getResult() == MeasurementPool::CORRECT ? "OK" : "NO OK";
                emitMachineMessage((I00_00_03).arg((*p)->name()).arg(resultStr));
                DSI_LOG_1(TR("%1 - MeasurementPool %2 calculated. RESULT = %3.").arg(this->metaObject()->className(),(*p)->name(),resultStr));
                p = mCalculatingParts.erase(p);
                continue;
            }
            p++;
        }

         // Se recorren todos los pools calculados para comprobar si los hilos están cerrados
        for (auto p = mReadyParts.begin(); p != mReadyParts.end();)
        {
            // Si el hilo está parado se libera el pool para que se elimine
            if(!(*p)->isRunning())
            {
                DSI_LOG_1(TR("%1 - MeasurementPool %2 thread finished.").arg(this->metaObject()->className(),(*p)->name()));
                p = mReadyParts.erase(p);
                continue;
            }
            p++;
        }
}

void Machine::entityExec()
{
    MachineEntityPtr entity = mSequence->entity(mCurrentEntity);
    MachineActionPtr currentAction = entity->actions().at(mCurrentEntityAction);

    if(currentAction->isLocked())
    {
        ACTION_DEBUG(TR("Action %1 (locked) start").arg(currentAction->name()));
        this->startingEntity();
        if(!currentAction->exec())
        {
            DSI_LOG_WARNING(TR("Action %1 exec failed!. Aborting sequence...").arg(currentAction->name()));
            this->abortingAction();
            this->abortSequence();
            return;
        }
    }
    else
    {
        if(!currentAction->isStarted())
        {
            ACTION_DEBUG(TR("Action %1 (unlocked) start.").arg(currentAction->name()));
            this->startingEntity();
            currentAction->start();
        }

        if(!currentAction->exec())
        {
            if(currentAction->isTimeout())
            {
                DSI_LOG_WARNING(TR("Action %1 exec failed (timeout)!. Aborting sequence...").arg(currentAction->name()));
                emitMachineMessage(currentAction->timeoutStrErr(),Machine::ALARM);
                this->abortingAction();
                this->abortSequence();
                return;
            }
            return;
        }
    }

    ACTION_DEBUG(TR("Action %1 end.").arg(currentAction->name()));

    mCurrentEntityAction++;
    int actionCount = entity->actionsCount();

    if(mCurrentEntityAction >= actionCount)
    {
        mCurrentEntityAction = 0;
        finishingEntity();
        QList<SensorScanPtr> scans;
        for(auto sensor : mSensors.values())
        {
            scans =  sensor->takeLastScans();
            for(auto scan : scans)
            {
                DSI_LOG_1(TR("%1 - Added scan %2 to entity %3").arg(this->metaObject()->className()).arg(scan->name()).arg(entity->name()));
                scans.append(scan);
            }
        }

        entity->addScans(scans);
        mCalculatingParts.last()->addEntity(entity);
        emit sgEntityFinished(mCurrentEntity);
        mCurrentEntity++;

        if(mCurrentEntity >= mSequence->entitiesCount())
            return;

        DSI_LOG_1(TR("--------------  Starting entity %1/%2 -------------- ").arg(mCurrentEntity+1).arg(mSequence->entitiesCount()));
        emit sgEntityStarted(mCurrentEntity);
    }
}

void Machine::abortExec()
{
    abortingSequence();
    if(mCalculatingParts.count())
    {
        auto mpool = mCalculatingParts.takeLast();
        if(!mpool.isNull())
        {
            mpool->stopProcessing();
            measurementsReady(mpool);
        }
        else
            DSI_LOG_WARNING(TR("%1 - MeasurementPool null!!").arg(this->metaObject()->className()));
    }

    // Se aborta la acción actual
    if(mCurrentEntity != -1)
        mSequence->entity(mCurrentEntity)->actions()[mCurrentEntityAction]->abort();


    // Se abortan las posibles acquisiciones en marcha.
    // Porque puede ser que la acción actual no tenga control de sensores y estuviesen en marcha de una anterior.
    for(auto sensor: mSensors)
    {
        DSI_LOG_WARNING(TR("%1 - Aborting. Stop sensor %2").arg(sensor->getSensorName()));

        if(sensor->isRunning())
            sensor->forceStop();   // Si el sensor está en marcha forzamos su parada. Asegurar que los plugins de los sensores descarten los escaneos pendientes.
        else
            sensor->releaseScans(); // Si no está en marcha aseguramos que libere los posibles escaneos pendientes.
    }

    mCurrentEntity = -1;
    mCurrentEntityAction = 0;
    mAbortFlag = false;
}



void Machine::releaseMeasurements()
{
    int partsCount = mCalculatingParts.count();
    for(int i = 0; i < partsCount; i++)
    {
        mCalculatingParts[i]->stopProcessing();
    }
    mCalculatingParts.clear();
}

}

