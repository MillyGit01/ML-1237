#ifndef MYSYNCREADERTHREAD_H
#define MYSYNCREADERTHREAD_H

#include <QThread>
#include <QMutex>
#include <unistd.h>

class MySyncReaderThread : public QThread
{
    Q_OBJECT
private:
    int socket_pair[2];
    bool is_waiting_read;
    QMutex m;
public:
    static const ssize_t WARNING_TIMED_OUT,WARNING_THREAD_STOP_REQUESTED,ERROR_INVALID_FILE_DESCRIPTOR,ERROR_SELECT_BAD_FDSET,ERROR_SOCKET_PAIR_KEY_VALUE;

    explicit MySyncReaderThread(QObject *parent = 0);
    ~MySyncReaderThread();
    ssize_t Read(int fd,void* buffer,size_t size_bytes,struct timeval *timeout=nullptr);
    ssize_t Recv(int sock_fd,void* buffer,size_t size_bytes,int flags,struct timeval *timeout=nullptr);
    ssize_t RecvFrom(int sock_fd,void* buffer,size_t size_bytes,int flags,struct sockaddr_in *src_addr, socklen_t *addrlenstruct,struct timeval* timeout=nullptr);

    bool StopSyncRead();
signals:

public slots:
};

#endif // MYSYNCREADERTHREAD_H
