/* 
 * File:   BufferCircular.cpp
 * Author: jorge
 * 
 * Created on 30 de agosto de 2010, 22:44
 */

#include "buffercircular.h"
#include <03-DSIplusUtil/LogCompose.h>

#include <QThread>

#include <unistd.h>

BufferCircular::BufferCircular(QString id_buffer, int n_celdas) : mutex(false, "BufferCircular")
{
	this->id_buffer = id_buffer.toStdString();
    this->n_celdas = n_celdas;
	this->celdas_write = nullptr;
	this->mAutoremoveMode=false;
	this->IniciarBuffer();
}

BufferCircular::~BufferCircular()
{
    this->LiberarBuffer();
}

/**
 * Libera la memoria utilizada en cada uno de los buffers.
 */
void BufferCircular::LiberarBuffer()
{
	if(this->celdas_write == nullptr)
        return;
    BufferImagen *celda_tmp = this->celdas_write;
    BufferImagen *celda_tmp2;
    while(celda_tmp->GetNext() != this->celdas_write)
    {
        celda_tmp2 = celda_tmp->GetNext();
        delete celda_tmp;
        celda_tmp = celda_tmp2;
    }
}

void BufferCircular::setAutoremoveMode(bool autoremoveMode)
{
	mAutoremoveMode = autoremoveMode;
}

/**
 * Reserva la memoria inicial para los buffers.
 */
void BufferCircular::IniciarBuffer()
{
	//pthread_mutex_lock( &mutex1 );e
	if(this->celdas_write != nullptr)
        this->LiberarBuffer();
    BufferImagen *celda_tmp;
	QString nombre_buffer=QString(this->id_buffer.c_str())+"_0";
	this->celdas_write = new BufferImagen(nombre_buffer.toStdString());
    celda_tmp = this->celdas_write;

	for(int k = 1; k < this->n_celdas; k++)
    {
		nombre_buffer=QString(this->id_buffer.c_str())+"_"+QString::number(k);
		celda_tmp->SetNext(new BufferImagen(nombre_buffer.toStdString()));
        celda_tmp = celda_tmp->GetNext();
    }
    celda_tmp->SetNext(this->celdas_write);
    this->celdas_read = this->celdas_write;
}

void BufferCircular::reset()
{
    while(this->semaforo.tryAcquire())
    {
    }
	this->celdas_read = this->celdas_write;
}


/**
 * Escribe en el siguiente buffer al actual los datos pasados como par�metros.
 * @param buffer puntero a la zona de memoria con los datos.
 * @param tamanio tamaño de los datos.
 * @return
 */
int BufferCircular::add(uchar *buffer, int tamanio,struct timespec frame_time)
{
    bool buffers_vacios = false;

    int repeticiones = 0;
	while(!buffers_vacios)
    {
        int cuenta = this->semaforo.available();
        if(cuenta < this->n_celdas)
            buffers_vacios = true;
        else
        {
            if(repeticiones == 5)
			{
				DSI_LOG_WARNING("No hay celdas libres en el buffer "<<id_buffer.c_str()<<". N celdas: "<<this->n_celdas<<" N imagenes esperando: "<<cuenta);
				DSI_LOG_ERROR("El buffer llego a 5 repeticiones");
				return -1;
			}

			if(mAutoremoveMode)
				this->takeOldest();
			else
			{
				QThread::usleep(10);
			}
            repeticiones++;
        }
    }
	if(this->celdas_write == nullptr)
    {
        return -1;
    }
    mutex.lock();

	this->celdas_write->setImage(buffer, tamanio,frame_time);  // NACHO 2106/12/06 -> intercambiado orden de estas dos l�neas
    this->celdas_write = this->celdas_write->GetNext();  // NACHO 2106/12/06 -> intercambiado orden de estas dos l�neas
    this->semaforo.release();
    mutex.unlock();

	return 0;
}

int BufferCircular::add(uchar* buffer, int tamanio)
{
	struct timespec ts;
	clock_gettime(CLOCK_REALTIME, &ts);

	return add(buffer,tamanio,ts);
}

/**
 * Devuelve un puntero al objeto de tipo BufferImagen que se escribió en último lugar.
 * @return
 */
BufferImagen *BufferCircular::takeNewest()
{
    BufferImagen *ret = this->celdas_write;
    ret->BloquearBuffer();

	return ret;

}

/**
 * Extrae (con esta orden el objeto abandona el buffer!!) un puntero al objeto BufferImagen siguiente al último que se escribió y que corresponde al más viejo de los existentes.
 * @return
 */
BufferImagen *BufferCircular::takeOldest()
{
    bool continuar = true;
	BufferImagen *ret = nullptr;
    while(continuar)
    {
        mutex.lock();
        bool disponible = this->semaforo.tryAcquire();
        if(!disponible)
        {
            mutex.unlock();
            continue;
        }
        ret = this->celdas_read;
        this->celdas_read = this->celdas_read->GetNext();
        ret->BloquearBuffer();
//        int cuenta = this->semaforo.available();
        continuar = false;
        mutex.unlock();
    }
//    printf("Quedan %d buffers con imagen\n", cuenta);
    return ret;

}
