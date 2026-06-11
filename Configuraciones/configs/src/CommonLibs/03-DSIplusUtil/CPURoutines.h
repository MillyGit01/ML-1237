/*
 * CPURoutines.h
 *
 *  Created on: 10/04/2010
 *      Author: developer
 */

#ifndef CPUROUTINES_H_
#define CPUROUTINES_H_

#include <sys/types.h>

#define GETTID() syscall(__NR_gettid)
int GetNumberOfCPUs();
int GetCurrentThreadCPU();
int SetCurrentThreadCPU(int iCPU);
int GetThreadCPU(pid_t ttid=-1);	// Necesita ttid obtenido con gettid()


#endif /* CPUROUTINES_H_ */
