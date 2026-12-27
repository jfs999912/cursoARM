/*
 * RCC_STM32F411_JIM.h
 *
 *  Created on: 13 dic 2026
 *      Author: Usuario
 */

#ifndef INC_RCC_STM32F411_JIM_H_
#define INC_RCC_STM32F411_JIM_H_

#include "stm32f411_jim.h"

//#define RCC_BASE_JIM		(AHB1_BASE_JIM + 0x3800UL)
#define FLASH_ACR_BASE_JIM	(AHB1_BASE_JIM + 0x3C00UL)



#define RCC_JIM 	  ((RCC_RegDef_tjim *) RCC_BASE_JIM)

//#define HSE_HZ  8000000UL   // Cambia a 25000000UL si tu placa usa cristal de 25 MHz

//PAGINA 103 Y 104
//DEFINICIONES DE CONFIGURACIONES DE LOS REGISTROS DEL RELOJ EN CR
//	#define RCC_CR_HSION_JIM     (1UL << 0)   // bit 0 : HIGH SPEED  INTERNAL CLOCK ENABLE
//	#define RCC_CR_HSIRDY_JIM    (1UL << 1)   // bit 1 : HIGH SPEED  INTERNAL READY --- nos avisa cuando el reloj interno ya esta listo y estable
	#define RCC_CR_HSEON_JIM     (1UL << 16)  // bit 16 — HSE ON -- para encender el reloj externo
	#define RCC_CR_HSERDY_JIM    (1UL << 17)  // bit 17 — HSE ready (HW)  -- nos avisa cuando el reloj externo esta listo tenemos que esperar a que este listo para iniciar cualquier configuracion o ejecucion de codigo
	#define RCC_CR_HSEBYP_JIM    (1UL << 18)  // bit 18 — HSE BYPASS EXTERNAL CLOCK -- este nos sirve para hacerle bypass al HSE y utilizar una señal cuadrada limpia como entrada de reloj
	#define RCC_CR_CSSON_JIM     (1UL << 19)  // bit 19 : SISTEMA DE SEGURIDAD DEL RELOJ CSS
	#define RCC_CR_PLLON_JIM     (1UL << 24)  // bit 24 : PLL ENABLE   -- habilitar el pll
	#define RCC_CR_PLLRDY_JIM    (1UL << 25)  // Bit 25 : PLL LOCKED OR UNLOCKED -- bandera que nos dice que el pll esta encendido y estable -- listo

// PAGINA 105
	#define RCC_PLLCFGR_PLLM_MASK_JIM (0x0000003FUL)    // ENMASCARAMIENTO PARAMETRO M
	#define RCC_PLLCFGR_PLLN_MASK_JIM ( 0x1FFu ) 		// ENMASCARAMIENTO PARAMETRO P
	#define RCC_PLLCFGR_PLLN_POS_JIM  (6UL)             // POSICION ENMASCARAMIENTO
	#define RCC_PLLCFGR_PLLP_MASK_JIM (0x00030000UL)    // ENMASCARAMIENTO PLLP
	#define RCC_PLLCFGR_PLLP_POS_JIM  (16UL)
	#define RCC_PLLCFGR_PLLQ_MASK_JIM (0x0F000000UL)    // ENMASCARAMIENTO PLLKQ
	#define RCC_PLLCFGR_PLLQ_POS_JIM  (24UL)
	#define RCC_PLLCFGR_PLLSRC_HSE_JIM (1UL << 22)         /* bit 22 — 0=HSI, 1=HSE        */


