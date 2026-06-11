#include "CameraBase.h"
#include <opencv2/opencv.hpp>
#include <dlfcn.h>

#ifdef WINVER
#define DLL_EXTENSION   ".dll"
#define DLL_PREFIX      ""
#else
#define DLL_EXTENSION   ".so"
#define DLL_PREFIX      "lib"
#endif

#include "03-DSIplusUtil/logmanager.h"
#include "04-Xml/procesaconfiguracionxml.h"

CameraBase::CameraBase()
{
    name="Invalid";
    initialized=false;
    live=false;
}


int CameraBase::getCamNumber() const
{
    return camNumber;
}
CameraBase* CameraBase::NewCamera(QString* errMsg)
{
    QString typeString;
    if (CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Type#Camera#Configuration",&typeString))
    {

        QString dllString;
        if (! CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Plugin_Path#General#Configuration", &dllString))
            dllString="";
        dllString+=QString(DLL_PREFIX+typeString+DLL_EXTENSION);

        void* hDll=dlopen(dllString.toLatin1().constData(),RTLD_GLOBAL | RTLD_NOW);
        if (hDll==NULL)
        {

            LogManager::factoryLogManager()->EscribirTexto((QString("Plugin no cargado: ")+dllString+" . Error = "+dlerror()).toStdString(), LogManager::log_log1, true);
            return NULL;
        }

        CameraBase* (*NewCamPluginFn)(const char*);
        *(void **) (&NewCamPluginFn) = dlsym(hDll, "NewCamera");
        if (NewCamPluginFn==NULL)
        {
            if (errMsg)
                *errMsg=QString("Plugin does not include NewCamera() function. ")+dlerror();
            return NULL;
        }
        CameraBase* cam=(*NewCamPluginFn)("#Camera#Configuration");
        CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Name#Camera#Configuration",&cam->name);
        CProcesaConfiguracionXml::factoryProcesaConfiguracion()->GetParameter("Number#Camera#Configuration", &cam->camNumber,0);
        return cam;
    }
    else
    {
        if (errMsg)
            *errMsg="Camera type not found in XML";
        return NULL;
    }
    return NULL;
}


bool CameraBase::FreeCamera(CameraBase* cam)
{
    if (cam)
        delete cam;
    return true;
}

QSize CameraBase::GetImageSize() const
{
    if (last_frame.CvImg().empty())
        return GetCameraImageSize();
    else
        return QSize(last_frame.CvImg().size().width,last_frame.CvImg().size().height);
}
