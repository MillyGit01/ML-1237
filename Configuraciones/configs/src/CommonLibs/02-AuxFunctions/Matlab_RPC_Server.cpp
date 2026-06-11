#include "Matlab_RPC_Server.h"
#include <sys/types.h>
#include <netinet/ip.h>
#include <unistd.h>
#include <QDebug>

Matlab_RPC_Server::Matlab_RPC_Server(const QString& http_port,bool i_debug)
{
    server_sock=-1; conn_sock=-1; debug=i_debug;
    http=http_port.section("http://",1,1).section(':',0,0);

    int port=http_port.section(':',-1,-1).toInt();

    server_sock=socket(AF_INET,SOCK_STREAM,0);

    if (server_sock>=0)
    {
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons( port );
        memset(server_addr.sin_zero,0,sizeof(server_addr.sin_zero));

        //Bind
        if( bind(server_sock ,(struct sockaddr *)&server_addr , sizeof(server_addr)) <0)
        {
            if (debug)
                {printf("Matlab_RPC_Server: server Bind failed\n" ); fflush(stdout);}
            return;
        }

        //Listen to incoming connections
        listen(server_sock , 1);
    }

    if (debug)
        { printf("Matlab_RPC_Server: server initialized\n"); fflush(stdout);}

}

Matlab_RPC_Server::~Matlab_RPC_Server()
{
    if (debug)
        {printf("Matlab_RPC_Server: server finished\n");}
    if (conn_sock>=0)
    {
        shutdown(conn_sock,SHUT_RDWR);
        close(conn_sock);
    }
    if (server_sock>=0)
        close(server_sock);
}

bool Matlab_RPC_Server::WaitRequest(QString* fn_to_call,QStringList* fn_params)
{
    if (debug)
    {
        printf("Matlab_RPC_Server: server waiting\n"); fflush(stdout);
    }

    struct sockaddr_in client_addr;
    socklen_t n = sizeof(struct sockaddr_in);
    conn_sock = accept(server_sock , (struct sockaddr *)&client_addr, &n);
    if (conn_sock < 0)
    {
        if (debug)
        {
            printf("Matlab_RPC_Server: server accept failed\n" );
        }
        return false;
    }

    if (debug)
    {
        printf("Matlab_RPC_Server: server connected\n"); fflush(stdout);
    }
    char data_recv[16*1024];

    int n_recv=0;
    bool not_finished=true;
    while(not_finished)
    {
        n_recv+=recv(conn_sock,&data_recv[n_recv],16*1024,0);
        bool contiene= QString(data_recv).contains("EOM");
        not_finished=!contiene;
    }
//    qDebug()<<data_recv;

    if (n_recv>=0)
    {
        data_recv[n_recv]=0;

        req=data_recv;
        req.replace("\\/","/");
        if (debug)
        {
            printf("Matlab_RPC_Server: server received -> %s\n",data_recv);
        }
    }

    bool isOk=GetJsonField("fn_to_call",fn_to_call);
    fn_params->clear();
    for (int i=1;isOk;i++)
    {
        QString param;
        isOk=GetJsonField(QString().sprintf("param%d",i),&param);
        if (isOk)
        {
            fn_params->append(param);
        }
    }


    bzero(data_recv,16*1024);
    req.clear();


    return true;
}

bool Matlab_RPC_Server::SendAnswer(const QString &ans)
{
    QString all;
    all=QString().sprintf("HTTP/1.1 200 OK\r\n"
         "Connection: close\r\n"
         "Server: Qt_Matlab_RPC_Server:12345\r\n"
         "Content-Type: application/json\r\n"
         "Content-Length: %d\r\n"
         "\r\n",ans.length())+
         ans;

    int n_send=send(conn_sock,all.toLatin1().constData(),all.length(),0);
    if (debug)
    {
        printf("Matlab_RPC_Server: answer sent -> %s\n",all.toLatin1().constData());
    }
    CloseConnection();
    return n_send==all.length();
}

bool Matlab_RPC_Server::SendAnswer(const QStringList &results)
{
    QString txt;
    txt+="[";
    for (int i=0;i<results.count();i+=2)
    {
        txt+="{\""+results[i]+"\":\""+results[i+1]+"\"},";
    }
    txt.remove(txt.length()-1,1);
    txt+="]";
    txt.replace("/","\\/");
    return SendAnswer(txt);
}

bool Matlab_RPC_Server::CloseConnection()
{
    if (debug)
    {
        printf("Matlab_RPC_Server: connection closed\n");
    }
    if (conn_sock>=0)
    {
        shutdown(conn_sock,SHUT_RDWR);
        close(conn_sock);
    }
    conn_sock=-1;
    return true;
}

bool Matlab_RPC_Server::GetJsonField(const QString &field, QString *contents)
{
    *contents="";
    int indexStart=req.indexOf("\""+field+"\":");
    if (indexStart<0)
        return false;
    indexStart=req.indexOf("\"",indexStart+field.length()+3);
    if (indexStart<0)
        return false;
    indexStart++;
    int indexEnd=req.indexOf("\"",indexStart);
    if (indexEnd<0)
        return false;
    *contents=req.mid(indexStart,indexEnd-indexStart);

    return true;
}
