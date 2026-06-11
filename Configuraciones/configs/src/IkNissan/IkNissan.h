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
 * @file IkNissan.h
 * @author Daniel Pérez García
 * @date 2021/05/07
 */

#ifndef PLUGIN_IK_NISSAN_H
#define PLUGIN_IK_NISSAN_H
#include <QVector3D>
#include "IkNissan_global.h"
#include <SmMachine/MachineKinematics/MachineIKinematics.h>


/**
 * @brief The IkNissan class
 * Plugin de cinemática inversa para las máquinas de inspección de discos de Nissan.
 * Este plugin hereda de la interface Sm::MachineIKinematics
 */
class PLUGIN_IK_NISSAN IkNissan :public Sm::MachineIKinematics
{
		Q_OBJECT

	public:
		explicit IkNissan(Sm::MachineKinematics* kinematics);
		/**
		 * @brief getIK  Función abstracta sobrecargada para la llamada de la cinemática inversa por parte de la interface
		 * @param sensorId id del sensor del que se requierer la posición
		 * @param pos  Posición objetivo
		 * @param ori Orientación objetivo
		 * @param standOff Distancia de trabajo del sensor
		 * @param motorsPosition Posiciones calculadas de los motores para llegar a la posción objetivo.
		 * @return
		 */
		bool getIK(const int& sensorId, const QVector3D&  targetPos , const QVector3D&  targetOri, const QVector3D&  standOff, QMap<int,qreal>& motorsPosition) override;

	private:
		QVector3D rotatePoint(const QVector3D& pIn, const qreal& rx, const qreal& ry, const qreal& rz);


};

extern "C"  { void* NewIK(Sm::MachineKinematics* kinematics); }

#endif // PLUGIN_IK_FAGOR_H
