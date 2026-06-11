#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>

int InicializarPuertoSerie(const char *pcPuerto,int iVelocidad, char cParidad, int iDatos,int iStop)
/* pcPuerto: Nombre del puerto serie a abrir (ej: "/dev/ttyS0")
   iVelocidad: Velocidad en baudios (9600/19200/38400/57600/115200) (ej: 9600)
   cParidad: paridad par ('P'), impar ('I') o sin paridad ('N') (ej: 'N')
   iDatos: Nº de bits de datos (5 a 8) (ej: 8)
   iStop: Nº de bits de stop (1 ó 2) (ej: 1)

   La función abre el puerto serie solicitado para r/w, establece sus parámetros de funcionamiento,
   y devuelve el identificador del puerto, o un valor negativo si no lo ha podido abrir/configurar.

// Ejemplo de llamada
int main()
{
    int iCommPort;
    char portName[256];
    char send[9],recv[9];

    printf("Puerto: ");
    gets(portName);
    iCommPort=InicializarPuertoSerie(portName,9600,'N',8,1);

    // Operaciones: read(iCommPort,...) y/o write(iCommPort,...)
    close(iCommPort);
}
*/
{
    struct termios oldtio, newtio;
    int iHandlePuerto;

    //Primer paso, abrir el puerto
    iHandlePuerto = open(pcPuerto, O_RDWR | O_NOCTTY);

    if (iHandlePuerto < 0)
        return iHandlePuerto;

    fcntl(iHandlePuerto, F_SETOWN, getpid());
    tcgetattr(iHandlePuerto, &oldtio);

    // 	Configurar velocidad
    switch (iVelocidad)
    {
        case 9600:
            newtio.c_cflag = B9600;			break;
        case 19200:
            newtio.c_cflag = B19200;		break;
        case 38400:
            newtio.c_cflag = B38400;		break;
        case 57600:
            newtio.c_cflag = B57600;		break;
        case 115200:
            newtio.c_cflag = B115200;		break;
        default:
            close(iHandlePuerto);
            return -1;
    }

    //	Configurar bits de datos
    switch (iDatos)
    {
        case 5:
            newtio.c_cflag |= CS5 | CLOCAL | CREAD;			break;
        case 6:
            newtio.c_cflag |= CS6 | CLOCAL | CREAD;			break;
        case 7:
            newtio.c_cflag |= CS7 | CLOCAL | CREAD;			break;
        case 8:
            newtio.c_cflag |= CS8 | CLOCAL | CREAD;			break;
        default:
            close(iHandlePuerto);
            return -2;
    }

    //	Configurar Paridad
    switch (cParidad)
    {
        case 'N':
            newtio.c_iflag = IGNPAR ;			break;
        case 'P':
            newtio.c_cflag |= PARENB;  			break;
        case 'I':
            newtio.c_cflag |= PARENB | PARODD;	break;
        default:
            close(iHandlePuerto);
            return -3;
    }

    //	Configurar Bits de stop
    switch (iStop)
    {
        case 1:
            break;
        case 2:
            newtio.c_cflag |= CSTOPB;  			break;
        default:
            close(iHandlePuerto);
            return -4;
    }

    newtio.c_oflag = 0;
    newtio.c_lflag = 0;
    newtio.c_cc[VMIN] = 9;
    newtio.c_cc[VTIME] = 5;
    tcflush(iHandlePuerto, TCIFLUSH);
    tcsetattr(iHandlePuerto, TCSANOW, &newtio);

    return iHandlePuerto;
}


