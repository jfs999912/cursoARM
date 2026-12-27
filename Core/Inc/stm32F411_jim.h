/*
 * stm32F411_jim.h
 *
 *  Created on: 12 dic 2026
 *      Author: Usuario
 */

#ifndef SRC_STM32F411_JIM_H_
#define SRC_STM32F411_JIM_H_

	#include<stdint.h>
	#define PERIPH_BASE_JIM 0x4000000UL
	#define AHB1_BASE_JIM  (PERIPH_BASE_JIM + 0x00200000UL)

	//Se define el systick
	#define SYSTICK_BASE_ADDR_JIM 0xE000E010UL
	// Dirección base del bus AHB1 y del periférico RCC para STM32F407
	#define RCC_BASE_JIM 0x40023800U

	#define GPIOA_BASE_JIM (AHB1_BASE_JIM)
	#define GPIOB_BASE_JIM (AHB1_BASE_JIM + 0x0400UL)
	#define GPIOC_BASE_JIM (AHB1_BASE_JIM + 0x0800UL)
	#define GPIOD_BASE_JIM (AHB1_BASE_JIM + 0x0C00UL)
	#define GPIOE_BASE_JIM (AHB1_BASE_JIM + 0x1000UL)
	//#define GPIOF_BASE_4EE (AHB1_BASE_4EE + 0x1400UL)
	//#define GPIOG_BASE_4EE (AHB1_BASE_4EE + 0x1800UL)
	#define GPIOH_BASE_JIM (AHB1_BASE_JIM + 0x1C00UL)
	//#define GPIOI_BASE_4EE (AHB1_BASE_4EE + 0x2000UL)
	//#define GPIOJ_BASE_4EE (AHB1_BASE_4EE + 0x2400UL)
	//#define GPIOK_BASE_4EE (AHB1_BASE_4EE + 0x2800UL)

	//CONFIGURACION DEL MODO DE OPERATION

	#define GPIO_MODE_INPUT_JIM    0x00UL
	#define GPIO_MODE_OUTPUT_JIM   0x01UL
	#define GPIO_MODE_AF_JIM       0x02UL
	#define GPIO_MODE_ANALOG_JIM   0x03UL

	//TIPO DE SALIDA
	#define GPIO_OTYPE_PUSHPULL_JIM   0UL
	#define GPIO_OTYPE_OPENDRAIN_JIM  1UL

	// VALOCIDAD DE SALIDA
	#define GPIO_SPEED_LOW_JIM       0x00UL
	#define GPIO_SPEED_MEDIUM_JIM    0x01UL
	#define GPIO_SPEED_HIGH_JIM      0x02UL
	#define GPIO_SPEED_VERY_HIGH_JIM 0x03UL

	//CONFIGURACION DE PULL UP/ PULL DOWN
	#define GPIO_NO_PULL_JIM 0x00UL
	#define GPIO_PULL_UP_JIM   0x01UL
	#define GPIO_PULL_DOWN_JIM 0x02UL

	//CONFIGURACION SET PIN
	#define GPIO_PIN_SET_JIM   0x1UL
	#define GPIO_PIN_RESET_JIM 0x0UL

// VALOCIDAD DE SALIDA
	#define GPIO_CLOCK_SET_JIM      0x01UL
	#define GPIOA_CLOCK_BIT_JIM   	0
	#define GPIOB_CLOCK_BIT_JIM    	1
	#define GPIOC_CLOCK_BIT_JIM     2
	#define GPIOD_CLOCK_BIT_JIM 	3

	//RECORDAR QUE FALTA CONFIGURAR EL RCC

	// Estructura de los 4 registros de 32 bits del SysTick
	typedef struct {
		volatile uint32_t CTRL;  // Registro de Control y Estado
		volatile uint32_t LOAD;  // Registro de Recarga (valor inicial del contador)
		volatile uint32_t VAL;   // Registro del Valor Actual del contador
		volatile uint32_t CALIB; // Registro de Calibración (poco usado en bare-metal)
	} SysTick_RegDef_tjim;

	typedef struct{
	  volatile uint32_t MODER; 	//0x00
	  volatile uint32_t OTYPER; //0x04
	  volatile uint32_t OSPEEDR; //0x08
	  volatile uint32_t PUPDR; 	//0x0C
	  volatile uint32_t IDR;	//0x10
	  volatile uint32_t ODR; 	//0x14
	  volatile uint32_t BSRR;	//0x18
	  volatile uint32_t LCKR;	//0x1C
	  volatile uint32_t AFR[2];	//0x20 - 0x24
	}GPIO_RegDef_tjim;

	#define GPIOA_JIM ((GPIO_RegDef_tjim *) GPIOA_BASE_JIM)
	#define GPIOB_JIM ((GPIO_RegDef_tjim *) GPIOB_BASE_JIM)
	#define GPIOC_JIM ((GPIO_RegDef_tjim *) GPIOC_BASE_JIM)
	#define GPIOD_JIM ((GPIO_RegDef_tjim *) GPIOD_BASE_JIM)
	#define GPIOE_JIM ((GPIO_RegDef_tjim *) GPIOE_BASE_JIM)
	#define GPIOH_JIM ((GPIO_RegDef_tjim *) GPIOH_BASE_JIM)

	// Macro para acceder a los registros fácilmente
	#define SYSTICK_JIM  ((SysTick_RegDef_tjim *) SYSTICK_BASE_ADDR_JIM)

	#define RCC_JIM ((RCC_RegDef_tjim *) RCC_BASE_JIM)

	typedef struct{
		uint8_t PinNumber;
		uint8_t Mode;
		uint8_t Speed;
		uint8_t OType;
		uint8_t PuPd;
		uint8_t AltFun;
	}GPIO_PinConfig_tjim;

	typedef struct{
		volatile uint32_t CR;
		volatile uint32_t PLLCFGR;
		volatile uint32_t CFGR;
		volatile uint32_t CIR;
		volatile uint32_t AHB1RSTR;
		volatile uint32_t AHB2RSTR;
		volatile uint32_t AHB3RSTR;
		volatile uint32_t RESERVED1;
		volatile uint32_t APB1RSTR;
		volatile uint32_t APB2RSTR;
		volatile uint32_t RESERVED2[2];
		volatile uint32_t AHB1ENR;
	}RCC_RegDef_tjim;

	void GPIO_Init_JIM(GPIO_RegDef_tjim *pGPIOx, const GPIO_PinConfig_tjim *pPinConfig);
	uint8_t GPIO_ReadPin_JIM(GPIO_RegDef_tjim *pGPIOx, const GPIO_PinConfig_tjim *pPinConfig);
	void GPIO_WritePin_JIM(GPIO_RegDef_tjim *pGPIOx, const GPIO_PinConfig_tjim *pPinConfig, uint8_t PinState);
	void GPIO_ClockControl_JIM(GPIO_RegDef_tjim *pGPIOx, uint8_t EnOrDis);
	// Asegúrate de que los tipos de datos coincidan con tus definiciones reales
	void SysTick_Init_JIM(uint32_t ticks);
	void Delay_ms_JIM(uint32_t delay);

#endif /* SRC_STM32F411_JIM_H_ */
