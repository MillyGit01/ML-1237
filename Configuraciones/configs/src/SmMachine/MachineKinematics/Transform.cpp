#include "Transform.h"
#include <03-DSIplusUtil/LogCompose.h>
#include <04-Xml/procesaconfiguracionxml.h>
#include <QtMath>

namespace Sm {

Transform::Transform(Transform::Definition d, QString name)
{
	defineTransform(d,name);
}

void Transform::defineTransform(Transform::Definition d, QString name)
{
	if(d == Definition::TX || d == Definition::TY || d == Definition::TZ)
		mType = Type::TRANSLATION;
	else
		mType = Type::ROTATION;
	mDef = d;
	this->mName = name;
}

bool Transform::setIncrement(qreal increment)
{
	if(mMotorPosInvert)
		increment = -increment;

	increment += mMotorPosOffset;

	if(increment < mMinRelative || increment > mMaxRelative)
	{
		DSI_LOG_WARNING(TR("SmTransform - Increment required is out of the relative range %1 (min: %2 - max %3)")
						.arg(increment).arg(mMinRelative).arg(mMaxRelative));
		return false;
	}

	qreal value = increment + this->mValue;
	if(value < mMinValue || value > mMaxValue)
	{
		DSI_LOG_WARNING(TR("SmTransform - Increment required is out of the absolute range %1 (min: %2 - max %3)")
						.arg(value).arg(mMinValue).arg(mMaxValue));
		return false;
	}
	this->mIncrement = increment;

	return true;
}

bool Transform::setValue(qreal value)
{
	qreal totalValue = this->mIncrement + value;
	if(totalValue < mMinValue || totalValue > mMaxValue)
	{
		DSI_LOG_WARNING(TR("SmTransform - Impossible set value: %1 (current increment: %2 - global position %3- min: %4 - max %5)")
						.arg(value).arg(mIncrement).arg(totalValue).arg(mMinRelative).arg(mMaxRelative));
		return false;
	}
	this->mValue = value;
	return true;
}

void Transform::setType(Transform::Type type)
{
	mType = type;
}

Transform::Definition Transform::transformXmlTag(QString tagName)
{
	if(tagName.compare(TAG_TX) == 0)
		return Definition::TX;
	else if(tagName.compare(TAG_TY) == 0)
		return Definition::TY;
	else if(tagName.compare(TAG_TZ) == 0)
		return Definition::TZ;
	else if(tagName.compare(TAG_RX) == 0)
		return Definition::RX;
	else if(tagName.compare(TAG_RY) == 0)
		return Definition::RY;
	else if(tagName.compare(TAG_RZ) == 0)
		return Definition::RZ;

	return Definition::UNDEFINED_DEF;

}

bool Transform::parseXml(const QDomElement &element)
{
	Definition def;
	// Se comprueba que el tag  sea correcto
	if((def = transformXmlTag(element.tagName())) == Definition::UNDEFINED_DEF)
	{
		return false;
	}
	// Se define el tipo de transformación y el nombre en las variables miembro
	QString name = element.attribute(ATTR_NAME);
	defineTransform(def,name);

	bool deg2Rad = false;
	QString deg = element.attribute(ATTR_DEG);
	if(deg.compare("true",Qt::CaseInsensitive) == 0 && mType == Type::ROTATION)
		deg2Rad = true;


	// Se cargan los límites relativos y absolutos de la trasnformación
	if(element.hasAttribute(ATTR_MIN))
	{
		this->mMinValue = element.attribute(ATTR_MIN).toDouble();
		this->mMinValue = deg2Rad ? qDegreesToRadians(this->mMinValue) : mMinValue;
	}
	if(element.hasAttribute(ATTR_MAX))
	{
		this->mMaxValue = element.attribute(ATTR_MAX).toDouble();
		this->mMaxValue =deg2Rad ?  qDegreesToRadians(this->mMaxValue): mMaxValue;
	}
	if(element.hasAttribute(ATTR_MIN_REL))
	{
		this->mMinRelative = element.attribute(ATTR_MIN_REL).toDouble();
		this->mMinRelative =deg2Rad ?  qDegreesToRadians(this->mMinRelative): mMinRelative;
	}
	if(element.hasAttribute(ATTR_MAX_REL))
	{
		this->mMaxRelative = element.attribute(ATTR_MAX_REL).toDouble();
		this->mMaxRelative = deg2Rad ? qDegreesToRadians(this->mMaxRelative): mMaxRelative;
	}

	// Se comprueba que no existan incoherencias entre los límites
	if(this->mMinValue > this->mMaxValue || this->mMaxValue < this->mMinValue)
		DSI_LOG_WARNING(TR("%1: Min and max values are incoherents!").arg(Q_FUNC_INFO));

	if(this->mMinRelative > this->mMaxRelative || this->mMaxRelative < this->mMinRelative)
		DSI_LOG_WARNING(TR("%1: Min and max  relatives values are incoherents!").arg(Q_FUNC_INFO));

	// Se comprueba si es un movimiento de rotación spidle
	if(element.hasAttribute(ATTR_ROT_TYPE) && mType  == Type::ROTATION)
	{
		mType = element.attribute(ATTR_ROT_TYPE).compare("Spindle",Qt::CaseInsensitive) == 0 ? Type::SPINDLE : Type::ROTATION;
	}

	// Se carga el valor por defecto comprobando que se encuentre entre los límites establecidos.
	qreal value;


	// Nueva opción de cargar de valor desde archivo secundario para calibraciones. Formato xml y el tag principal debe llamarse "TranformValues"
	// En caso de no pasar el path completo se buscará el nombre del archivo dentro de la carpeta general de configuraciones.
	if(element.hasAttribute(ATTR_FROM_FILE))
	{
		// Se carga el valor de un archivo
		CProcesaConfiguracionXml xml;
		QString configPath;
		CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Config_Path#General#Configuration",&configPath);
		if(xml.LoadFile(element.attribute(ATTR_FROM_FILE)) && xml.LoadFile(configPath + element.attribute(ATTR_FROM_FILE)))
		{
			DSI_LOG_WARNING(TR("%1: Impossible load value from file %2").arg(Q_FUNC_INFO).arg(element.attribute(ATTR_FROM_FILE)));
			return false;
		}
		xml.GetParameter(name + "#" + "TranformValues",&value,std::numeric_limits<qreal>::quiet_NaN());

		if(std::isnan(value))
		{
			DSI_LOG_WARNING(TR("%1: Impossible load value from file %2. Name %3 haven't been found.").arg(Q_FUNC_INFO).arg(element.attribute(ATTR_FROM_FILE)).arg(name));
			return false;
		}
	}
	else
	{
		value = element.text().toDouble();
	}


	value = deg2Rad ? qDegreesToRadians(value) : value;


	if(!this->setValue(value))
	{
		DSI_LOG_WARNING(TR("%1: Item value out of range").arg(Q_FUNC_INFO));
		return  false;
	}
	return true;
}
}
