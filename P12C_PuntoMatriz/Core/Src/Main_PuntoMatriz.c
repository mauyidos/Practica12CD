/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número de la práctica	: 12C
* Nombre de la práctica	: Punto móvil en matriz LED
* Autor(es)				:
* Asignatura			: Circuitos Digitales
* Grupo					: 4
* Tema					: 4 Microcontroladores
* Subtema				: G - Comunicación Serial
* Fecha de entrega		: 9/11/2026

* Descripción:
	Se tiene que mover un punto en la matriz con la inclinación de
	+-30°

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- Pines de la matriz LED 1088BS. ROW ->|- COL.
		- ROW[1,8]:  9, 14,  8, 12,  1,  7,  2,  5
		- COL[1,8]: 13,  3,  4, 10,  6, 11, 15, 16

		Ubicación de los pines:		16 15 14 13 12 11 10  9
									C1					 C8
								R1	 O  O  O  O  O  O  O  O
									 O  O  O  O  O  O  O  O
									 O  O  O  O  O  O  O  O
									 O  O  O  O  O  O  O  O
									 O  O  O  O  O  O  O  O
									 O  O  O  O  O  O  O  O
									 O  O  O  O  O  O  O  O
								R8	 O  O  O  O  O  O  O  O
											1088BS
									 1  2  3  4  5  6  7  8

	- Expansor MCP23017 a pin de la matriz:
		-A[0,1]: 1, 2, 3, 4, 5, 6, 7, 8
		-B[0,1]: 9, 10, 11, 12, 13, 14, 15, 16
====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"

/********************* Constantes de compilador *********************/

/******************* Variables globales de proceso ******************/

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/

/*-------------- Configuración de periféricos (SETUP) --------------*/

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		if(actualizar){
			actualizar = 0;
		}
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


