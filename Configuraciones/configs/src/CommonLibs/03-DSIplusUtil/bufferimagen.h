/* 
 * File:   svsBufferImagen.h
 * Author: jorge
 *
 * Esta clase gestiona un buffer para una imagen.
 *
 * Created on 30 de agosto de 2010, 22:06
 */

#ifndef SVSBUFFERIMAGEN_H
#define	SVSBUFFERIMAGEN_H

#include "logmanager.h"
#include <QMutex>
#include "QMyMutex.h"

typedef unsigned char uchar;

/**
 * \ingroup dsiplusutil
 *
 */
class BufferImagen {
public:
	BufferImagen(string id_buffer);

	void AsignarSiguiente(BufferImagen *next);
	void setImage(uchar *imagen, int tamanio,struct timespec frame_time);
    BufferImagen *GetNext(){return this->next;}
    void BloquearBuffer();
    uchar *GetBuffer(int *tamanio);
    struct timespec GetTime() { return buffer_time; }
    void LiberarBuffer();
    void SetNext(BufferImagen *next_tmp){this->next = next_tmp;}
    virtual ~BufferImagen();

private:
    string id_buffer;
    BufferImagen *next;
    uchar *buffer;
    struct timespec buffer_time;
    int memoria_reservada;
    int memoria_utilizada;
    QMyMutex mutex;
};

#endif	/* SVSBUFFERIMAGEN_H */

