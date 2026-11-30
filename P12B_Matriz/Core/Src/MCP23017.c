/*
 * MCP23017.c
 */
#include "stm32f4xx.h"
#include "I2C_Config.h"
#include "MCP23017.h"

#include "Funciones_Matriz.h"

/************* Desarrollo de los prototipos de funciones ************/
void MCP23017_Inicializar(void){
	//0 pin como salida, 0 pull up deshabilitado
	uint8_t REG[2] = {0x00, 0x00};	//Se utilizará este dato para todos los registros

	I2C1_EscribirRegistros(DIR_MCP23017, OLATA, REG, 2);
	I2C1_EscribirRegistros(DIR_MCP23017, IODIRA, REG, 2);
	I2C1_EscribirRegistros(DIR_MCP23017, GPPUA, REG, 2);
}
