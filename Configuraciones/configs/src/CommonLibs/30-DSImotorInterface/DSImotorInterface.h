/********************************************************************
============================================================================
 Name        : DSImotorInterface.h
 Author      : jorge (DSI+)
 Version     : 1.0
 Date		 : 22/10/2015
 Copyright   : 2015 DSI+
 WEB		 : http://www.dsiplus.es
 Description :
============================================================================
http://www.dsiplus.es

Copyright (c) 2015, DSI+

All rights reserved.

Redistribution and use in source and/or binary forms, with or without
modification, are NOT permitted without specific prior written permission.

Redistributions in binary form must reproduce the above copyright
notice, this list of conditions and the following disclaimer in the
documentation and/or other materials provided with the distribution.

Neither the name of DSI+ nor the names of its contributors
may be used to endorse or promote products derived from this
software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL,EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR
TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
DAMAGE.

********************************************************************/

#ifndef DSIMOTORINTERFACE_H
#define DSIMOTORINTERFACE_H

#include <QObject>
#include <QStringList>

/**
 * \defgroup dsiplusmotor DSIplusMotor
 **/

/**
 * \addtogroup dsiplusmotor
 * Interface para la definición de plugins para el control de motores y ejes de movimiento.
 **/

/**
 * \ingroup dsiplusmotor dsiplusinterfaces
 * @brief The DSImotorInterface class Interface para los plugin de control de motores. Puede controlar un único motor o si se comparte la interface
 * se pueden controlar varios motores indicando el identificador.
 */
class DSImotorInterface : public QObject
{
    Q_OBJECT
public:
    static DSImotorInterface* NewMotor(const QString& init_xml_file);
    static bool FreeMotor(DSImotorInterface* gauge);
public:
    virtual int InitController() = 0;
    virtual int SearchLimits(const char *idMotor = "0") = 0;
    virtual int MoveTo(float new_pos, bool wait = false, const char *idMotor = "0", bool sync = false) = 0;
    virtual int WaitFinish(int timeoutMs) = 0;  //Espera a que terminen todos los movimientos.
    virtual int WaitFinish(int timeoutMs, const char* idMotor) = 0;  //Espera a que termine un motor en concreto
    virtual int LimitActive(const char *idMotor = "0") = 0;
    virtual int GetSpeed(float *velocity, const char *idMotor = "0")=0;
    virtual int SetSpeed(float velocity, const char *idMotor = "0")=0;
    virtual int GetAcceleration(float *accel, const char *idMotor = "0")=0;
    virtual int SetAcceleration(float accel, const char *idMotor = "0")=0;
    virtual int GetPosition(float *pos, const char *idMotor = "0") = 0;
    virtual float GetPositionCarrera(float position, const char *idMotor = "0") = 0;
    virtual int SetScanStep(float step) = 0;
    virtual int Stop(const char *idMotor = "0") = 0;
    virtual float GetLongitudCarrera(const char *idMotor = "0")=0;
    virtual int MoveSync() = 0;
    virtual void ShowConfigDialog() = 0;
    virtual int disable(const char *idMotor = "0") = 0;
    virtual int enable(const char *idMotor = "0") = 0;
    virtual QStringList GetIdMotors() = 0;
    virtual bool isInHome(const char *idMotor) { (void) idMotor; return false; }
    virtual bool defineHomePosition(const char *idMotor)  { (void) idMotor; return false; }
    virtual int Turn(float rpm, const char* idMotor = "0", bool sync = false) { (void) rpm; (void) idMotor; (void) sync; return -1; }

    virtual int Reset(const char *idMotor) = 0; //SARA: reset del plugin de maxon -> 32PluginMotorMaxon
	virtual qreal GetMeasurementSpeed(const char *idMotor) { (void) idMotor; return -1; }
	virtual int isReferencedToHome(const char* idMotor, bool& isReferenced)	{ (void) idMotor; isReferenced = true; return 0;}

    /**
     * @brief DisableManual habilita/deshabilita el control manual de los motores.
     * @param disable
     */
    virtual int DisableManualControl(bool disable) = 0;
    bool HasConfigDialog(){return this->hasConfigDialog;}
    bool IsInitiated(){return this->initiated;}

signals:
    /**
     * @brief movementFinished señal emitida cuando finaliza un movimiento en alguno de los motores.
     * @param idMotor
     */
    void movementFinished(QString idMotor);

protected:
    DSImotorInterface(QString xmlFilenameIn);

protected:
    typedef DSImotorInterface* (*CreateMotor)(const char*);
    QString xmlFilename; //!< Nombre del archivo xml de configuración.
    int32_t m_longitud_carrera;  	//!< Longitud en milimetros de la carrera.
    bool hasConfigDialog;
    bool initiated;					//!< Verdadero si el motor/controlador está iniciado y configurado
};

#endif // DSIMOTORINTERFACE_H
