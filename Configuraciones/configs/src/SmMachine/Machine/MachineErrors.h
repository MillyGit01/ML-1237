#ifndef ACTIONMACHINEERRORS_H
#define ACTIONMACHINEERRORS_H

#define I00_00_00 TR("I00.00.00 - Máquina ok.")
#define I00_00_01 TR("I00.00.01 - Iniciando máquina.")
#define I00_00_02 TR("I00.00.02 - Máquina iniciada correctamente.")
#define I00_00_03 TR("I00.00.03 - Cálculos %1 terminados. Resultado: %2.")
#define I00_00_04 TR("I00.00.04 - Midiendo.")
#define I00_00_05 TR("I00.00.05 - Fin de medición.")

#define E00_00_00 TR("E00.00.00 - Error desconocido.")

#define E00_01_00 TR("E00.01.00 - Error iniciando. Controlador de motores no encontrado.")
#define E00_01_01 TR("E00.01.01 - Error iniciando. Sensor no encontrado.")
#define E00_01_02 TR("E00.01.02 - Error iniciando. Problema cargando cinemática de la máquina.")
#define E00_01_03 TR("E00.01.03 - Error iniciando. Imposible inciar sensor %1.")
#define E00_01_04 TR("E00.01.04 - Error iniciando. Problema al iniciar el controlador.")
#define E00_01_05 TR("E00.01.05 - Error iniciando. Problema cargando cinemática de la máquina.")

#define E00_02_00 TR("E00.02.00 - Error en receta. Archivo .seq corrupto")
#define E00_02_01 TR("E00.02.01 - Error en receta. Archivo .meas corrupto")
#define E00_02_02 TR("E00.02.02 - Error en receta.")


#define E01_00_00 "E01.00.00 - Error en acción de máquina. Timeout. Máquina detenida por seguridad."

#define E01_01_00 TR("E01.01.00 - Error en acción de máquina. Controlador de motor no encontrado.")
#define E01_01_01 TR("E01.01.01 - Error en acción de máquina. Fallo cargando parametrización de motor.")
#define E01_01_02 TR("E01.01.02 - Error en acción de máquina. Timeout. Posición objetivo  no alcanzada.")

#define E01_02_00 TR("E01.02.00 - Error en acción de máquina. Controlador de sensor no encontrado.")
#define E01_02_01 TR("E01.02.01 - Error en acción de máquina. Imposible iniciar adquisición con el sensor %1.")
#define E01_02_02 TR("E01.02.02 - Error en acción de máquina. Imposible detener adquisición con el sensor %1.")
#define E01_02_03 TR("E01.02.03 - Error en acción de máquina. Timeout. Tiempo de espera en adquisición del sensor sobrepasado.")

#endif // ACTIONMACHINEERRORS_H