// PAGINA 109
#define RCC_CFGR_SW_MASK_JIM (0X0000003UL)
// DEFINICIONES FUENTE DE RELOJx
#define RCC_CFGR_SW_HSI_JIM	(0X0UL) // 00: HSI oscillator selected as system clock
#define RCC_CFGR_SW_HSE_JIM	(1UL)	// 01: HSE oscillator selected as system clock
#define RCC_CFGR_SW_PLL_JIM	(2UL)	// 10: PLL selected as system clock
#define RCC_CFGR_SWS_MASK_JIM (0X000000CUL)
#define RCC_CFGR_SWS_HSI_JIM	(0X0UL << 2)
#define RCC_CFGR_SWS_HSE_JIM	(0X1UL << 2)
#define RCC_CFGR_SWS_PLL_JIM	(0X2UL << 2)
#define RCC_CFGR_HPRE_MASK_JIM	(0X00000F0UL)
#define RCC_CFGR_HPRE_POS_JIM	(4UL) /* bits 12:10 — APB1 prescaler */
#define RCC_CFGR_HPRE1_MASK_JIM	(0X00001C00UL)
#define RCC_CFGR_HPRE1_POS_JIM	(10UL)
#define RCC_CFGR_HPRE2_MASK_JIM (0X0000E000UL)
#define RCC_CFGR_HPRE2_POS_JIM	(13UL)

#define RCC_CFGR_PPRE1_MASK_JIM   (0x00001C00UL)      /* bits 12:10 — APB1 prescaler */
#define RCC_CFGR_PPRE1_POS_JIM    (10UL)
#define RCC_CFGR_PPRE2_MASK_JIM   (0x0000E000UL)
#define RCC_CFGR_PPRE2_POS_JIM    (13UL)

// PAGINA 59
#define FLASH_ACR_LATENCY_MASK_JIM (0x07UL)

typedef enum{
	RCC_PLLP_DIV2_JIM = 0,
	RCC_PLLP_DIV4_JIM = 1,
	RCC_PLLP_DIV6_JIM = 2,
	RCC_PLLP_DIV8_JIM = 3
}RCC_PLLP_tjim;

typedef enum{
	RCC_HPRE_DIV1_JIM 	= 0x0,
	RCC_HPRE_DIV2_JIM 	= 0x8,
	RCC_HPRE_DIV4_JIM 	= 0x9,
	RCC_HPRE_DIV8_JIM 	= 0xA,
	RCC_HPRE_DIV16_JIM 	= 0xB,
	RCC_HPRE_DIV64_JIM 	= 0xC,
	RCC_HPRE_DIV128_JIM = 0xD,
	RCC_HPRE_DIV256_JIM = 0xE,
	RCC_HPRE_DIV512_JIM = 0xF
}RCC_HPRE_tjim;

typedef enum{
	RCC_PPRE_DIV1_JIM  = 0x0,
	RCC_PPRE_DIV2_JIM  = 0x4,
	RCC_PPRE_DIV4_JIM  = 0x5,
	RCC_PPRE_DIV8_JIM  = 0x6,
	RCC_PPRE_DIV16_JIM = 0x7
} RCC_PPRE_tjim;

typedef struct{
	volatile uint32_t ACR; // PAGINA 66
	volatile uint32_t FLASH_KEYR;
	volatile uint32_t FLASH_OPTKEYR;
}FLASH_RegDef_tjim;



#define FLASH_JIM     ((FLASH_RegDef_tjim *) FLASH_ACR_BASE_JIM )

typedef struct {
	uint32_t        hse_hz; //HZ DE HSE
	uint32_t        pllm;	//M DIVISOR DE ENTTRADA  PAG 114
	uint32_t        plln;	//N MULTIPLICADOPR
	RCC_PLLP_tjim   pllp; 	//P DIVISOR
	uint32_t        pllq;   //Q DIVISOR
	RCC_HPRE_tjim   hpre; 	// AHB: SYSCLK / hpre (≤ 168 MHz)
	RCC_PPRE_tjim   ppre1;	//APB1: HCLK / ppre1 (≤ 42 MHz)
	RCC_PPRE_tjim   ppre2;	//APB2: HCLK / ppre2 (≤ 84 MHz)
	uint8_t         latency;//LATENCIA DE LA FLASH PAG 76
	uint8_t         css;   //1 = habilitar Clock Security System
	uint8_t         hsebyp; //1= HSE  clock externo directo
	uint8_t         reserved; // alineacion por los 3 uint8_t
} RCC_Config_tjim;

int RCC_ClockInit_JIM(const RCC_Config_tjim *cfg);

//int RCC_ClockInitHSI_JIM(const RCC_Config_tjim *cfg);
//int RCC_ClockInitHSE_JIM(const RCC_Config_tjim *cfg);


#endif /* INC_RCC_STM32F411_JIM_H_ */
