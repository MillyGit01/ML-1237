/*
 * RingBuffer.h
 *
 *  Created on: 21/04/2014
 *      Author: jorge
 */

#ifndef RINGBUFFER_H_
#define RINGBUFFER_H_

#include <iostream>
#include <iterator>
#include <vector>
#include <pthread.h>

using namespace std;

/**
 * Implementación de un contenedor en formato de buffer circular
 */
template<class T> class RingBuffer
{
private:
	vector <T> lst;
	T *bufferOutput;
	int size;
	int firstValid;
	int next2Write;
	int lastRead;
	pthread_mutex_t controlmutex = PTHREAD_MUTEX_INITIALIZER;
public:
	RingBuffer()
	{
		firstValid = 0;
		next2Write = 0;
		bufferOutput = NULL;
	}
	~RingBuffer()
	{
		if(bufferOutput)
			delete [] bufferOutput;
	}
	void reserve(int sizeIn)
	{
		this->lst.reserve(sizeIn);
		T t;
		for(int k = 0; k < sizeIn; k++) this->lst.insert(this->lst.begin()+k, t);	//Creamos los elementos aunque sean vacíos.
		size = sizeIn;
		bufferOutput = new T[sizeIn];
	}
	int getBufferSize()
	{
		return this->size;
	}
	void add(T &in)
	{
		static bool unavuelta = false;
		pthread_mutex_lock(&controlmutex);
		this->lst[next2Write] = in;
		next2Write++;
		if(next2Write >= size)
		{
			next2Write = 0;
			unavuelta = true;
		}
		if(unavuelta)
			firstValid = next2Write;
		pthread_mutex_unlock(&controlmutex);
	}

	T* getFirst()
	{
		lastRead = firstValid;
		return &this->lst[firstValid];
	}

	T* getLast()
	{
		pthread_mutex_lock(&controlmutex);
		if(lastRead >= size)
			lastRead = 0;
		if(lastRead == next2Write)
		{
			pthread_mutex_unlock(&controlmutex);
			return NULL;
		}
		pthread_mutex_unlock(&controlmutex);
		return &this->lst[lastRead];
	}

	T* getNext()
	{
		pthread_mutex_lock(&controlmutex);
		lastRead++;
		if(lastRead >= size)
			lastRead = 0;
		if(lastRead == next2Write)
		{
			pthread_mutex_unlock(&controlmutex);
			return NULL;
		}
		pthread_mutex_unlock(&controlmutex);
		return &this->lst[lastRead];
	}
	T* getData()
	{
		pthread_mutex_lock(&controlmutex);
		for(int k = 0, pos = firstValid; k < this->size; k++, firstValid++, pos++)
		{
			if(pos == this->size)
				pos = 0;
			this->bufferOutput[k] = this->lst[pos];
		}
		pthread_mutex_unlock(&controlmutex);
		return this->bufferOutput;
	}
};

#endif /* RINGBUFFER_H_ */
