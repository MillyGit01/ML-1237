#ifndef SMTRANSFORM_H
#define SMTRANSFORM_H
#include <QString>
#include <QMap>
#include <QVector3D>
#include <QStringList>
#include <QDomElement>


#define TAG_RX "Rx"
#define TAG_RY "Ry"
#define TAG_RZ "Rz"
#define TAG_TX "Tx"
#define TAG_TY "Ty"
#define TAG_TZ "Tz"
#define ATTR_DEG "degrees"
#define ATTR_NAME "name"
#define ATTR_MIN "min"
#define ATTR_MAX "max"
#define ATTR_MIN_REL "relativeMin"
#define ATTR_MAX_REL "relativeMax"
#define ATTR_ROT_TYPE "rotationType"
#define ATTR_FROM_FILE "fromfile"

namespace Sm {

class Transform;
struct TransformLink
{
		QString linkName;
		QString sourceTransformName;
		Transform* node = nullptr;
		int motorId = -1;
		bool motorPosInvert = false;
		qreal motorPosOffset = false;
		Transform* transform = nullptr;
		TransformLink(QString name = QString(), QString source= QString()) : linkName(name), sourceTransformName(source) { }
};
typedef QSharedPointer<TransformLink> SmTransformLinkPtr;


class Transform
{
	public:
		enum  Definition { TX, TY, TZ, RX, RY, RZ, UNDEFINED_DEF};
		enum  Type { TRANSLATION, ROTATION, SPINDLE, UNDEFINED_TYPE};

	private:
		qreal mValue = 0;
		qreal mMinRelative = std::numeric_limits<double>::lowest();  // Valor mínimo realativo a mValue
		qreal mMaxRelative = std::numeric_limits<double>::max();     // Valor máximo relativo a mValue
		qreal mMinValue = std::numeric_limits<double>::lowest();     // Valor mínimo de la suma de mIncrement + mValue
		qreal mMaxValue = std::numeric_limits<double>::max();        // Valor máximo de la suma de mIncrement + mValue
		qreal mIncrement = 0;
		qreal mMotorPosOffset = 0;
		bool mMotorPosInvert = false;
		Definition mDef = Definition::TX;
		Type mType = Type::TRANSLATION;
		QString mName;

	public:
		Transform(Definition d = Definition::TX, QString mName = QString());
		~Transform() { }
		void defineTransform(Definition d = Definition::TX, QString name = QString());
		bool parseXml(const QDomElement& element);

		bool setIncrement(qreal mIncrement);
		bool setValue(qreal mValue);
		void setType(Type mType);
		void setInvertIncrement(bool invert){ mMotorPosInvert = invert; }
		void SetOffset(qreal  offset)       { mMotorPosOffset = offset; }

		qreal getDefValue() const           { return mValue; }
		qreal getTotalValue() const         { return mValue + mIncrement; }
		qreal getValue() const              { return mValue; }
		qreal getIncrement()                { return mIncrement; }
		qreal getRelativePosMin() const     { return mMinRelative; }
		qreal getRelativePosMax() const     { return mMaxRelative; }
		QString getName() const             { return mName; }
		Type type()	const					{ return mType; }

	private:
		Transform::Definition transformXmlTag(QString tagName);
		friend class Node;
};
}

#endif // SMTRANSFORM_H
