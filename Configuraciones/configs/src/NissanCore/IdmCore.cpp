#include "IdmCore.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <ModbusComm/ModbusComm.h>
#include <SmMachine/Machine/MachineEntity.h>
#include <SmMachine/Machine/MachineSequence.h>
#include <SmMachine/Machine/MeasurementPool.h>
#include <DpiMeasurements/DpiPatternParser/DpiPatternParser.h>
#include "IdmMainWindow.h"
#include <22-TcpComm/TCP_Client.h>
#include <QTimer>
#include <QElapsedTimer>
#include <QTimer>

#define CMD_TO_PLC_BIT_ALARM				"ALARM"
#define CMD_TO_PLC_BIT_GOTO				 "GO"
#define CMD_TO_PLC_BIT_TURN				 "TURN"
#define CMD_TO_PLC_BIT_MEASURING			"MEASURING"
#define CMD_TO_PLC_BIT_FINISHED			 "FINISHED"
#define CMD_TO_PLC_BIT_RESET				"RESET"

#define CMD_TO_PLC_REGISTER_TURN_VALUE	  "TURN_VALUE"
#define CMD_TO_PLC_REGISTER_RESULT		  "RESULT"
#define CMD_TO_PLC_REGISTER_DISC_CALCULATED "CALCULATED_DISC"
#define CMD_TO_PLC_REGISTER_ERROR "ERROR"
#define CMD_TO_PLC_REGISTER_LIFE_BIT "LIFE_BIT"
#define CMD_TO_PLC_REGISTER_TURNS_COUNT "TURNS_COUNT"
#define CMD_TO_PLC_REGISTER_MACHINE_STARTED "MACHINE_STARTED"
#define CMD_TO_PLC_REGISTER_ACK_RESET_COUNTERS "ACK_RESET_COUNTERS"

#define CMD_FROM_PLC_REGISTER_ID_DIC		"ID_DISC"
#define CMD_FROM_PLC_DISC_TYPE			  "DISC_TYPE"
#define CMD_FROM_PLC_REGISTER_RESET_MACHINE_STARTED			  "RESET_MACHINE_STARTED"

#define CMD_FROM_PLC_ALARM				  "ALARM"
#define CMD_FROM_PLC_START				  "START"
#define CMD_FROM_PLC_IN_POS				 "IN_POS"
#define CMD_FROM_PLC_ACK_POS				"ACK_POS"
#define CMD_FROM_PLC_CALCULATES_READ		"CALCULATES_READ"
#define CMD_FROM_PLC_IS_REP				 "IS_REP"
#define CMD_FROM_PLC_IS_PATTERN			 "IS_PATTERN"
#define CMD_FROM_PLC_BIT                "BIT_FROM_PLC"
#define CMD_FROM_PLC_ABORT_READ			"ABORT_READ"
#define CMD_FROM_PLC_RESET_COUNTERS		"RESET_COUNTERS"
#define CMD_FROM_PLC_GO_ACK				"GO_ACK"
#define CMD_FROM_PLC_TURN_ACK			"TURN_ACK"
#define CMD_FROM_PLC_TURN_MIRROW        "TURN_MIRROW"


#define TAG_TO_PLC_REGISTER	 QString("ToPlcRegister")
#define TAG_TO_PLC_BIT		  QString("ToPlcBit")
#define TAG_FROM_PLC_REGISTER   QString("FromPlcRegister")
#define TAG_FROM_PLC_BIT		QString("FromPlcBit")

#define ATTR_NAME	   "name"
#define ATTR_REGISTER   "register"
#define ATTR_BIT		"bit"


#define PARAMETER_TURN_SPEED "TurnSpeed"

#define MESSAGE_HEADER_TAG_BEG "<NissanCoreMessage>"
#define MESSAGE_HEADER_TAG_END "</NissanCoreMessage>"
#define MESSAGE_DISK_TAG_BEG	QString("<Disk id=\"%1\" datetime=\"%2\" repeated=\"%3\" ok=\"%4\" reference=\"%5\" description=\"%6\" aborted=\"%7\" pattern=\"%8\" station_id=\"%9\">")
#define MESSAGE_DISK_TAG_END	"</Disk>"
#define MESSAGE_RESET_OPERARIO_COUNTERS_TAG "<ResetOperarioCounters/>"

