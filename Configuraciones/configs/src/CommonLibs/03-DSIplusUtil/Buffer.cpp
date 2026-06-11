// Buffer.cpp: archivo de implementaci�n
/*!\file 
	\brief Archivo de implementacion de la clase CBuffer.
	\date 05-2010
	\author Marcos Perez*/

//#include "stdafx.h"
#include "Buffer.h"
#include <string.h>
#include <stdio.h>
// CBuffer
#define incremento sizeof(flotante)/4

//IMPLEMENT_DYNAMIC(CBuffer, CWnd)
CBuffer::CBuffer(int ndatos)
{
	pthread_mutex_init(&mutex_acceso, nullptr);
	m_ndatos_actual=0;											
	m_ndatos=ndatos;
	m_buffer=nullptr;
	m_copia=nullptr;
	SetNdatos(ndatos);

}

CBuffer::~CBuffer()
{
	if(m_buffer!=nullptr)
		delete [] m_buffer;
	if(m_copia!=nullptr)
	delete [] m_copia;
}
void CBuffer::SetNdatos(int numero_datos)
{
	pthread_mutex_lock( &mutex_acceso );
	if(nullptr!=m_buffer)
		delete [] m_buffer;
	if(nullptr!=m_copia)
		delete [] m_copia;
	m_buffer=new flotante[numero_datos+LONGITUD_AUXILIAR];
	m_copia=new flotante[(numero_datos<<1)+LONGITUD_AUXILIAR];///para los calculos de la fft
	memset(m_buffer,0,(numero_datos+LONGITUD_AUXILIAR)*sizeof(flotante));
	memset(m_copia,0,((numero_datos<<1)+LONGITUD_AUXILIAR)*sizeof(flotante));
	m_ndatos_actual=0;											
	m_ndatos=numero_datos;
	printf("set %d datos",m_ndatos);
	pthread_mutex_unlock( &mutex_acceso);
}

int CBuffer::GetNumeroDatos()
{
	return m_ndatos;
}

flotante* CBuffer::GetBuffer()
{
		return &m_copia[LONGITUD_AUXILIAR];
}

int CBuffer::InsertaDatos(flotante* valores,int datos)// devuelve 1 si se lleno el buffer
{
	pthread_mutex_lock( &mutex_acceso );
	if(m_ndatos_actual<m_ndatos)//rellenamos un buffer completo 
	{
		if((m_ndatos-m_ndatos_actual)>datos)
		{
			memcpy(&m_buffer[LONGITUD_AUXILIAR+m_ndatos_actual],valores,datos*sizeof(flotante));
			m_ndatos_actual+=datos;
			memcpy(m_copia,m_buffer,(m_ndatos+LONGITUD_AUXILIAR)*sizeof(flotante));
			pthread_mutex_unlock( &mutex_acceso);
			return 0;
		}
		else 
		{
			memcpy(&m_buffer[LONGITUD_AUXILIAR+m_ndatos_actual],valores,(m_ndatos-m_ndatos_actual)*sizeof(flotante));
			m_ndatos_actual+=(m_ndatos-m_ndatos_actual);
			memcpy(m_copia,m_buffer,(m_ndatos+LONGITUD_AUXILIAR)*sizeof(flotante));
			pthread_mutex_unlock( &mutex_acceso);
			return 0;
		}
	}
	else // ya llenamos un buffer 
		if(datos<=m_ndatos)
		{
			int ndat=LONGITUD_AUXILIAR>datos ? datos : LONGITUD_AUXILIAR;//datos a mover
			memmove(m_buffer,&m_buffer[ndat],(LONGITUD_AUXILIAR)*sizeof(flotante));
			memmove(&m_buffer[LONGITUD_AUXILIAR],&m_buffer[datos+LONGITUD_AUXILIAR],(m_ndatos-datos)*sizeof(flotante));
			memcpy(&m_buffer[m_ndatos-datos+LONGITUD_AUXILIAR],valores,datos*sizeof(flotante));
			memcpy(m_copia,m_buffer,(m_ndatos+LONGITUD_AUXILIAR)*sizeof(flotante));
			pthread_mutex_unlock( &mutex_acceso);
			return 1;
		}
	pthread_mutex_unlock( &mutex_acceso);
	return 1;
}

flotante CBuffer::CalculaMedia()
{
	pthread_mutex_unlock( &mutex_acceso);
	flotante sum=0;
	for(int r=0;r<m_ndatos_actual;r++)
		sum+=m_buffer[r];
	return sum/m_ndatos_actual;
	pthread_mutex_unlock( &mutex_acceso);
}
