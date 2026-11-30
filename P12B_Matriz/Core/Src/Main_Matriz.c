/*********************************************************************
****************************  Encabezado  ****************************
**********************************************************************
* Número de la práctica	: 12B
* Nombre de la práctica	: Matriz LED con MCP23017
* Autor(es)				:
* Asignatura			: Circuitos Digitales
* Grupo					: 4
* Tema					: 4 Microcontroladores
* Subtema				: G - Comunicación Serial
* Fecha de entrega		: 9/11/2026

* Descripción:
	Se visualiza una imagen estática o dinámica.
	Corrimiento ciclico hacia el lado izquierdo o derecho.
	Selector con 4 interruptores.

* Microcontrolador:
	- Núcleo del microcontrolador	: ARM Cortex M4
	- Matrícula del microcontrolador: STM32F411CEU6
	- Tarjeta de desarrollo			: BlackPill v3.1

* Notas:
	- Pines de la matriz LED 1088BS. ROW ->|- COL.
		- ROW[1,8]:  9, 14,  8, 12,  1,  7,  2,  5
		- COL[1,8]: 13,  3,  4, 10,  6, 11, 15, 16
		- Ubicación de los pines:	16 15 14 13 12 11 10  9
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
		- El desplazamiento de las tierras se tiene que llevar a cabo
		  con las columnas.
		- La imagen que se utilizará es la siguiente:
			0 0 0 0 0 0 0 0
			0 1 0 0 0 1 0 0
			0 0 1 1 1 0 0 0
			1 1 1 1 1 1 1 0
			1 1 0 1 0 1 1 0
			0 1 1 1 1 1 0 0
			1 1 0 0 0 1 1 0
			0 0 0 0 0 0 0 0
		- Segundo frame (referencia, puede que no se encuentre para la versión final)
			0 0 0 0 0 0 0 0
			0 1 0 0 0 1 0 0
			0 0 1 1 1 0 0 0
			0 1 1 1 1 1 0 0
			1 1 0 1 0 1 1 0
			1 1 1 1 1 1 1 0
			0 1 1 0 1 1 0 0
			0 0 0 0 0 0 0 0
	- Expansor MCP23017 a pin de la matriz:
		-A[0,1]: 1, 2, 3, 4, 5, 6, 7, 8
		-B[0,1]: 9, 10, 11, 12, 13, 14, 15, 16

	- DipSwitch [4,1]: A0, A1, A2, A3
====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"

#include "Funciones_Matriz.h"
#include "GPIO_Config.h"
#include "I2C_Config.h"
#include "MCP23017.h"
#include "TIMx_Config.h"
/********************* Constantes de compilador *********************/
//Imagen dinámica/estática'
#define	SW4	 GPIOA,GPIO_IDR_ID0
//Derecha/Izquierda'
#define	SW3	 GPIOA,GPIO_IDR_ID1
//Sin uso actual
#define	SW2	 GPIOA,GPIO_IDR_ID2
//Sin uso actual
#define	SW1	 GPIOA,GPIO_IDR_ID3

/******************* Variables globales de proceso ******************/
//Variables para la columna y fila activa
uint8_t col = (1 << 7), row = 0;
//Datos de la imagen inicial
uint8_t rowF1[8] = {
	//R:  12345678
		0b00011010,	//Datos de ROW en COL1
		0b01011110,	//C2
		0b00110100,	//C3
		0b00111100,	//C4
		0b00110100,	//C5
		0b01011110,	//C6
		0b00011010,	//C7
		0b00000000	//C8
};
/*/Datos iniciales del segundo frame
uint8_t rowF2[8] = {
	//R:  12345678
		0b00001100,	//Datos de ROW en COL1
		0b01011110,	//C2
		0b00110110,	//C3
		0b00111100,	//C4
		0b00110110,	//C5
		0b01011110,	//C6
		0b00001100,	//C7
		0b00000000	//C8
};*/
//Banderas
uint8_t actualizar = 1;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/
	uint16_t dato = 0;
	uint8_t datos[2] = {0,0};
	uint8_t i = 0;

	row = 0xFF;

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();

	I2C1_Inicializar_Maestro();
    MCP23017_Inicializar();

	TIM11_Config();

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		//Escritura en una columna
		if(actualizar){
			actualizar = 0;

			//Se lleva a cabo el corrimiento de columnas
			if(col == 1) col = (1 << 7);
			else col = col >> 1;

			//A partir de la columna, se obtiene el dato que deben de tener las filas.
			for(i = 0; i < 8; i++){
				if(col == (1 << (7 - i))){
					row = rowF1[i];
					break;
				}
			}

			//Se obtienen las cadenas que se tienen que enviar al expansor.
			dato = MatrizDato(row,col);
			datos[0] = (dato >> 0) & 0xFF;
			datos[1] = (dato >> 8) & 0xFF;

			I2C1_EscribirRegistros(DIR_MCP23017, OLATA, datos, 2);
		}
	}
}

/************* Desarrollo de los prototipos de funciones ************/
void TIM1_TRG_COM_TIM11_IRQHandler(void){
	actualizar = 1;
	TIM11->SR &= ~TIM_SR_UIF;
}

/************* Desarrollo de las rutinas de interrupción ************/

//====================================================================


