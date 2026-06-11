
#include "tiempos.h"

#include <stdio.h>

/**
 * Capturamos los tiempos de inicio de una accion
 */
void capturaTiemposInicio(ticks * t, double * ini, timeval tim)
{
	gettimeofday(&tim, NULL);

	*(t)=getticks();
	*(ini)=tim.tv_sec+(tim.tv_usec/1000000.0);
}

/**
 * Capturamos los tiempos de inicio de una accion
 */
void capturaTiemposFin(ticks startCycle, double t1, timeval tim, double cpuFreq, char * mensaje)
{
	ticks endCycle=getticks();
	gettimeofday(&tim, NULL);

	double tiempoMseg=(elapsed(endCycle,startCycle)/cpuFreq)*1000;
	printf("Tiempo para %s (capturado con cycle) %lf ms \n", mensaje, tiempoMseg);

	double t2=tim.tv_sec+(tim.tv_usec/1000000.0);
	printf ("Tiempo para %s (capturado con gettimeofday) %lf ms\n\n", mensaje,(t2-t1) * 1000);
}

void capturaTiemposIntervaloFin(ticks startCycle, double t1, timeval tim, double cpuFreq, float *intervalo_cycle, float *intervalo_gettimeofday)
{
	ticks endCycle=getticks();
	gettimeofday(&tim, NULL);

	*intervalo_cycle=(elapsed(endCycle,startCycle)/cpuFreq)*1000;

	*intervalo_gettimeofday=(tim.tv_sec+(tim.tv_usec/1000000.0))*1000;
}

double calibrarFrecuenciaCPU()
{
	ticks start,end;
	double totalTicks;
	int i;
	for (i=0,totalTicks=0;i<10;i++)
	{
	  start=getticks();
	  usleep(100000);
	  end=getticks();
	  totalTicks+=elapsed(end,start);
	}
	return totalTicks;
}