#define METADATA_DISC_ID_PLC "METADATA_DISC_ID_PLC"
#define METADATA_DISC_PATTERN "METADATA_DISC_PATTERN"
#define METADATA_DISC_REPEATED "METADATA_DISC_REPEATED"
#define METADATA_DISC_TYPE "METADATA_DISC_TYPE"
#define METADATA_DISC_ABORTED "METADATA_DISC_ABORTED"

IdmCore::IdmCore(const char *xmlFile)
	: Machine(xmlFile)
{
	mComm = ModbusComm::factory();
	if(!mComm->isConnected())
		mComm->connectDevice();
	mTcpRemoteInteface = new TCP_Client();
	mTcpRemoteInteface->openClient(QHostAddress("127.0.0.1"),8765);
	mToPlcBit.insert(CMD_TO_PLC_BIT_ALARM,ModbusBit(CMD_TO_PLC_BIT_ALARM));
	mToPlcBit.insert(CMD_TO_PLC_BIT_TURN,ModbusBit(CMD_TO_PLC_BIT_TURN));
	mToPlcBit.insert(CMD_TO_PLC_BIT_MEASURING,ModbusBit(CMD_TO_PLC_BIT_MEASURING));
	mToPlcBit.insert(CMD_TO_PLC_BIT_FINISHED,ModbusBit(CMD_TO_PLC_BIT_FINISHED));
	mToPlcBit.insert(CMD_TO_PLC_BIT_RESET,ModbusBit(CMD_TO_PLC_BIT_RESET));
	mToPlcBit.insert(CMD_TO_PLC_BIT_GOTO,ModbusBit(CMD_TO_PLC_BIT_GOTO));
	mToPlcBit.insert(CMD_TO_PLC_REGISTER_ACK_RESET_COUNTERS,ModbusBit(CMD_TO_PLC_REGISTER_ACK_RESET_COUNTERS));


	mToPlcRegister.insert(CMD_TO_PLC_REGISTER_RESULT,ModbusRegister(CMD_TO_PLC_REGISTER_RESULT));
	mToPlcRegister.insert(CMD_TO_PLC_REGISTER_DISC_CALCULATED,ModbusRegister(CMD_TO_PLC_REGISTER_DISC_CALCULATED));
	mToPlcRegister.insert(CMD_TO_PLC_REGISTER_TURN_VALUE,ModbusRegister(CMD_TO_PLC_REGISTER_TURN_VALUE));
	mToPlcRegister.insert(CMD_TO_PLC_REGISTER_ERROR,ModbusRegister(CMD_TO_PLC_REGISTER_ERROR));
	mToPlcRegister.insert(CMD_TO_PLC_REGISTER_LIFE_BIT,ModbusRegister(CMD_TO_PLC_REGISTER_LIFE_BIT));
	mToPlcRegister.insert(CMD_TO_PLC_REGISTER_MACHINE_STARTED,ModbusRegister(CMD_TO_PLC_REGISTER_MACHINE_STARTED));
	mToPlcRegister.insert(CMD_TO_PLC_REGISTER_TURNS_COUNT,ModbusRegister(CMD_TO_PLC_REGISTER_TURNS_COUNT));

	mFromPlcRegister.insert(CMD_FROM_PLC_REGISTER_ID_DIC,ModbusRegister(CMD_FROM_PLC_REGISTER_ID_DIC));
	mFromPlcRegister.insert(CMD_FROM_PLC_DISC_TYPE,ModbusRegister(CMD_FROM_PLC_DISC_TYPE));
	mFromPlcRegister.insert(CMD_FROM_PLC_REGISTER_RESET_MACHINE_STARTED,ModbusRegister(CMD_FROM_PLC_REGISTER_RESET_MACHINE_STARTED));

	mFromPlcBit.insert(CMD_FROM_PLC_ALARM,ModbusBit(CMD_FROM_PLC_ALARM));
	mFromPlcBit.insert(CMD_FROM_PLC_START,ModbusBit(CMD_FROM_PLC_START));
	mFromPlcBit.insert(CMD_FROM_PLC_CALCULATES_READ,ModbusBit(CMD_FROM_PLC_CALCULATES_READ));
	mFromPlcBit.insert(CMD_FROM_PLC_IS_REP,ModbusBit(CMD_FROM_PLC_IS_REP));
	mFromPlcBit.insert(CMD_FROM_PLC_IS_PATTERN,ModbusBit(CMD_FROM_PLC_IS_PATTERN));
	mFromPlcBit.insert(CMD_FROM_PLC_IN_POS,ModbusBit(CMD_FROM_PLC_IN_POS));
	mFromPlcBit.insert(CMD_FROM_PLC_ACK_POS,ModbusBit(CMD_FROM_PLC_ACK_POS));
	mFromPlcBit.insert(CMD_FROM_PLC_BIT,ModbusBit(CMD_FROM_PLC_BIT));
	mFromPlcBit.insert(CMD_FROM_PLC_ABORT_READ,ModbusBit(CMD_FROM_PLC_ABORT_READ));
	mFromPlcBit.insert(CMD_FROM_PLC_RESET_COUNTERS,ModbusBit(CMD_FROM_PLC_RESET_COUNTERS));
	mFromPlcBit.insert(CMD_FROM_PLC_GO_ACK,ModbusBit(CMD_FROM_PLC_GO_ACK));
	mFromPlcBit.insert(CMD_FROM_PLC_TURN_ACK,ModbusBit(CMD_FROM_PLC_TURN_ACK));
	mFromPlcBit.insert(CMD_FROM_PLC_TURN_MIRROW,ModbusBit(CMD_FROM_PLC_TURN_MIRROW));








	mTimer = new QTimer();
	mReadLifeBitTimer = new QTimer();
	mCheckLifeBitTimer = new QTimer();

	connect(mTimer, &QTimer::timeout,this,&IdmCore::onTimeout);

	connect(mReadLifeBitTimer, &QTimer::timeout,[&](){
		bool currentLifeBitState = readFromPlc(CMD_FROM_PLC_BIT);

		if(currentLifeBitState != mLifeBitFromplc)
			mCheckLifeBitTimer->start(2000);

		mLifeBitFromplc = currentLifeBitState;
	});

	connect(mCheckLifeBitTimer, &QTimer::timeout,[&](){
		DSI_LOG_WARNING(TR("%1 - Life bit from plc lost!!!!").arg(this->metaObject()->className()));
	});

	connect(this,&Machine::sgMachineMessage,this,[&](QString message, Machine::MessageType type)
	{
		// TODO Comprobar
		message.prepend(QString("%1 - ").arg(this->getName()));
		QString tag;
		QString contents("<Log type = \"%1\"> %2 </Log>");
		QString typeStr;
		if(type == ALARM)
			typeStr = "error";
		else if(type == WARNING)
			typeStr = "warning";
		else
			typeStr = "status";

		tag.append(MESSAGE_HEADER_TAG_BEG);
		tag.append(contents.arg(typeStr).arg(message));
		tag.append(MESSAGE_HEADER_TAG_END);

		if(mTcpRemoteInteface->isConnected())
			mTcpRemoteInteface->sendToServer(tag.toUtf8());

	},Qt::DirectConnection);

	readXml(xmlFile);
}

