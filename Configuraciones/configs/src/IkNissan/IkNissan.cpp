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
 * @file IkNissan.cpp
 * @author Daniel Pérez García
 * @date 2021/05/07
 */

#include "IkNissan.h"
#include <MachineKinematics/MachineKinematics.h>
#include <QtMath>
#include <armadillo>
#include <03-DSIplusUtil/LogCompose.h>


#define MOTOR_X_LINK QStringLiteral("MotorXLink")
#define MOTOR_Z_LINK QStringLiteral("MotorZLink")
#define MOTOR_R_LINK QStringLiteral("MotorRLink")


//#define ___ACTIVATE_CHECK_RESULT__


IkNissan::IkNissan(Sm::MachineKinematics* kinematics)
	: Sm::MachineIKinematics(kinematics)
{
}

bool IkNissan::getIK(const int& sensorId, const QVector3D&  targetPos , const QVector3D&  targetOri, const QVector3D&  standOff, QMap<int,qreal>& motorsPosition)
{

	(void) sensorId;


	Sm::Node* sensorOriginNode = mKinematics->getNode()->findSmNodeByName(QStringLiteral("SensorOrigin"),true);
	Sm::Node* rotationOriginNode = mKinematics->getNode()->findSmNodeByName(QStringLiteral("RotationOrigin"),true);
	Sm::Node* movementsOriginNode = mKinematics->getNode()->findSmNodeByName(QStringLiteral("MovementsOrigin"),true);

	if(!sensorOriginNode || !rotationOriginNode || !movementsOriginNode)
	{
		DSI_LOG_WARNING(TR("%1 - It hasn't found some of the necessary node for inverse kinematics.").arg(this->metaObject()->className()));
		return false;
	}

	// Busqueda del id de cada motor.
	QMap<QString,Sm::SmTransformLinkPtr> motorLinks;
	motorLinks.insert(MOTOR_X_LINK,Sm::SmTransformLinkPtr());
	motorLinks.insert(MOTOR_Z_LINK,Sm::SmTransformLinkPtr());
	motorLinks.insert(MOTOR_R_LINK,Sm::SmTransformLinkPtr());

	for(auto transform : mKinematics->transformLinks())
	{
		QString name = transform->linkName;
		if(motorLinks.contains(name))
		{
			if(transform->motorId == -1)
			{
				DSI_LOG_WARNING(TR("%1 - Motorlink %2 hasn't been attached correctly.").arg(this->metaObject()->className()).arg(transform->linkName));
				return false;
			}
			motorLinks[name] = transform;
		}
	}

	// TODO Proteger posibles duplicados

	// Se carga el rango de profundidad deseado. <0 el sensor está mas cerca > 0 el sensor está mas lejos.
	qreal range = mKinematics->anchor(QStringLiteral("Z_RANGE")).toDouble();
	if(range  > 25  || range < -25)
	{
		DSI_LOG_WARNING(TR("%1 - Z range loaded is not inside of +-25mm.").arg(this->metaObject()->className()));
		return false;
	}

	// Se recalcula la separación en base al rango deseado
	QVector3D realStandoff = standOff;
	realStandoff.setZ(standOff.z() < 0 ? standOff.z()-range : standOff.z() + range);   // NOTE Esto no debería ser neceesario ya que el stanoff de los sensores debería coincidir. Revisar.

	// Cálculo de la posición del 0 de medición del sensor
	QVector3D offsetToTurn= realStandoff + sensorOriginNode->getTranslations();
	QVector3D offsetToTurnRotated = rotatePoint(offsetToTurn,
												qDegreesToRadians(targetOri.x()),
												qDegreesToRadians(targetOri.y()),
												qDegreesToRadians(targetOri.z()));


	// Cálculo de posición del 0 de rotación del sensor
	// NOTE por alguna razon hay que hacer un cambio de signo entre estaciones que no debería ser necesario. Estudiar razón.
	QString station = mKinematics->anchor(QStringLiteral("STATION_IDENTIFICATION"));
	if(station.compare(QStringLiteral("station1")) == 0)
		offsetToTurnRotated = -offsetToTurnRotated;

	QVector3D sensorOriginPos  = targetPos - offsetToTurnRotated;

	// Cálculo de las trasnlaciones teniiendo en cuenta los offsets de la cinemática.
	qreal mx = sensorOriginPos.x() - movementsOriginNode->tx();
	qreal mz = sensorOriginPos.z() - movementsOriginNode->tz();

	// Cálculo de la rotación
	QVector3D oriOffset = mKinematics->nodeLinks().first()->offsetOrientation;
	qreal mr = targetOri.y() + qRadiansToDegrees(oriOffset.y());

	// Debido a la relación de ángulos elegida para el sensor se cambia la reference de 0
	if(mr > 180)
		mr = -(360 - mr);

	// Se comprueba  si hay que invertir la oreden del motor con respecto a los ejes de coordenadasa
	mx = motorLinks[MOTOR_X_LINK]->motorPosInvert ? -mx : mx;
	mz = motorLinks[MOTOR_Z_LINK]->motorPosInvert ? -mz : mz;
	mr = motorLinks[MOTOR_R_LINK]->motorPosInvert ? -mr : mr;

	// Se cargan los valores calculados en la variable a devolver
	motorsPosition.clear();
	motorsPosition.insert(motorLinks[MOTOR_X_LINK]->motorId,mx);
	motorsPosition.insert(motorLinks[MOTOR_Z_LINK]->motorId,mz);
	motorsPosition.insert(motorLinks[MOTOR_R_LINK]->motorId,mr);

	// Comprobación final
	QVector3D checkPos;
	mKinematics->setMotorPositions(motorsPosition,true);
	mKinematics->getSensorPosition(1,checkPos,realStandoff);

#ifdef ___ACTIVATE_CHECK_RESULT__
	QVector3D differenncePos = targetPos - checkPos;
	qreal length =  differenncePos.length();

	DSI_LOG_1(TR("%1 - Target position = ").arg(this->metaObject()->className()) << targetPos
			  << TR(" - Target Orientation = ") << targetOri);
	DSI_LOG_1(TR("Calculate motor positions - mr = %1 - mz = %2 - mr = %3.").arg(mr).arg(mz).arg(mr));
	DSI_LOG_1(TR("%1 - Differrence beetwen target pos and calculated pos = ").arg(this->metaObject()->className()) << differenncePos);

	if(qAbs(length) > 0.001f)
	{
		DSI_LOG_WARNING(TR("%1 - Final check in inverse kinematics failed.").arg(this->metaObject()->className()));
		return false;
	}
#endif

	return true;
}


