/*
 * Funciones_Matriz.h
 *
 *  Created on: 28 nov 2026
 *      Author: mauyidos
 *
 * Se toma en cuenta la matriz LED 1088BS con los siguientes pines:
 *		- ROW[1,8]:  9, 14,  8, 12,  1,  7,  2,  5
 *		- COL[1,8]: 13,  3,  4, 10,  6, 11, 15, 16
 */

#ifndef INC_FUNCIONES_MATRIZ_H_
#define INC_FUNCIONES_MATRIZ_H_

//Devuelve un dato de 16 bits que describe los pines conectados del expansor a la matriz
uint16_t MatrizDato(uint8_t col, uint8_t row);

#endif /* INC_FUNCIONES_MATRIZ_H_ */