IdmCore::~IdmCore()
{
	delete mComm;
	delete mTcpRemoteInteface;
}

QWidget *IdmCore::getUI(QWidget *parent)
{
	auto w = new IdmMainWindow(this,parent);
	return w;
}

bool IdmCore::readXml(QString xmlPath)
{
	if(!Machine::readXml(xmlPath))
		return false;

	CProcesaConfiguracionXml config;
	config.LoadFile(xmlPath);

	QStringList parameters;
	QList<QMap<QString,QString>> docAttrs;


	auto loadModbusBitLambda = [&](QString description, QList<QMap<QString,QString>>& kDocAttrs, QMap<QString,ModbusBit>& modbusCmdBit) -> bool
	{
		for(QMap<QString,QString> tagAttrs : kDocAttrs)
		{
			if(!tagAttrs.contains(ATTR_NAME) || !tagAttrs.contains(ATTR_REGISTER) || !tagAttrs.contains(ATTR_BIT))
			{
				DSI_LOG_WARNING(TR("%1 tag doesnt contain name, register or bit attribute").arg(description));
				return false;
			}
			QString tagName = tagAttrs[ATTR_NAME];
			if(!modbusCmdBit.contains(tagName))
			{
				DSI_LOG_WARNING(TR("%1 tag with name %2 isn't implemented in %3").arg(description).arg(tagAttrs["name"]).arg(this->metaObject()->className()));
				return false;
			}
			modbusCmdBit[tagName].address = quint16(tagAttrs[ATTR_REGISTER].toUInt());
			modbusCmdBit[tagName].bit = quint16(tagAttrs[ATTR_BIT].toUInt());
			modbusCmdBit[tagName].loaded = true;
		}

		for(ModbusBit b : modbusCmdBit.values())
		{
			if(!b.loaded)
			{
				DSI_LOG_WARNING(TR("%1 tag has not been initialized").arg(description));
				return false;
			}
		}
		return true;
	};


	auto loadModbusRegistersLambda = [&](QString description, QList<QMap<QString,QString>>& kDocAttrs, QMap<QString,ModbusRegister>& modbusCmdReg) -> bool
	{
		for(QMap<QString,QString> tagAttrs : kDocAttrs)
		{
			if(!tagAttrs.contains(ATTR_NAME) || !tagAttrs.contains(ATTR_REGISTER))
			{
				DSI_LOG_WARNING(TR("%1 tag doesnt contain name or registe attribute").arg(description));
				return false;
			}
			QString tagName = tagAttrs[ATTR_NAME];
			if(!modbusCmdReg.contains(tagName))
			{
				DSI_LOG_WARNING(TR("%1 tag with name %2 isn't implemented in %3").arg(description).arg(tagAttrs["name"]).arg(this->metaObject()->className()));
				return false;
			}
			modbusCmdReg[tagName].address = quint16(tagAttrs[ATTR_REGISTER].toUInt());
			modbusCmdReg[tagName].loaded = true;
		}

		for(ModbusRegister r : modbusCmdReg.values())
		{
			if(!r.loaded)
			{
				DSI_LOG_WARNING(TR("%1 tag has not been initialized").arg(description));
				return false;
			}
		}

		return true;
	};

	config.GetParameter(QString(TAG_TO_PLC_BIT + "#ModbusCommunication#MachineConfig"),&parameters,&docAttrs);
	if(!loadModbusBitLambda(TAG_TO_PLC_BIT,docAttrs,mToPlcBit))
		return false;

	docAttrs.clear();
	config.GetParameter(QString(TAG_FROM_PLC_BIT + "#ModbusCommunication#MachineConfig"),&parameters,&docAttrs);
	if(!loadModbusBitLambda(TAG_FROM_PLC_BIT,docAttrs,mFromPlcBit))
		return false;

	docAttrs.clear();
	config.GetParameter(QString(TAG_TO_PLC_REGISTER + "#ModbusCommunication#MachineConfig"),&parameters,&docAttrs);
	if(!loadModbusRegistersLambda(TAG_TO_PLC_REGISTER,docAttrs,mToPlcRegister))
		return false;

	docAttrs.clear();
	config.GetParameter(QString(TAG_FROM_PLC_REGISTER + "#ModbusCommunication#MachineConfig"),&parameters,&docAttrs);
	if(!loadModbusRegistersLambda(TAG_FROM_PLC_REGISTER,docAttrs,mFromPlcRegister))
		return false;
	config.GetParameter("PLClifeBitChechingMS#DpiCornerSurface",mPLClifeBitChechingMS,2000);

	return true;
}

