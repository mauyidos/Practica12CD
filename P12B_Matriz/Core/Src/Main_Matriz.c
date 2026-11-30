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
		- La imagen que se utilizará es la siguiente:
			0 0 0 0 0 0 0 0
			0 1 0 0 0 1 0 0
			0 0 1 1 1 0 0 0
			1 1 1 1 1 1 1 0
			1 1 0 1 0 1 1 0
			0 1 1 1 1 1 0 0
			1 1 0 0 0 1 1 0
			0 0 0 0 0 0 0 0
		- Segundo frame (puede que no se encuentre para la versión final):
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
		- A0: Activar imagen dinámica.
		- A1: Corrimiento hacia la izquierda (0) o derecha (1).
		- A2: Corrimiento hacia abajo (0) o arriba (1) (puede que no se encuentre para la versión final).
		- A3: Animación con 2 frames (puede que no se encuentre para la versión final).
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
//Actualización de columna
uint8_t actualizar = 1;
//Actualización de posición o frame.
uint8_t movimiento = 0;
//Imagen dinámica
uint8_t dinamico = 0, RnL = 0; //UnD = 0, animacion = 0;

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

	TIM11_Config();	//Reloj utilizado para crear una imagen en la matriz a 60 Hz.
	//TIM10_Config();	//Reloj utilizado para los movimientos en la imagen a 2 Hz.

/*--------------------- Ciclo infinito (LOOP) ----------------------*/
	while(1){
		//Escritura en una columna
		if(actualizar){
			actualizar = 0;

			//Se obtiene la columna a utilizar
			col = ~(1 << (7 - i));

			//A partir de la columna, se obtiene el dato que deben de tener las filas.
			row = rowF1[i];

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
		if(dinamico & movimiento){
			movimiento = 0;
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

//Cambio en el interruptor del dinamismo de la imagen.
void EXTI0_IRQHandler(void){
	dinamico = GPIO_ReadPin(SW4);
	EXTI->PR |= EXTI_PR_PR0;
}

//Cambio en el interruptor del corrimiento hacia la izquierda o derecha.
void EXTI1_IRQHandler(void){
	RnL = GPIO_ReadPin(SW3);
	EXTI->PR |= EXTI_PR_PR1;
}

/*/Cambio en el interruptor del corrimiento hacia abajo o arriba.
void EXTI2_IRQHandler(void){
	UnD = GPIO_ReadPin(SW2);
	EXTI->PR |= EXTI_PR_PR2;
}

//Cambio en el interruptor de la animación
void EXTI3_IRQHandler(void){
	animacion = GPIO_ReadPin(SW1);
	EXTI->PR |= EXTI_PR_PR3;
}*/

//Reloj para los movimientos
void TIM1_UP_TIM10_IRQHandler(void){
	movimiento = 1;
	TIM10->SR &= ~TIM_SR_UIF;
}

//====================================================================


