/*
 * EXTI_Config.c
 *
 *  Created on: Oct 16, 2025
 *      Author: ignacio
 */

#include "stm32f4xx.h"
#include "EXTI_Config.h"

/************* Desarrollo de los prototipos de funciones ************/
void EXTIs_Config(void){
	//EXTI en A3, A2, A1, A0 (switches) y A5 (botón)
	RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
	SYSCFG->EXTICR[0] &= ~(SYSCFG_EXTICR1_EXTI3 | SYSCFG_EXTICR1_EXTI2 |
						   SYSCFG_EXTICR1_EXTI1 | SYSCFG_EXTICR1_EXTI0);
	SYSCFG->EXTICR[1] &= ~SYSCFG_EXTICR2_EXTI5;
	EXTI->IMR  |=  ( EXTI_IMR_MR3 |  EXTI_IMR_MR2  |  EXTI_IMR_MR1  |  EXTI_IMR_MR0 |
					 EXTI_IMR_MR5);
	EXTI->RTSR &= ~(EXTI_RTSR_TR3 | EXTI_RTSR_TR2  | EXTI_RTSR_TR1  | EXTI_RTSR_TR0
					| EXTI_RTSR_TR5);
	EXTI->FTSR &= ~(EXTI_FTSR_TR3 | EXTI_FTSR_TR2  | EXTI_FTSR_TR1  | EXTI_FTSR_TR0
					| EXTI_FTSR_TR5);
	EXTI->FTSR |=  (EXTI_FTSR_TR3 | EXTI_FTSR_TR2  | EXTI_FTSR_TR1  | EXTI_FTSR_TR0
					| EXTI_FTSR_TR5);
	EXTI->PR   &= ~(  EXTI_PR_PR3 |   EXTI_PR_PR2  |   EXTI_PR_PR1  |   EXTI_PR_PR0
					| EXTI_PR_PR5);

	NVIC_EnableIRQ(EXTI3_IRQn);
	NVIC_EnableIRQ(EXTI2_IRQn);
	NVIC_EnableIRQ(EXTI1_IRQn);
	NVIC_EnableIRQ(EXTI0_IRQn);
	NVIC_EnableIRQ(EXTI9_5_IRQn);
	NVIC_SetPriority(EXTI3_IRQn,1);
	NVIC_SetPriority(EXTI2_IRQn,1);
	NVIC_SetPriority(EXTI1_IRQn,1);
	NVIC_SetPriority(EXTI0_IRQn,1);
	NVIC_SetPriority(EXTI9_5_IRQn,1);
}
