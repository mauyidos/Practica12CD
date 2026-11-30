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
		- El desplazamiento de las tierras se tiene que llevar a cabo con las columnas.
		- Primer frame:
			0 0 0 0 0 0 0 0
			0 1 0 0 0 1 0 0
			0 0 1 1 1 0 0 0
			1 1 1 1 1 1 1 0
			1 1 0 1 0 1 1 0
			0 1 1 1 1 1 0 0
			1 1 0 0 0 1 1 0
			0 0 0 0 0 0 0 0
		- Segundo frame:
			0 0 0 0 0 0 0 0
			0 1 0 0 0 1 0 0
			0 0 1 1 1 0 0 0
			0 1 1 1 1 1 0 0
			1 1 0 1 0 1 1 0
			1 1 1 1 1 1 1 0
			0 1 1 0 1 1 0 0
			0 0 0 0 0 0 0 0

	- Expansor MCP23017 a pin de la matriz:
		- A[0,1]: 1, 2, 3, 4, 5, 6, 7, 8
		- B[0,1]: 9, 10, 11, 12, 13, 14, 15, 16

	- DipSwitch [4,1]: A0, A1, A2, A3.
		- A0: Corrimiento en x
		- A1: Dirección del corrimiento en x: 0 izquierda, 1 derecha.
		- A2: Corrimiento hacia abajo.
		- A3: Animación con 2 frames.

	- Botón A5: Forza la lectura de los interruptores.
====================================================================*/

/*********************************************************************
*****************************  Programa  *****************************
*********************************************************************/

/********************** Bibliotecas a utilizar **********************/
#include "stm32f4xx.h"

#include "EXTI_Config.h"
#include "Funciones_Matriz.h"
#include "GPIO_Config.h"
#include "I2C_Config.h"
#include "MCP23017.h"
#include "TIMx_Config.h"

/********************* Constantes de compilador *********************/
//Corrimiento en x
#define	SW4	 GPIOA,GPIO_IDR_ID0
//Derecha/Izquierda'
#define	SW3	 GPIOA,GPIO_IDR_ID1
//Corrimiento hacia abajo
#define	SW2	 GPIOA,GPIO_IDR_ID2
//Animacion
#define	SW1	 GPIOA,GPIO_IDR_ID3

/******************* Variables globales de proceso ******************/
//Banderas
//Actualización de columna
uint8_t actualizar = 1;
//Actualización de posición o frame.
uint8_t movimiento = 0;
//Imagen dinámica
uint8_t desplazamientoX = 0, RnL = 0, down = 0, animacion = 0;

/***************** Prototipos de funciones a utilizar ***************/

