/*
 * tiempos.h
 *
 *  Created on: 26/04/2010
 *      Author: usuario
 */

#ifndef TIEMPOS_H_
#define TIEMPOS_H_

#include "cycle.h"
#include <unistd.h>
#include <time.h>
#include <sys/time.h>

/**
 * \ingroup dsiplusutil
 * Calcula la frecuencia de la CPU
 */
double calibrarFrecuenciaCPU();

/**
 * \ingroup dsiplusutil
 * Capturamos los tiempos de inicio de una accion
 */
void capturaTiemposInicio(ticks * t, double * ini, timeval tim);

/**
 * \ingroup dsiplusutil
 * Capturamos los tiempos de inicio de una accion
 */
void capturaTiemposFin(ticks startCycle, double t1, timeval tim, double cpuFreq, char * mensaje);

/**
 * \ingroup dsiplusutil
 * Para recuperar solamente los tiempos.
 */
void capturaTiemposIntervaloFin(ticks startCycle, double t1, timeval tim, double cpuFreq, float *intervalo_cycle, float *intervalo_gettimeofday);;

#endif /* TIEMPOS_H_ */