bool IdmCore::initializating()
{
	if(!mComm->isConnected())
		mComm->connectDevice();

	mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_ERROR].address,0);
	mTimer->start(500);  // REFRESCO
	mReadLifeBitTimer->start(25);
	DSI_LOG_1(TR("Machine %1 initialized.").arg(this->getName()));
	return true;
}


bool IdmCore::startingMachineRoutine()
{
	sendToPLC(ENABLE() << CMD_TO_PLC_BIT_FINISHED,
			  DISABLE() << CMD_TO_PLC_BIT_ALARM << CMD_TO_PLC_BIT_TURN  << CMD_TO_PLC_BIT_MEASURING
			  << CMD_TO_PLC_BIT_RESET << CMD_TO_PLC_BIT_GOTO);
		DSI_LOG_1(TR("TURN GOTO OFF"));
		DSI_LOG_1(TR("TURN BIT OFF"));
	quint16 id = mComm->inputRegister(mFromPlcRegister[CMD_FROM_PLC_REGISTER_ID_DIC].address);
	sendCurrentDiscResult(false,id);
	DSI_LOG_1(TR("%1 - Starting machine routine.").arg(this->metaObject()->className()));
	DSI_LOG_1(TR("%1 - Setting start register %2 to 1.").arg(this->metaObject()->className()).arg(mToPlcRegister[CMD_TO_PLC_REGISTER_MACHINE_STARTED].address));

	mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_MACHINE_STARTED].address,1);     // Se activa el registro de comienzo de aplicación
	mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_TURNS_COUNT].address,4);         // Se pone el numero de escaneos TODO: Cargar en base a la receta
	return true;
}

