#include "NissanMotor.h"

#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>

NissanMotor::NissanMotor(QString xmlPath)
{
    readXmlConfig(xmlPath);
    position.val = 0;
    speed.val = 0;
    accel.val = 0;
}

bool NissanMotor::isConfigured()
{
    return this->configured;
}

bool NissanMotor::readXmlConfig(QString path)
{
    CProcesaConfiguracionXml configuracion;
    if(configuracion.LoadFile(path))
    {
        DSI_LOG_WARNING(TR("Impossible load NissanMotor config from ") << path);
        return false;
    }
    QStringList values;
    QMap<QString, QString> attrs;
    QString value;
    configuracion.GetParameter("Motor",&value,&attrs);

    if(!(attrs.contains("id") && attrs.contains("name") && attrs.contains("type")))
    {
        DSI_LOG_WARNING(TR("Not enought attributes in motor config (id, name,type)"));
        return false;
    }

    this->id = attrs["id"];
    this->name = attrs["name"];
    QString type = attrs["type"].trimmed();
    if(type.compare("Translation",Qt::CaseInsensitive) == 0)
        this->movementType = MovementType::TRANSLATION;
    else if(type.compare("Rotation",Qt::CaseInsensitive) == 0)
        this->movementType = MovementType::ROTATION;
    else
    {
        DSI_LOG_WARNING(TR("Movement type undefined"));
        return false;
    }

    bool ok = true;
    QString boolean;

    ok &= configuracion.GetParameter("MaxSpeed#Motor",&this->max_speed,0);
    ok &= configuracion.GetParameter("MaxAccel#Motor",&this->max_accel,0);
    ok &= configuracion.GetParameter("MinPosition#Motor",&this->minPosition,0);
    ok &= configuracion.GetParameter("MaxPosition#Motor",&this->maxPosition,1000);
    ok &= configuracion.GetParameter("ZeroOffset#Motor",&this->zeroPosition,0);
    ok &= configuracion.GetParameter("InvertOrder#Motor",&boolean);
    ok &= configuracion.GetParameter("PositionRegister#Motor",&this->position_register,0);
    ok &= configuracion.GetParameter("SpeedRegister#Motor",&this->speed_register,0);
    ok &= configuracion.GetParameter("AccelRegister#Motor",&this->accel_register,0);
    ok &= configuracion.GetParameter("GetPositionRegister#Motor",&getPositionRegister,0);

    this->invertPosition = boolean.compare("true",Qt::CaseSensitive) == 0 ? true : false;
    this->configured = ok;

    if(!ok)
    {
        DSI_LOG_WARNING(TR("Any parameter is wrong in Nissan motor load from xml: %1").arg(path));
        return false;
    }

    return  true;
}
