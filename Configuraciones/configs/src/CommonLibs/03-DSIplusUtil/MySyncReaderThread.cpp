#include "MySyncReaderThread.h"

#include <unistd.h>
#include <sys/select.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>

#define I_SOCKET_EMIT_STOP  0
#define I_SOCKET_READ_STOP  1

#define SOCKET_PAIR_KEY_VALUE   0x12345678

const ssize_t MySyncReaderThread::WARNING_TIMED_OUT=-1000,MySyncReaderThread::WARNING_THREAD_STOP_REQUESTED=-1001,
              MySyncReaderThread::ERROR_INVALID_FILE_DESCRIPTOR=-2000,MySyncReaderThread::ERROR_SELECT_BAD_FDSET=-2001,
              MySyncReaderThread::ERROR_SOCKET_PAIR_KEY_VALUE=-2002;


MySyncReaderThread::MySyncReaderThread(QObject *parent) : QThread(parent)
{
    m.lock();
    is_waiting_read=false;
    if (socketpair(AF_UNIX, SOCK_STREAM, 0,socket_pair)!=0)
        socket_pair[I_SOCKET_EMIT_STOP]=socket_pair[I_SOCKET_READ_STOP]=0;
    m.unlock();
}

MySyncReaderThread::~MySyncReaderThread()
{
    StopSyncRead();
    close(socket_pair[I_SOCKET_EMIT_STOP]);
    close(socket_pair[I_SOCKET_READ_STOP]);
}

ssize_t MySyncReaderThread::Read(int fd, void *buffer, size_t size_bytes, struct timeval* timeout)
{
    fd_set set;
    int retval;
    ssize_t n_read;
    int nfds=1+std::max(fd,socket_pair[I_SOCKET_READ_STOP]);
    if (nfds >= FD_SETSIZE)
        return ERROR_INVALID_FILE_DESCRIPTOR;

    FD_ZERO(&set);
    FD_SET(socket_pair[I_SOCKET_READ_STOP], &set);
    FD_SET(fd,&set);

    m.lock();
    is_waiting_read=true;
    m.unlock();
    retval=select(nfds,&set,nullptr,nullptr,timeout);

    if (retval==0)
        n_read=WARNING_TIMED_OUT;
    else if (retval<0)
        n_read= -errno;
    else if (FD_ISSET(socket_pair[I_SOCKET_READ_STOP],&set))
    {
        int data=0;
        ::recv(socket_pair[I_SOCKET_READ_STOP],&data,sizeof(data),0);
        if (data==SOCKET_PAIR_KEY_VALUE)
            n_read=WARNING_THREAD_STOP_REQUESTED;
        else
            n_read=ERROR_SOCKET_PAIR_KEY_VALUE;
    }
    else if (FD_ISSET(fd,&set))
        n_read=::read(fd,buffer,size_bytes);
    else
        n_read=ERROR_SELECT_BAD_FDSET;

    m.lock();
    is_waiting_read=false;
    m.unlock();

    return n_read;
}

ssize_t MySyncReaderThread::RecvFrom(int sock_fd, void *buffer, size_t size_bytes, int flags, sockaddr_in *src_addr, socklen_t *addrlenstruct, timeval *timeout)
{
    fd_set set;
    int retval;
    ssize_t n_read;
    int nfds=1+std::max(sock_fd,socket_pair[I_SOCKET_READ_STOP]);
    if (nfds >= FD_SETSIZE)
        return ERROR_INVALID_FILE_DESCRIPTOR;

    FD_ZERO(&set);
    FD_SET(socket_pair[I_SOCKET_READ_STOP], &set);
    FD_SET(sock_fd,&set);

    m.lock();
    is_waiting_read=true;
    m.unlock();
    retval=select(nfds,&set,nullptr,nullptr,timeout);

    if (retval==0)
        n_read=WARNING_TIMED_OUT;
    else if (retval<0)
        n_read= -errno;
    else if (FD_ISSET(socket_pair[I_SOCKET_READ_STOP],&set))
    {
        int data=0;
        ::recv(socket_pair[I_SOCKET_READ_STOP],&data,sizeof(data),0);
        if (data==SOCKET_PAIR_KEY_VALUE)
            n_read=WARNING_THREAD_STOP_REQUESTED;
        else
            n_read=ERROR_SOCKET_PAIR_KEY_VALUE;
    }
    else if (FD_ISSET(sock_fd,&set))
        n_read=::recvfrom(sock_fd,buffer,size_bytes,flags,(sockaddr*) src_addr,addrlenstruct);
    else
        n_read=ERROR_SELECT_BAD_FDSET;

    m.lock();
    is_waiting_read=false;
    m.unlock();

    return n_read;
}

bool MySyncReaderThread::StopSyncRead()
{

    m.lock();
    if (is_waiting_read)
    {
        int data=SOCKET_PAIR_KEY_VALUE;
        ::send(socket_pair[I_SOCKET_EMIT_STOP],&data,sizeof(data),0);
    }
    m.unlock();

    while (is_waiting_read)
        ::usleep(1000);

    return true;
}

