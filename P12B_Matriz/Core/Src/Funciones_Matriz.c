/*
 * Funciones_Matriz.c
 *
 *  Created on: 28 nov 2026
 *      Author: mauyidos
 */

#include "stm32f4xx.h"
#include "Funciones_Matriz.h"

/*
 * La siguiente función devuelve un dato de 16 bits con las siguientes características:
 * row es el dato de los pixeles encendidos en la columna de arriba hacia abajo (menos significativo).
 * col es el dato de la columna activa de izquierda a derecha (menos significativo).
 * col tiene que estar negado para funcionar correctamente.
 * Los bits 0-7 describen al puerto A del expansor.
 * Los bits 8-15 describen al puerto B del expansor.
 */
uint16_t MatrizDato(uint8_t row, uint8_t col){
			//Filas
	return    (((row >> 7) & 1U) << ( 9 - 1))
			| (((row >> 6) & 1U) << (14 - 1))
			| (((row >> 5) & 1U) << ( 8 - 1))
			| (((row >> 4) & 1U) << (12 - 1))
			| (((row >> 3) & 1U) << ( 1 - 1))
			| (((row >> 2) & 1U) << ( 7 - 1))
			| (((row >> 1) & 1U) << ( 2 - 1))
			| (((row >> 0) & 1U) << ( 5 - 1))
			//Columnas
			| (((col >> 7) & 1U) << (13 - 1))
			| (((col >> 6) & 1U) << ( 3 - 1))
			| (((col >> 5) & 1U) << ( 4 - 1))
			| (((col >> 4) & 1U) << (10 - 1))
			| (((col >> 3) & 1U) << ( 6 - 1))
			| (((col >> 2) & 1U) << (11 - 1))
			| (((col >> 1) & 1U) << (15 - 1))
			| (((col >> 0) & 1U) << (16 - 1));
}
