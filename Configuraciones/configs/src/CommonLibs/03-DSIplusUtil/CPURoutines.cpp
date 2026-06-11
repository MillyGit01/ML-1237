/*
 * CPURoutines.cpp
 *
 *  Created on: 10/04/2010
 *      Author: developer
 */

#include "CPURoutines.h"
#include <unistd.h>
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <sched.h>
#include <sys/syscall.h>


int GetNumberOfCPUs()
{
	int n;
	n=sysconf(_SC_NPROCESSORS_ONLN);
	return n;
}

int GetCurrentThreadCPU()
// Devuelve -1 si puede correr en varias CPUs (no ha sido fijado con sched_setaffinity)
{
	cpu_set_t cpu_mask;
	int err;
	int nCPUs,iCPU,nPossibleCPUs,iCurrentCPU;

	nCPUs=GetNumberOfCPUs();
	err=sched_getaffinity(GETTID(),sizeof(cpu_mask),&cpu_mask);
	if (err)
		return -1;
	for (iCPU=0,nPossibleCPUs=0,iCurrentCPU=-1;iCPU<nCPUs;iCPU++)
		if (CPU_ISSET(iCPU,&cpu_mask))
		{
			iCurrentCPU=iCPU;
			nPossibleCPUs++;
		}
	if (nPossibleCPUs!=1)
		return -1;
	if (iCurrentCPU!=sched_getcpu())
		return -1;
	return iCurrentCPU;
}

int SetCurrentThreadCPU(int iCPU)
{
	cpu_set_t cpu_mask;
	int err;
	int nCPUs;

	nCPUs=GetNumberOfCPUs();
	if (iCPU<0 || iCPU>nCPUs)
		return -1;
	CPU_ZERO(&cpu_mask);
	CPU_SET(iCPU,&cpu_mask);
	err=sched_setaffinity(GETTID(),sizeof(cpu_mask),&cpu_mask);
	if (err)
		return -1;
	return 0;
}
