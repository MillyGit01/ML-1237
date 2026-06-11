/*
 * File:   BufferCircular.h
 * Author: jorge
 *
 * Esta clase implementa un buffer circular y permite acceder al mismo con diferentes punteros no siendo necesario iterar a trav�s de ellos, sino
 * utilizando accesos.
 *
 * Created on 30 de agosto de 2010, 22:44
 */

#ifndef BUFFERCIRCULAR_H
#define	BUFFERCIRCULAR_H

#include "bufferimagen.h"
#include <QSemaphore>
#include <QMutex>
#include <stdio.h>
#include "QMyMutex.h"
#include <time.h>

/**
 * \ingroup dsiplusutil
 *
 */

class BufferCircular
{
	public:
		BufferCircular(QString id_buffer, int n_celdas);
		virtual ~BufferCircular();

		int add(uchar* buffer, int tamanio,struct timespec frame_time);
		int add(uchar* buffer, int tamanio);
		BufferImagen* takeNewest();
		BufferImagen* takeOldest();
		void reset();

		void setAutoremoveMode(bool autoremoveMode);

	private:
		void IniciarBuffer();
		void LiberarBuffer();
		string id_buffer;
		int n_celdas;   //!< Número de posiciones del buffer circular.
		BufferImagen *celdas_write;
		BufferImagen *celdas_read;
		QSemaphore semaforo;
		QMyMutex mutex;
		bool mAutoremoveMode; //!< Booleano que, activado, va desechando las celdas de mayor antigüedad cuando el buffer está lleno
};

#endif	/* BUFFERCIRCULAR_H */