QVector3D  IkNissan::rotatePoint(const QVector3D& pIn,const qreal& rx,const qreal& ry,const qreal& rz)
{
	arma::Mat<double> rotMatrix(3,3);
	rotMatrix.at(1,1) = cos(rx);
	rotMatrix.at(1,2) = -sin(rx);
	rotMatrix.at(2,1) = sin(rx);
	rotMatrix.at(2,2) = cos(rx);

	rotMatrix.at(0,0) = cos(ry);
	rotMatrix.at(0,2) = sin(ry);
	rotMatrix.at(2,0) = -sin(ry);
	rotMatrix.at(2,2) = cos(ry);

	rotMatrix.at(0,0) = cos(rz);
	rotMatrix.at(0,1) = -sin(rz);
	rotMatrix.at(1,0) = sin(rz);
	rotMatrix.at(1,1) = cos(rz);
	arma::colvec p(3);
	p.at(0) = double(pIn.x());
	p.at(1) = double(pIn.y());
	p.at(2) = double(pIn.z());

	arma::colvec res = rotMatrix * p;
	QVector3D pOut(float(res.at(0)), float(res.at(1)), float(res.at(2)));
	return pOut;
}


void* NewIK(Sm::MachineKinematics* kinematics)
{

	IkNissan* kin = new IkNissan(kinematics);
	return dynamic_cast<void*>(kin);

}
