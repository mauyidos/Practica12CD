/*
 * MCP23017.h
 *
 *  Created on: 4 nov 2026
 *      Author: nacho
 */

#ifndef INC_MCP23017_H_
#define INC_MCP23017_H_

/********************* Constantes de compilador *********************/
#define DIR_MCP23017	0x20 //Dirección del dispositivo

//Direcciones de registros del MCP23017 en el banco 0
#define IODIRA		0x00
#define IODIRB		0x01
#define IPOLA		0x02
#define IPOLB		0x03
#define GPINTENA	0x04
#define GPINTENB	0x05
#define DEFVALA		0x06
#define DEFVALB		0x07
#define INTCONA		0x08
#define INTCONB		0x09
#define IOCON		0x0A
#define GPPUA		0x0C
#define GPPUB		0x0D
#define INTFA		0x0E
#define INTFB		0x0F
#define INTCAPA		0x10
#define INTCAPB		0x11
#define GGPIOA		0x12
#define GGPIOB		0x13
#define OLATA   	0x14
#define OLATB   	0x15

//Pines del MCP23017
#define RST GPIOB,GPIO_IDR_ID2
#define ITA GPIOB,GPIO_IDR_ID1
#define ITB GPIOB,GPIO_IDR_ID0

/***************** Prototipos de funciones a utilizar ***************/
void MCP23017_Inicializar(void);

#endif /* INC_MCP23017_H_ */
