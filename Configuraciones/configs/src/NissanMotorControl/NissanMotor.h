#ifndef NISSANMOTOR_H
#define NISSANMOTOR_H
#include <QString>
#include <ModbusComm/ModbusCommSettings.h>

class NissanMotor
{
        enum MovementType { UNDEFINED, TRANSLATION, ROTATION } mType;

        QString id;
        QString name;
        FLOATB position;
        FLOATB speed;
        FLOATB accel;

        float max_speed = 0;
        float max_accel = 0;
        int position_register  = 0;
        int position_bit = 0;
        int speed_register  = 0;
        int speed_bit = 0;
        int accel_register  = 0;
        int accel_bit = 0;
        int getPositionRegister = 0;
        bool configured = false;
        float minPosition = 0;
        float maxPosition = 0;
        float zeroPosition = 0;
        bool invertPosition = false;
        MovementType movementType;

    public:
        NissanMotor(QString xmlPath = QString());
        bool isConfigured();
    private:
        bool readXmlConfig(QString path);
        friend class NissanMotorControl;

};

#endif // NISSANMOTOR_H
