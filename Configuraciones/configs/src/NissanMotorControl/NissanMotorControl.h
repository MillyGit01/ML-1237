#ifndef NISSANMOTORCONTROL_H
#define NISSANMOTORCONTROL_H

#include <30-DSImotorInterface/DSImotorInterface.h>
#include "NissanMotorControl_global.h"
#include "NissanMotor.h"
#include <QMap>

extern "C" { void* NewMotor(const char* init_xml_filename); }

class ModbusComm;

class NISSANMOTORCONTROL_EXPORT NissanMotorControl : public DSImotorInterface
{
        ModbusComm* mComm = nullptr;
        QMap<QString, NissanMotor> mMotors;
        int mStatusRegister = 0;
        int mAckBit = 0;
        int mInPosBit = 0;
        int mOrderRegister = 0;
        int mGoBit = 0;
        int mTurnBit = 0;

    public:
         NissanMotorControl(const char *config = nullptr);
         int InitController() override;
         int SearchLimits(const char *idMotor = "0") override;
         int MoveTo(float new_pos, bool wait = false, const char *idMotor = "0", bool sync = false) override;
         int WaitFinish(int timeoutMs) override;
         int WaitFinish(int timeoutMs, const char* idMotor) override;
         int LimitActive(const char *idMotor = "0") override;
         int GetSpeed(float *velocity, const char *idMotor = "0") override;
         int SetSpeed(float velocity, const char *idMotor = "0") override;
         int GetAcceleration(float *accel, const char *idMotor = "0") override;
         int SetAcceleration(float accel, const char *idMotor = "0") override;
         int GetPosition(float *pos, const char *idMotor = "0") override;
         float GetPositionCarrera(float position, const char *idMotor = "0") override;
         int Stop(const char *idMotor = "0") override;
         float GetLongitudCarrera(const char *idMotor = "0") override;
         int SetScanStep(float step) override;
         int MoveSync() override;
         void ShowConfigDialog() override;
         int disable(const char *idMotor = "0")  override;
         int enable(const char *idMotor = "0") override;
         QStringList GetIdMotors() override;
         virtual int Reset(const char *idMotor) override;
         virtual int DisableManualControl(bool disable) override;
		 virtual qreal GetMeasurementSpeed(const char *idMotor) override;

    private:
        bool readXmlFile(QString path);
};

#endif // NISSANMOTORCONTROL_H
