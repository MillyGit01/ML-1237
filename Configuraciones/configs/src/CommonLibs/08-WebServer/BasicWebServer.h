#ifndef BASICWEBSERVER_H
#define BASICWEBSERVER_H

#include <QObject>
#include <memory>
#include <QMutex>
#include <QThread>

/**
 * @brief The BasicWebServer class
 * Esta clase permite la creación de un servidor básico con mongoose (versión 6.16 a octubre de 2019).
 */
class BasicWebServer : public QObject
{
    Q_OBJECT
public:
    BasicWebServer(quint16 port, QString webDocsPath, bool secureConnection, QString certificatePath, QString privateKeyPath, QObject *parent = nullptr);
    ~BasicWebServer();
    int InitServer();
    int StopServer();
private slots:
    void run();
private:
    bool isRunning();
private:
    std::unique_ptr<struct mg_mgr> mgr;
    std::unique_ptr<struct mg_bind_opts> bind_opts;  // SSL
    quint16 port;
    QThread parallelThread;
    bool secureConnection;
    QByteArray webDocsPath;
    QByteArray certificatePath;
    QByteArray privateKeyPath;
    QMutex mutex;

    bool running = false;
};

#endif // BASICWEBSERVER_H
