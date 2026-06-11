/*! \file 
	\brief Crea un buffer rotatorio que se puede pisar.
	
	Clase que implementa un buffer rotativo, se a�aden nuevos datos al final y se eliminan los mas antiguos.
	En la clase hay dos buffers, uno protegido y otro que es con el que las clases externas trabajan(para poder
	hacer calculos sobre el). El buffer tiene posiciones negativas para poder usar filtros 
	\date 05-2010
	\author Marcos Perez*/
#ifndef CBUFFCLAS
#define CBUFFCLAS

#ifndef FLOTANTE
#define FLOTANTE

typedef  float flotante;
#endif
#include <pthread.h>
/** \class CBuffer
	\brief Clase que implementa un buffer rotativo, se anaden nuevos datos al final y se eliminan los mas antiguos
	en la clase hay dos buffers, uno protegido y otro que es con el que las clases externas trabajan(para poder
	hacer calculos sobre el).Este buffer tiene unos elementos negativos a la izda del inicio del buffer que guardan
	valores anteriores para poder aplicar filtros.

	Disposicion del buffer y buffer auxiliar.
	\code
		|*****(LONG_AUXILIAR)*******|--------------------(BUFFER)------------------------------|
	\endcode
*/				

/** @brief Numero de valores negativos que puede tener el buffer.*/
#define LONGITUD_AUXILIAR 20  

// CBuffer

class CBuffer 
{
//****************************************** FUNCIONES **************************************//
//*******************************************************************************************//
	public:
	CBuffer(int ndatos=0);
	/** \brief  Devuelve el n� de datos almacenados.*/
	int GetNumeroDatos();
	/** \brief Devuelve el buffer copia.*/
	flotante* GetBuffer();
	/** \brief Inserta datos en el buffer principal rota a la derecha.
	\param valores: buffer con los datos.
	\param ndatos; datos copiados.
	\return  0 si no se lleno el buffer 1 si ya se lleno y se rota.*/
	int InsertaDatos(flotante *valores,int ndatos);
/** \brief Devuelve el numero de datos actual.
		\return Numero de datos actual.*/
	int GetNumeroDatosAct(){return m_ndatos_actual;};	
	~CBuffer();
	/** \brief asigna numerod de datos y reinicia la clase.
		\param numero_datos n� de datos a asignar.*/
	void SetNdatos(int numero_datos);
	/** \brief Calcula la media de los datos.
			\return Media calculada.*/
	flotante CalculaMedia();

//****************************************** VARIABLES **************************************//
//*******************************************************************************************//
protected:
	flotante * m_buffer;			//!< Buffer donde se trabaja.
	flotante	*m_copia;				//!< Buffer que se da al exterior. 
	int m_ndatos;							//!< Longitud de datos.			
	int m_ndatos_actual;			//!< Numero datos actual.
	pthread_mutex_t mutex_acceso;//!< Mutex de control.
};

#endif
