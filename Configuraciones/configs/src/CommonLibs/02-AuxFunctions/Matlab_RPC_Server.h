#ifndef MATLAB_RPC_SERVER_H
#define MATLAB_RPC_SERVER_H

#include <sys/socket.h>
#include <QStringList>

class Matlab_RPC_Server
{
private:
    int server_sock,conn_sock;
    QString http;
    QString req;
    bool debug;
public:
    Matlab_RPC_Server(const QString& http_port,bool i_debug=false);
    ~Matlab_RPC_Server();


    bool WaitRequest(QString* fn_to_call,QStringList* fn_params);
    bool SendAnswer(const QString& ans);
    bool SendAnswer(const QStringList& results);
    bool CloseConnection();
private:
    bool GetJsonField(const QString& field,QString* contents);
};

#endif // MATLAB_RPC_SERVER_H
