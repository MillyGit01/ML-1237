		#ifndef BRAKEDISCINSPECTIONMACHINE_H
		#define BRAKEDISCINSPECTIONMACHINE_H


		#include <SmMachine/Machine/Machine.h>
		#include <QMap>

class ModbusComm;


struct ModbusBit
{
		QString name;
		quint16 address;
		quint16 bit;
		bool value = false;
		bool loaded = false;
		ModbusBit(QString name = QString()) : name(name) { }
};

struct ModbusRegister
{
		QString name;
		quint16 address;
		quint16 value = 0;
		bool loaded = false;
ModbusRegister(QString name = QString()) : name(name) { }
};

typedef QStringList DISABLE;
typedef QStringList ENABLE;

class TCP_Client;
class QTimer;
class IdmCore final : public Sm::Machine
{
		Q_OBJECT
		ModbusComm* mComm = nullptr;
		TCP_Client* mTcpRemoteInteface = nullptr;
		QMap<QString,ModbusBit> mToPlcBit;
		QMap<QString,ModbusBit> mFromPlcBit;
		QMap<QString,ModbusRegister> mToPlcRegister;
		QMap<QString,ModbusRegister> mFromPlcRegister;
        bool mGreenMeadow = false;

        QTimer* mTimer = nullptr;
        QTimer* mReadLifeBitTimer = nullptr;
        QTimer* mCheckLifeBitTimer = nullptr;

        bool mLifeBit2plc = true;
        bool mLifeBitFromplc = true;
        bool mError = false;
        bool mResetCountersSend = false;
        bool mACKResetCountersReset = false;

		int mPLClifeBitChechingMS = 2000;
		bool mSMCinPos = true;

	public:
		explicit IdmCore(const char* xmlFile);
		virtual ~IdmCore() override;
		QWidget * getUI(QWidget *parent) override;
		bool turnDisc(qreal speed);
        void enableMeasuring();
        void disableMeasuring();

	private:
		bool readXml(QString xmlPath) override;
		bool initializating() override;
		void finalizating() override { }
		bool startingMachineRoutine() override;
		void stoppingMachineRoutine() override;
		bool checkingStatus() override;
		bool startSequenceCondition()override;
		void startingSequence()override;
		void finishingSequence()override;
		void abortingSequence() override;
		void abortingAction() override;
		void finishingEntity() override;
		void measurementsReady(Sm::MeasurementPoolPtr m)override;
		QString defineSequenceName() override;

	private:
		void sendToPLC(ENABLE toEnable, DISABLE toDisable);
		bool readToPlc(QString regAddress);
		bool readFromPlc(QString regAddress);
		void sendCurrentDiscResult(bool ok, int discId);
		QString sendDiskIncorrectSMCposition();

private slots:
        void onTimeout();

	friend class IdmStatusWidget;
	friend class IdmMainWindow;
};



		#endif // BRAKEDISCINSPECTIONMACHINE_H
