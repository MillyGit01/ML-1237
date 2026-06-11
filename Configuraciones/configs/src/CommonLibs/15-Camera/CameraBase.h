#ifndef CAMERABASE_H
#define CAMERABASE_H

#include "Image.h"
#include <QString>
#include <QSize>
class CProcesaConfiguracionXml;

/**
 * \defgroup dsipluscamera DSIplusCamera
 **/

/**
 * \defgroup desiplusinterfaces DSIplusInterfaces
 **/

/**
 * \addtogroup dsiplusinterfaces
 * Conjunto de interfaces para la implementación de plugins reutilizabls e intercambibles entre aplicaciones.
 **/

/**
 * \addtogroup dsipluscamera
 * Interface para la definición de plugins para la adquisición de imágenes desde cámaras. Se incluyen clases de calibración
 * e imagen.
 **/

/**
 * \ingroup dsipluscamera dsiplusinterfaces
 * @brief The CameraBase class Clase base para la creación de plugins de cámaras de visión convencional
 */
class CameraBase
{
protected:
    bool initialized;
    bool live;
    QString name;
    Image last_frame;
//    QCameraSetupDlg dlg;
    double fps;
    QString message;
    int camNumber;

public:
    static CameraBase* NewCamera(QString* errMsg);
//    static CameraBase* NewCamera(const QString& init_xml,QString& xml_path,QString* errMsg);
    static bool FreeCamera(CameraBase* cam);
protected:
    CameraBase();
    virtual ~CameraBase() { ; }
    virtual bool DiscoverCamera(int index)=0;
    virtual QSize GetCameraImageSize() const { return QSize(); }
public:
    virtual bool WaitNextFrame(Image* pt_frame)=0;
    virtual bool ReleaseFrame(const Image& pt_frame)=0;

    virtual bool GoLive()=0;
    virtual bool GoUnlive()=0;
    virtual bool SetFocus(bool /* auto_focus */,double /*focus_value*/=0.0) { return false; }
    virtual bool GetFocus(bool* /* auto_focus */,double* /* focus_value */) { return false; }
    virtual bool SetExpo(bool /* auto_expo */,double /*expo_value*/=0.0) { return false; }
    virtual bool GetExpo(bool* /* auto_expo */,double* /* expo_value */) { return false; }
    virtual bool SetGain(bool /* auto_gain */,int /*gain_value*/=0,int /*red_gain_value*/=0,int /*green_gain_value*/=0,int /*blue_gain_value*/=0) { return false; }
    virtual bool GetGain(bool* /* auto_gain */,int* /*gain_value*/,int* /*red_gain_value*/,int* /*green_gain_value*/,int* /*blue_gain_value*/) { return false; }
    virtual bool ShowCameraDialog(bool /* show */) { return false; }
    virtual QString SetOutputFormat(const QString& newFormat) {(void) newFormat; return "Unknown_Format"; }
    virtual bool ChangeParameters(CProcesaConfiguracionXml* ptConfig) {(void) ptConfig; return false; }
    virtual QRect GetImageRect() const { return QRect(); }

    QSize GetImageSize() const;
    const QString& GetName() const { return name; }
    const QString& GetMessage() const { return message; }
    bool IsInit() const { return initialized; }
    double GetFPS() { return fps; }
    int getCamNumber() const;

    virtual double GetFPSAcqThread()=0;
    virtual double GetFPSAppRead()=0;

    typedef enum { TRIGGER_NONE,TRIGGER_EXTERNAL,TRIGGER_SOFTWARE } triggerSourceEnum;
    virtual bool UseExternalTrigger(triggerSourceEnum/* trigger_source */) { return false; }
    virtual void ExecSoftwareTrigger() { ; }

};

#endif // CAMERABASE_H

