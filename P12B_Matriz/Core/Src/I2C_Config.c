/*
 * I2C_Config.c
 *
 *  Created on: 11 may 2026
 *      Author: ignacio
 */
#include "stm32f4xx.h"
#include "I2C_Config.h"


void I2C1_Inicializar_Maestro(void){
	//SCL -> PB8 y SDA -> PB9
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    GPIOB->MODER &= ~(GPIO_MODER_MODE9 | GPIO_MODER_MODE8); // limpiar
    GPIOB->MODER |= (GPIO_MODER_MODE9_1 | GPIO_MODER_MODE8_1);   // AF

    GPIOB->OTYPER |= (GPIO_OTYPER_OT9 | GPIO_OTYPER_OT8); // Open-drain
    GPIOB->OSPEEDR |= (GPIO_OSPEEDR_OSPEED9 | GPIO_OSPEEDR_OSPEED8);  // High speed

    GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD9 | GPIO_PUPDR_PUPD8);
    GPIOB->PUPDR |=  (GPIO_PUPDR_PUPD9_0 | GPIO_PUPDR_PUPD8_0);   // Pull-up

    GPIOB->AFR[1] |= (4 << GPIO_AFRH_AFSEL9_Pos); // AF4 en AFRH (SDA)
    GPIOB->AFR[1] |= (4 << GPIO_AFRH_AFSEL8_Pos); // AF4 en AFRH (SCL)

	RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    //Reset del I2C
    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    //Indicar frecuencia del bus
    I2C1->CR2 |= 16;      // Frecuencia de APB1 (16[MHz])

    //Configurar velocidad de I2C
    I2C1->CCR &= ~I2C_CCR_FS; 	//Modo estándar (Sm)
    I2C1->CCR &= ~I2C_CCR_DUTY; //DUTY no interesa en modo Sm
    I2C1->CCR |= 80;      		// Sm -> f_SCL = 100 kHz
    I2C1->TRISE = 17;    		// Tiempo de subida
    I2C1->CR1 |= I2C_CR1_ACK; 	//Habilitar acknowledge

    //Habilitar I2C
    I2C1->CR1 |= I2C_CR1_PE;
}

void I2C1_Start(void){
	I2C1->CR1 |= I2C_CR1_START;
	while(!(I2C1->SR1 & I2C_SR1_SB));
}

void I2C1_Stop(void){
	I2C1->CR1 |= I2C_CR1_STOP;
}

void I2C1_EnviarDirR_W(uint8_t dir, uint8_t r_w){
	I2C1->DR = ((dir << 1) | r_w);
    while(!(I2C1->SR1 & I2C_SR1_ADDR));

    //Lecturas para limpiar ADDR
    (void)I2C1->SR1;
    (void)I2C1->SR2;
}

void I2C1_EscribirByte(uint8_t byte){
	while(!(I2C1->SR1 & I2C_SR1_TXE)); 	//Esperar a que DR esté vacío
	I2C1->DR = byte;					//Enviar el dato (byte)
	while(!(I2C1->SR1 & I2C_SR1_BTF));	//Esperar a completar envío
}

uint8_t I2C1_LeerByte_ACK(void){
	I2C1->CR1 |= I2C_CR1_ACK;			//Habilitar acknowledge
	while(!(I2C1->SR1 & I2C_SR1_RXNE)); //Esperar a que DR tenga el dato
	return I2C1->DR;
}

uint8_t I2C1_LeerByte_NACK(void){
	I2C1->CR1 &= ~I2C_CR1_ACK;			//Inhabilitar acknowledge
	while(!(I2C1->SR1 & I2C_SR1_RXNE)); //Esperar a que DR tenga el dato
	return I2C1->DR;
}

void I2C1_EscribirRegistro(uint8_t dir_disp, uint8_t reg, uint8_t dato){
	I2C1_Start();
	I2C1_EnviarDirR_W(dir_disp,W);
	I2C1_EscribirByte(reg);
	I2C1_EscribirByte(dato);
	I2C1_Stop();
}

uint8_t I2C1_LeerRegistro(uint8_t dir_disp, uint8_t reg)
{
    uint8_t dato;

    I2C1_Start();
    I2C1_EnviarDirR_W(dir_disp,W);
    I2C1_EscribirByte(reg);

    I2C1_Start();
    I2C1_EnviarDirR_W(dir_disp,R);
    dato = I2C1_LeerByte_NACK();

    I2C1_Stop();

    return dato;
}

void I2C1_EscribirRegistros(uint8_t dir_disp, uint8_t reg_ini, uint8_t *buffer, uint8_t nBytes){
	uint8_t i = 0;

	I2C1_Start();
	I2C1_EnviarDirR_W(dir_disp,W);
	I2C1_EscribirByte(reg_ini);

	for(i = 0; i < nBytes; i++){
		I2C1_EscribirByte(buffer[i]);
	}

	I2C1_Stop();
}
