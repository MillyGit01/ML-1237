#include "RemoteDebugHelper.h"
#include <sys/select.h>
#include <unistd.h>

#include <stdio.h>

int RemoteDebugHelper::nextPortNumber=22222;


RemoteDebugHelper::RemoteDebugHelper(const QString& i_name,int port_number,QObject *parent) :
    QObject(parent)
{
    if (port_number<0)
        portNumber=nextPortNumber;
    else
        portNumber=port_number;

    isActive=0;
    name=i_name;

    server=socket(AF_INET,SOCK_STREAM,0);
    sock=-1;
    if (server>=0)
    {
        struct sockaddr_in add;
        memset(&add,0,sizeof(add));
        add.sin_family=AF_INET;
        add.sin_port=htons((unsigned short) portNumber);
        add.sin_addr.s_addr= INADDR_ANY;
        int err=bind(server,(struct sockaddr*) &add,sizeof(struct sockaddr_in));
        if (err!=0)
        {
            close(server);
            server=-1;
            return;
        }

        listen(server,1);
        pthread_t thread_id;
        pthread_create(&thread_id,nullptr,WaitConnThread,this);
    }

}

RemoteDebugHelper::~RemoteDebugHelper()
{
    if (sock>=0)
        close(sock);
    if (server>=0)
        close(server);
}

int RemoteDebugHelper::IsActive()
{
    if (sock<0)
        return 0;

    fd_set readSet;
    FD_ZERO(&readSet);
    FD_SET(sock,&readSet);
    struct timeval timeout={0,10};
    int ret=select(sock+1,&readSet,nullptr,nullptr,&timeout);
    if (ret>0)
    {
        char txt[128];
        int n=recv(sock,txt,128,0);
        if (n>0)
        {
            if (QString(txt).startsWith("SET"))
            {
                bool ok;
                isActive=QString(txt).section(" ",1,1).toInt(&ok);
                if (!ok)
                    isActive=1;
            }
            else if (QString(txt)=="CLEAR")
            {
                isActive=0;
                ret=-1;
            }
            printf("%s DBG HELPER: Active = %d\n",name.toLatin1().constData(),isActive); fflush(stdout);
        }
        else
        {
            ret=-1;
        }
    }
    if (ret<0)
    {
        close(sock);
        sock=-1;
        pthread_t thread_id;
        pthread_create(&thread_id,nullptr,WaitConnThread,this);
    }

    return isActive;
}

void RemoteDebugHelper::SendString(const char* name,const char *text)
{
    struct header h={"STR","",(int) strlen(text)+1};
    strncpy(h.name,name,sizeof(h.name));
    h.name[sizeof(h.name)-1]=0;
    SendHeaderAndContents(h,text);
}


void RemoteDebugHelper::SendInteger(const char* name,int value)
{
    struct header h={"INT","",4};
    strncpy(h.name,name,sizeof(h.name));
    h.name[sizeof(h.name)-1]=0;
    SendHeaderAndContents(h,&value);
}

void RemoteDebugHelper::SendMatrix(const char* name,const void *values, int rows, int cols, int bytesPerElement)
{
    {
        struct header h={"Mro","",4};
        strncpy(h.name,name,sizeof(h.name));
        h.name[sizeof(h.name)-1]=0;
        SendHeaderAndContents(h,&rows);
    }
    {
        struct header h={"Mco","",4};
        strncpy(h.name,name,sizeof(h.name));
        h.name[sizeof(h.name)-1]=0;
        SendHeaderAndContents(h,&cols);
    }
    {
        struct header h={"Mby","",4};
        strncpy(h.name,name,sizeof(h.name));
        h.name[sizeof(h.name)-1]=0;
        SendHeaderAndContents(h,&bytesPerElement);
    }
    {
        struct header h={"MAT","",rows*cols*bytesPerElement};
        strncpy(h.name,name,sizeof(h.name));
        h.name[sizeof(h.name)-1]=0;
        SendHeaderAndContents(h,values);
    }
}

void RemoteDebugHelper::SendHeaderAndContents(const header &h,const void* ptContents)
{
    send(sock,&h,sizeof(header),0);
    send(sock,ptContents,h.len,0);
}

void *RemoteDebugHelper::WaitConnThread(void *ptThis)
{
    ((RemoteDebugHelper*) ptThis)->WaitConnThread();
    return nullptr;
}

void RemoteDebugHelper::WaitConnThread()
{
    printf("Debug helper %s waiting in port number %d\n",name.toLatin1().constData(),(int) portNumber); fflush(stdout);
    socklen_t len=sizeof(struct sockaddr_in);
    sock=accept(server,(struct sockaddr*) &add_remote,&len);
}