/************************ Programa principal ************************/
int main(void){
/*------------------ Variables locales de proceso ------------------*/
	//Variables para la columna y fila activa.
	uint8_t colTemp = 0, rowTemp = 0;

	//Variables para recorrer las columnas y filas.
	uint8_t offsetX = 0, offsetY = 0;

	//Variables para la columna y fila a usar.
	uint8_t col = 0, row = 0;

	//Variables para enviar al expansor de pines
	uint16_t dato = 0;
	uint8_t datos[2] = {0,0};

	//Datos del primer frame
	uint8_t rowMemory[16] = {
			//Datos del primer frame
		//R:  12345678
			0b00011010,	//Datos de ROW en COL1
			0b01011110,	//C2
			0b00110100,	//C3
			0b00111100,	//C4
			0b00110100,	//C5
			0b01011110,	//C6
			0b00011010,	//C7
			0b00000000,	//C8
			//Datos del segundo frame
		//R:  12345678
			0b00001100,	//Datos de ROW en COL1
			0b01011110,	//C2
			0b00110110,	//C3
			0b00111100,	//C4
			0b00110110,	//C5
			0b01011110,	//C6
			0b00001100,	//C7
			0b00000000	//C8
	};

	//Selección del frame
	uint8_t frame = 0;

	//Variable para llevar a cabo el recorrido de columnas
	uint8_t i = 0;

/*-------------- Configuración de periféricos (SETUP) --------------*/
	GPIOA_Config();
	//Lectura inicial de los interruptores
	desplazamientoX = GPIO_ReadPin(SW4);
	RnL = GPIO_ReadPin(SW3);
	down = GPIO_ReadPin(SW2);
	animacion = GPIO_ReadPin(SW1);

	EXTIs_Config();

	I2C1_Inicializar_Maestro();
    MCP23017_Inicializar();

	TIM11_Config();	//Reloj utilizado para crear una imagen en la matriz a 60 Hz.
	TIM10_Config();	//Reloj utilizado para los movimientos en la imagen a 2 Hz.

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		//Escritura en una columna
		if(actualizar){
			actualizar = 0;

			//Se obtiene la columna a utilizar
			colTemp = ~(1 << (7 - i));
			col = (colTemp >> offsetX) | (colTemp << (8 - offsetX));

			//A partir de la columna, se obtiene el dato que deben de tener las filas.
			rowTemp = rowMemory[i + (8 * frame)];
			row = (rowTemp >> offsetY) | (rowTemp << (8 - offsetY));

			//Se registra la iteración o se reinicia.
			if(i < 7) i++;
			else i = 0;

			//Se obtienen las cadenas que se tienen que enviar al expansor.
			dato = MatrizDato(row,col);
			datos[0] = (dato >> 0) & 0xFF;
			datos[1] = (dato >> 8) & 0xFF;

			I2C1_EscribirRegistros(DIR_MCP23017, OLATA, datos, 2);
		}

		//Imagen dinámica
		if(movimiento){
			movimiento = 0;

			if(RnL & desplazamientoX){
				if(offsetX < 7) offsetX++;
				else offsetX = 0;
			}
			if((!RnL) & desplazamientoX){
				if(offsetX > 0) offsetX--;
				else offsetX = 7;
			}

			if(down){
				if(offsetY < 7) offsetY++;
				else offsetY = 0;
			}

			if(animacion) frame ^= 1U;
		}
	}
}

/************* Desarrollo de los prototipos de funciones ************/

/************* Desarrollo de las rutinas de interrupción ************/
//Reloj para las columnas
void TIM1_TRG_COM_TIM11_IRQHandler(void){
	actualizar = 1;
	TIM11->SR &= ~TIM_SR_UIF;
}

//Cambio en el interruptor del desplazamiento en x de la imagen.
void EXTI0_IRQHandler(void){
	desplazamientoX = GPIO_ReadPin(SW4);
	EXTI->PR |= EXTI_PR_PR0;
}

//Cambio en el interruptor del corrimiento hacia la izquierda o derecha.
void EXTI1_IRQHandler(void){
	RnL = GPIO_ReadPin(SW3);
	EXTI->PR |= EXTI_PR_PR1;
}

//Cambio en el interruptor del corrimiento hacia abajo.
void EXTI2_IRQHandler(void){
	down = GPIO_ReadPin(SW2);
	EXTI->PR |= EXTI_PR_PR2;
}

//Cambio en el interruptor de la animación
void EXTI3_IRQHandler(void){
	animacion = GPIO_ReadPin(SW1);
	EXTI->PR |= EXTI_PR_PR3;
}

//Forzar lectura de los interruptores
void EXTI9_5_IRQHandler(void){
	desplazamientoX = GPIO_ReadPin(SW4);
	RnL = GPIO_ReadPin(SW3);
	down = GPIO_ReadPin(SW2);
	animacion = GPIO_ReadPin(SW1);
	EXTI->PR |= (EXTI_PR_PR7 | EXTI_PR_PR5);
}

//Reloj para los movimientos
void TIM1_UP_TIM10_IRQHandler(void){
	movimiento = 1;
	TIM10->SR &= ~TIM_SR_UIF;
}

//====================================================================


