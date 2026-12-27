/*
 * EXTI_REG_4EE.h
 *
 *  Created on: 26 dic 2026
 *      Author: Usuario
 */

#ifndef INC_EXTI_REG_4EE_H_
#define INC_EXTI_REG_4EE_H_


#include <stdint.h>
#include "stm32f411_jim.h"

#define APB2_BASE_4EE   (PERIPH_BASE_4EE  + 0x0010000UL)
#define SYSCFG_BASE_4EE (APB2_BASE_4EE + 0x3800UL)
#define EXTI_BASE_4EE   (APB2_BASE_4EE + 0x3C00UL)
#define NVIC_BASE_4EE   0xE000E100UL

// CREAR REGISTRO SYSCFG
typedef struct{
  volatile uint32_t MEMRMP; // Remapeo
  volatile uint32_t PMC;
  volatile uint32_t EXTICR[4];
  volatile uint32_t RESERVED[2];
  volatile uint32_t CMPCR;
}SYSCFG_RegDef_t4ee;

//CREAR REGISTRO EXTI
typedef struct{
   volatile uint32_t IMR;
   volatile uint32_t EMR;
   volatile uint32_t RTSR;
   volatile uint32_t FTSR;
   volatile uint32_t SWIER;
   volatile uint32_t PR;
}EXTI_RegDef_t4ee;

//
typedef struct{
   uint8_t LineNumber;
   uint8_t TriggerEdge;
   uint8_t PortSource;
   uint8_t IRQNumber;
   uint8_t Priority;
}EXTI_Config_t4ee;

// REGISTRO NVIC ARM CORTEX-M
typedef struct{
   volatile uint32_t ISER[8];
   // INICIA 0xE000E100 TIENE 8 ELEMENTOS DE 32 BITS = 32 BYTES --> 0X20 0xE000E120
   volatile uint32_t RESERVED1[24];
   // 0x180 - 0x120(ISER termina aqui) = 	0x60 --> 96 dec  como son enteros de 32 bits se divide entre 4 y eso nos da 24
   volatile uint32_t ICER[8];
   volatile uint32_t RESERVED2[24];
   volatile uint32_t ISPR[8];
   volatile uint32_t RESERVED3[24];
   volatile uint32_t ICPR[8];
   volatile uint32_t RESERVED4[24];
   volatile uint32_t IABR[8];
   volatile uint32_t RESERVED5[56];
   volatile uint32_t IPR[240];
}NVIC_RegDef_t4ee;

#define SYSCFG_4EE ((SYSCFG_RegDef_t4ee *) SYSCFG_BASE_4EE)
#define EXTI_4EE   ((EXTI_RegDef_t4ee *) EXTI_BASE_4EE)
#define NVIC_4EE   ((NVIC_RegDef_t4ee *) NVIC_BASE_4EE)

//PAG 373 375
#define WWDG_IRQn_4EE        (0UL)   /* IRQ 0  */
#define PVD_IRQn_4EE         (1UL)   /* IRQ 1  (EXTI line 16) */
#define TAMP_STAMP_IRQn_4EE  (2UL)   /* IRQ 2  (EXTI lines 17/18) */
#define RTC_WKUP_IRQn_4EE    (3UL)   /* IRQ 3  (EXTI line 20) */
#define FLASH_IRQn_4EE       (4UL)   /* IRQ 4  */
#define RCC_IRQn_4EE         (5UL)   /* IRQ 5  */
#define EXTI0_IRQn_4EE       (6UL)   /* IRQ 6  ← línea EXTI0 (B1/PA0) [C11] */
#define EXTI1_IRQn_4EE       (7UL)
#define EXTI2_IRQn_4EE       (8UL)
#define EXTI3_IRQn_4EE       (9UL)
#define EXTI4_IRQn_4EE       (10UL)
#define EXTI9_5_IRQn_4EE     (23UL)  /* IRQ 23 — líneas 5..9 comparten */
#define EXTI15_10_IRQn_4EE   (24UL)  /* IRQ 24 — líneas 10..15 comparten */
#define NVIC_MAX_IRQ_4EE     (239UL) /* RM0090 Table 43: 240 IRQs */

// Seleccion de puertos de SYSCFG
#define EXTI_PORT_GPIOA_4EE 0x00
#define EXTI_PORT_GPIOB_4EE 0x01
#define EXTI_PORT_GPIOC_4EE 0x02
#define EXTI_PORT_GPIOD_4EE 0x03
#define EXTI_PORT_GPIOE_4EE 0x04
#define EXTI_PORT_GPIOF_4EE 0x05
#define EXTI_PORT_GPIOG_4EE 0x06

// MODOS DE DISPARO
#define EXTI_TRIGGER_RISING_4EE  0x01
#define EXTI_TRIGGER_FALLING_4EE 0x02
#define EXTI_TRIGGER_BOTH_4EE    0x03



void EXTI_Init_4EE(const EXTI_Config_t4ee *pEXTIConfig);
void SYSCONFIG_ClockControl_Enable_4EE();
void EXTI_ClearPending_4EE(uint8_t LineNumber);


#endif /* INC_EXTI_REG_4EE_H_ */
