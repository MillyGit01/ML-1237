/* 
 * File:   svsBufferImagen.cpp
 * Author: jorge
 * 
 * Created on 30 de agosto de 2010, 22:06
 */

#include "bufferimagen.h"


#include <03-DSIplusUtil/LogCompose.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/**
 *
 * @param log
 * @param id_buffer nombre del buffer para identificarlo, en general consistir� en un identificador �nico.
 */
BufferImagen::BufferImagen(string id_buffer) : mutex(false, "BufferImagen")
{
    this->id_buffer = id_buffer;
	this->next = nullptr;
	this->buffer = nullptr;
    this->memoria_reservada = 0;
}

BufferImagen::~BufferImagen()
{
    free(this->buffer);
}

/**
 * Asignaci�n al siguiente buffer apuntado.
 * @param next
 */
void BufferImagen::AsignarSiguiente(BufferImagen *next)
{
    this->next = next;
}

/**
 * Escribe datos en el buffer interior comprobando si hay suficiente memoria reservada.
 * @param imagen buffer que contiene los datos que se desean almacenar en el buffer.
 * @param tamanio tama�o de los datos a escribir.
 */
void BufferImagen::setImage(uchar* imagen, int tamanio,struct timespec frame_time)
{
    mutex.lock();
    if(tamanio > this->memoria_reservada)
    {
        this->buffer = (uchar *)realloc(this->buffer, tamanio);
        this->memoria_reservada = tamanio;

//		DSI_LOG_5("Se aumentó el tamaño de memoria reservada a "<< this->memoria_reservada << "bytes para el buffer "<<id_buffer.c_str());
    }
    memcpy(this->buffer, imagen, tamanio);
    this->memoria_utilizada = tamanio;
    this->buffer_time=frame_time;
    mutex.unlock();
}

/**
 * Antes de trabajar con el buffer se bloquea. Esto se hace porque el acceso, cuando se realiza a trav�s de un buffer circular, por ejemplo,
 * se hace en dos pasos, por tanto primero el buffer circular deber� bloquearse y durante ese periodo se bloquea esta celda, a continuaci�n
 * se devuelve la celda, se accede a los datos y se libera con el m�todo "LiberarBuffer".
 */
void BufferImagen::BloquearBuffer()
{
//    mutex.lock();
}

/**
 * Permite recuperar el buffer de la imagen, el m�todo bloquea un mutex para que la memoria no pueda ser modificada mientras tanto.
 * Tras terminar con la utilizaci�n de buffer es necesario liberarlo utilizando el m�todo "LiberarBuffer".
 * @param tamanio
 * @return
 */
uchar *BufferImagen::GetBuffer(int* tamanio)
{
    *tamanio = this->memoria_utilizada;
    return this->buffer;
}

/**
 * Despu�s de recuperar un buffer es necesario liberarlo una vez utilizado.
 */
void BufferImagen::LiberarBuffer()
{
//    mutex.unlock();
}