void IdmCore::stoppingMachineRoutine()
{
	return;
}

bool IdmCore::checkingStatus()
{

	QElapsedTimer el;
	el.start();

	while(mComm->isConnecting() && el.elapsed() < 5000)
		QThread::msleep(100);

	if(!mComm->isConnected())
	{
		DSI_LOG_WARNING(TR("Modbus communication lost. Trying to connect again..."));
		mComm->connectDevice();
		QThread::msleep(1000);
		return false;
	}
	if(readFromPlc(CMD_FROM_PLC_GO_ACK))
		DSI_LOG_1(TR("FROM PLC - GO READ"));

	quint16 reset = mComm->inputRegister(mFromPlcRegister[CMD_FROM_PLC_REGISTER_RESET_MACHINE_STARTED].address);

	if(reset > 0)           // Se reseta la condición de inicio
	{
		DSI_LOG_1(TR("%1 - Starting condition read from PLC. Register resetted.").arg(this->metaObject()->className()));
		mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_MACHINE_STARTED].address,0);
	}

	if(readFromPlc(CMD_FROM_PLC_CALCULATES_READ))
	{
		DSI_LOG_1(TR("%1 - Calculates result read from PLC. Register resetted").arg(this->metaObject()->className()));
		auto res = mComm->holdingRegister(mToPlcRegister[CMD_TO_PLC_REGISTER_RESULT].address);
		if(res == 1)
			mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_RESULT].address,0);
		else if(res == 3)
			mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_RESULT].address,2);
	}

	if(readFromPlc(CMD_FROM_PLC_ABORT_READ))            // Se resetea el estado de error
	{
		DSI_LOG_1(TR("%1 - Error read from PLC. Register resetted").arg(this->metaObject()->className()));
		mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_ERROR].address,0);
		mError = false;
		QThread::msleep(500);
	}

	if(readFromPlc(CMD_FROM_PLC_ALARM) && this->isSequenceStarted())
	{
		DSI_LOG_WARNING(TR("PLC ALARM RECEIVED!"));
		QThread::msleep(500);
		abortSequence();
		return true;
	}
	if(readFromPlc(CMD_FROM_PLC_TURN_ACK))
	{
		sendToPLC(ENABLE(), DISABLE() << CMD_TO_PLC_BIT_TURN);
		DSI_LOG_1(TR("TURN BIT OFF"));
	}



	if(readFromPlc(CMD_FROM_PLC_RESET_COUNTERS))
	{

	  if(!mResetCountersSend)
	  {
			QString resetCountersMessage;
			resetCountersMessage.append(MESSAGE_HEADER_TAG_BEG);
			resetCountersMessage.append(MESSAGE_RESET_OPERARIO_COUNTERS_TAG);
			resetCountersMessage.append(MESSAGE_HEADER_TAG_END);
			mTcpRemoteInteface->sendToServer(resetCountersMessage.toUtf8());
			DSI_LOG_1("ResetOperarioCounters");
			sendToPLC(ENABLE() << CMD_TO_PLC_REGISTER_ACK_RESET_COUNTERS,DISABLE());
			mResetCountersSend = true;
			mACKResetCountersReset = false;
	  }



	}
	else if(!(readFromPlc(CMD_FROM_PLC_RESET_COUNTERS)))
	{
		if (!mACKResetCountersReset)
		   {
			sendToPLC(ENABLE(), DISABLE() << CMD_TO_PLC_REGISTER_ACK_RESET_COUNTERS);
			mACKResetCountersReset =true;
			mResetCountersSend = false;

		   }

	}

	if(readFromPlc(CMD_FROM_PLC_IN_POS))
	{
			mSMCinPos = mComm->getSMCcorrectInPos();
	}


	return true;
}

