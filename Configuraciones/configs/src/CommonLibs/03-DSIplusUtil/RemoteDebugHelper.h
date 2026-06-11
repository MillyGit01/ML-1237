#ifndef REMOTEDEBUGHELPER_H
#define REMOTEDEBUGHELPER_H

#include <QObject>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>

#pragma pack(push,1)
struct header
{
    char type[4];
    char name[16];
    int len;
};
#pragma pack(pop)

class RemoteDebugHelper : public QObject
{
    Q_OBJECT
private:
    int sock,server;
    int portNumber;
    int isActive;
    QString name;
    struct sockaddr_in add_remote;
    static int nextPortNumber;
private:
    void SendHeaderAndContents(const header &h, const void *ptContents);
    static void* WaitConnThread(void* ptThis);

    void WaitConnThread();
public:
    explicit RemoteDebugHelper(const QString& i_name,int port_number=-1,QObject *parent = 0);
    ~RemoteDebugHelper();

    int IsActive();
    void SendString(const char* name,const char* text);
    void SendInteger(const char* name,int value);
    void SendMatrix(const char* name,const void* values,int rows,int cols,int bytesPerElement);
signals:

public slots:

};

#endif // REMOTEDEBUGHELPER_H