bool IdmCore::startSequenceCondition()
{
	if(readFromPlc(CMD_FROM_PLC_START))
	{
		DSI_LOG_1(TR("Start order received. Starting new sequence."));
		sendToPLC(ENABLE(), DISABLE() << CMD_TO_PLC_BIT_FINISHED);
		QThread::msleep(100);
	  //  mInitDate = QDateTime::currentDateTime();
		quint16 dicType = mComm->inputRegister(mFromPlcRegister[CMD_FROM_PLC_DISC_TYPE].address);
		bool isPattern = readFromPlc(CMD_FROM_PLC_IS_PATTERN);
		if(isPattern)
		{
			dicType += 100;
			DSI_LOG_1(TR("%1 - Pattern detected!. Change disc type to %2").arg(this->metaObject()->className()).arg(dicType));
		}
			if(!this->setScript(dicType))
		{
			// Si falla el script se lanza alarma y se para la ejecución
			sendToPLC(ENABLE() << CMD_TO_PLC_BIT_ALARM, DISABLE());
			abortSequence();
			return false;
		}
		return true;
	}
	return false;
}

void IdmCore::startingSequence()
{
	quint16 id = mComm->inputRegister(mFromPlcRegister[CMD_FROM_PLC_REGISTER_ID_DIC].address);
	if(!mCalculatingParts.count())
	{
		DSI_LOG_WARNING(TR("Impossible start sequence. Not measurement pool loaded!"));
		return;
	}
	mCalculatingParts.last()->addMetadata(METADATA_DISC_ID_PLC,id);
	mCalculatingParts.last()->addMetadata(METADATA_DISC_PATTERN,readFromPlc(CMD_FROM_PLC_IS_PATTERN));
	mCalculatingParts.last()->addMetadata(METADATA_DISC_REPEATED,readFromPlc(CMD_FROM_PLC_IS_REP));
	mCalculatingParts.last()->addMetadata(METADATA_DISC_ABORTED,false);
	 DSI_LOG_1(TR("Starting inspection of disc %1 ").arg(id));
	if(!mCalculatingParts.count())
	{
		DSI_LOG_WARNING(TR("Impossible start sequence. Not measuerement pool loaded!"));
		return;
	}
	return;
}

void IdmCore::finishingSequence()
{
	QThread::msleep(70);
	sendToPLC(ENABLE() << CMD_TO_PLC_BIT_FINISHED, DISABLE() << CMD_TO_PLC_BIT_TURN);
	DSI_LOG_1(TR("TURN BIT OFF"));
	DSI_LOG_1(TR("%1 -  measurement sequence %1 finished.").arg(this->metaObject()->className()).arg(this->getName()));
}

void IdmCore::abortingSequence()
{

 // Se comenta el retraso al abortar para la nueva versión

//	quint64 seqElapsed = this->sequenceElapsed();

//	if(seqElapsed < 25000)
//	{
//		int id = mParts.last()->getMetadata(METADATA_DISC_ID_PLC).toInt();
//		QTimer::singleShot(25000 - seqElapsed, [=]() {
//			sendToPLC(ENABLE() << CMD_TO_PLC_BIT_FINISHED,
//					  DISABLE() << CMD_TO_PLC_BIT_ALARM << CMD_TO_PLC_BIT_TURN  << CMD_TO_PLC_BIT_MEASURING
//					  << CMD_TO_PLC_BIT_RESET << CMD_TO_PLC_BIT_GOTO);
//			mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_ERROR].address,1);
//			mError = true;
//			DSI_LOG_WARNING(TR("%1 - Aborting current sequence (Async).").arg(this->metaObject()->className()));
//			sendCurrentDiscResult(false,id); }
//		);
//		return;
//	}

	sendToPLC(ENABLE() << CMD_TO_PLC_BIT_FINISHED,
			  DISABLE() << CMD_TO_PLC_BIT_ALARM << CMD_TO_PLC_BIT_TURN  << CMD_TO_PLC_BIT_MEASURING
			  << CMD_TO_PLC_BIT_RESET << CMD_TO_PLC_BIT_GOTO);
	DSI_LOG_1(TR("TURN BIT OFF"));

	mCalculatingParts.last()->addMetadata(METADATA_DISC_ABORTED,true);
	mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_ERROR].address,1);
	mError = true;
	if(mCalculatingParts.count())
	{
		DSI_LOG_WARNING(TR("%1 - Aborting current disc calculates.").arg(this->metaObject()->className()));
		sendCurrentDiscResult(false,mCalculatingParts.last()->getMetadata(METADATA_DISC_ID_PLC).toInt());
	}
}

void IdmCore::abortingAction()
{
//	sendToPLC(ENABLE() << CMD_TO_PLC_BIT_ALARM,
//			  DISABLE());
}

void IdmCore::finishingEntity()
{
	sendToPLC(ENABLE(), DISABLE() << CMD_TO_PLC_BIT_TURN);
			DSI_LOG_1(TR("TURN BIT OFF"));
	DSI_LOG_1(TR("%1 -  entity %2 finished.").arg(this->metaObject()->className()).arg(this->mSequence->entity(this->getCurrentEntity())->name()));
}


void IdmCore::measurementsReady(Sm::MeasurementPoolPtr m)
{
	(void) m;
	QString message;
	message.append(MESSAGE_HEADER_TAG_BEG);

	Sm::MeasurementPool::Result finalResult = m->getResult();

	if(mGreenMeadow)
		finalResult = Sm::MeasurementPool::CORRECT;

	QString id = QString::number(m->getMetadata(METADATA_DISC_ID_PLC).toInt());
	QString repeated = m->getMetadata(METADATA_DISC_REPEATED).toBool() ? "true" : "false";
	QString pattern = m->getMetadata(METADATA_DISC_PATTERN).toBool() ? "true" : "false";
	QString date = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
	QString isOk = finalResult == Sm::MeasurementPool::CORRECT ? "true" : "false";
	QString reference = m->name();
	QString description = "";	// TODO opcional, especificar una descripción para el disco
	QString aborted = m->getMetadata(METADATA_DISC_ABORTED).toBool() ? "true": "false";
	const int stationId = this->getName() == "station1" ? 1 : 2;
	QString tag = MESSAGE_DISK_TAG_BEG;

	if(m->getMetadata(METADATA_DISC_PATTERN).toBool())
	{
		DSI_LOG_1(TR("%1 - Override pattern result to NO OK.").arg(this->metaObject()->className()));
		finalResult = Sm::MeasurementPool::INCORRECT;
		DpiPatternParser patParser;
		bool patternResults = patParser.parse(m);
		isOk = (patternResults == true ? "true" : "false");
	}

	tag = tag.arg(id, date, repeated, isOk, reference, description, aborted, pattern,QString::number(stationId));
	message.append(tag);
	if(!mSMCinPos)
		message.append(sendDiskIncorrectSMCposition());
	message.append(m->getResults().join(""));

	message.append(MESSAGE_DISK_TAG_END).append(MESSAGE_HEADER_TAG_END);


	DSI_LOG_1(TR("Messsage to remote interface: ") << message.toUtf8() );

	mTcpRemoteInteface->sendToServer(message.toUtf8());

	sendCurrentDiscResult(finalResult == Sm::MeasurementPool::CORRECT,id.toUInt());

	DSI_LOG_1(TR("Disc %1 inspected. Result %2.").arg(id).arg(isOk));
}

QString IdmCore::defineSequenceName()
{
	quint16 id = mComm->inputRegister(mFromPlcRegister[CMD_FROM_PLC_REGISTER_ID_DIC].address);
	return QString("%1_%2").arg(id).arg(this->getScriptName());
}

bool IdmCore::turnDisc(qreal speed)
{
	auto reg = mToPlcRegister[CMD_TO_PLC_REGISTER_TURN_VALUE];
	reg.value = quint16 (speed);
	mComm->writeHoldingRegisters(reg.address,reg.value);
	sendToPLC(ENABLE()  << CMD_TO_PLC_BIT_TURN,
			  DISABLE() << CMD_TO_PLC_BIT_GOTO);
			DSI_LOG_1(TR("TURN BIT ON"));
	return true;
}

void IdmCore::disableMeasuring()
{
	sendToPLC(ENABLE(),DISABLE() << CMD_TO_PLC_BIT_MEASURING);
}

void IdmCore::enableMeasuring()
{
   sendToPLC(ENABLE() << CMD_TO_PLC_BIT_MEASURING,DISABLE());
}

void IdmCore::sendToPLC(ENABLE toEnable, DISABLE toDisable)
{
	QMap<int,quint16> registers;


	for(QString orderName : toEnable)
		mToPlcBit[orderName].value = true;

	for(QString orderName : toDisable)
		mToPlcBit[orderName].value = false;

	for(QString orderName : mToPlcBit.keys())
	{
		ModbusBit o = mToPlcBit[orderName];
		quint16 regAddres = o.address;
		quint16 regValue = registers.contains(regAddres) ? registers[regAddres] : mComm->holdingRegister(regAddres);
		regValue = o.value ? ModbusComm::activeBit(regValue,o.bit) : ModbusComm::deactiveBit(regValue,o.bit);
		registers.insert(regAddres,regValue);
	}

	int registersToWrite = registers.count();

	for(int i = 0; i <registersToWrite; i++)
	{
		mComm->writeHoldingRegisters(registers.keys().at(i),registers.values().at(i));
		DSI_LOG_1(TR("%1 - Writing register %2 = %3").arg(this->metaObject()->className()).arg(registers.keys().at(i)).arg(QString::number(registers.values().at(i),2)));
	}
}

bool IdmCore::readFromPlc(QString regAddress)
{
	ModbusBit bit = mFromPlcBit[regAddress];
	quint16 regValue = mComm->inputRegister(mFromPlcBit[regAddress].address);
	bool read =  ModbusComm::readBit(regValue,mFromPlcBit[regAddress].bit);
	mFromPlcBit[regAddress].value = read;
	return read;
}

void IdmCore::sendCurrentDiscResult(bool ok, int discId)
{
	DSI_LOG_1("Send result to plc in modbus address " << mToPlcRegister[CMD_TO_PLC_REGISTER_RESULT].address
			  << "of disc: " << discId <<  " with value:" << quint16(ok ? 1 : 0 ));
	mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_DISC_CALCULATED].address,quint16(discId));
	mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_RESULT].address,ok ? 3 : 1);
}

QString  IdmCore::sendDiskIncorrectSMCposition()
{
	QString tag = QString("<Defect type =\"POSICION_SMC_INESPERADA\" zone =\"%1\"  diameter=\"%2\" depth=\"%3\" limitcontrol=\"%4\"/>" );
	tag = tag.arg("-").arg("-").arg("-").arg("true");
	return tag;
}

void IdmCore::onTimeout()
{
	// To send
	mLifeBit2plc = !mLifeBit2plc;
	mComm->writeHoldingRegisters(mToPlcRegister[CMD_TO_PLC_REGISTER_LIFE_BIT].address,mLifeBit2plc);

}

bool IdmCore::readToPlc(QString regAddress)
{
	ModbusBit bit = mToPlcBit[regAddress];
	quint16 regValue = mComm->holdingRegister(mToPlcBit[regAddress].address);
	bool read =  ModbusComm::readBit(regValue,mToPlcBit[regAddress].bit);
	mToPlcBit[regAddress].value = read;
	return read;
}


