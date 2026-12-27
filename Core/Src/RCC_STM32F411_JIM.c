/*
 * RCC_STM32F411_JIM.c
 *
 *  Created on: 25 dic 2026
 *      Author: Usuario
 */

#include "RCC_STM32F411_JIM.h"
#include "stm32f411_jim.h"

#define RCC_TIMEOUT_JIM  0x003FFFFFUL

//static int wait_bits_jim(const volatile uint32_t *reg,
//                         uint32_t mask, uint32_t expect, uint32_t timeout)
//{
//    while ((*reg & mask) != expect) {
//        if (timeout == 0u) { return 0; }
//        timeout--;
//    }
//    return 1;
//}

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define RCC_TIMEOUT_JIM  0x003FFFFFUL

/**
 * @brief Espera hasta que los bits indicados en `mask` coincidan con `expect`.
 *
 * @param reg     Puntero al registro de hardware (debe ser no nulo).
 * @param mask    Máscara de bits a evaluar.
 * @param expect  Valor esperado después de aplicar la máscara.
 * @param timeout Número máximo de iteraciones antes de abortar.
 * @return true si los bits alcanzaron el valor esperado, false si hubo timeout o puntero inválido.
 */
static bool wait_bits_jim(const volatile uint32_t *reg,
                          uint32_t mask,
                          uint32_t expect,
                          uint32_t timeout)
{
    if (reg == NULL) {
        return false;
    }

    /* Asegura que expect solo compare bits dentro de la máscara */
    const uint32_t target = expect & mask;

    while ((*reg & mask) != target) {
        if (timeout == 0u) {
            return false;
        }
        timeout--;
    }

    return true;
}

int RCC_ClockInit_JIM(const RCC_Config_tjim *cfg){
	//PAG 45 y 46
	FLASH_JIM->ACR = (FLASH_JIM->ACR &  ~FLASH_ACR_LATENCY_MASK_JIM) | (uint32_t) (cfg->latency & 0x7);
	// definimos la latencia wait states de la flash 0000 0111 Pag 45
	//PAG 103
	RCC_JIM->CR &= ~RCC_CR_PLLON_JIM;
	// apagamos el pll pag 103 0 = pll apagado
	//PAG 123
	//wait_bits_jim(&RCC_JIM->CR, RCC_CR_PLLRDY_JIM, 0u, RCC_TIMEOUT_JIM);
	if (!wait_bits_jim(&RCC_JIM->CR, RCC_CR_PLLRDY_JIM, 0u, RCC_TIMEOUT_JIM)) {
	    return -1; /* o tu código de error específico, ej. RCC_ERR_TIMEOUT */
	}
	// ESPERAMOS A QUE EL PLL ESTE APAGADO
	//PAGINA 105
	uint32_t pc = RCC_JIM->PLLCFGR;
	// RESPALDAMOS EL VALOR ACTUAL DEL REGISTRO
	//PAG 105
	pc &= ~(RCC_PLLCFGR_PLLM_MASK_JIM |
			RCC_PLLCFGR_PLLN_MASK_JIM << RCC_PLLCFGR_PLLN_POS_JIM|
		    RCC_PLLCFGR_PLLP_MASK_JIM |
			RCC_PLLCFGR_PLLSRC_HSE_JIM |
			RCC_PLLCFGR_PLLQ_MASK_JIM);
		// PARA INICIAR LAS OPERACIONES BIT A BIT DESDE UN ESTADO CONOCIDO
		// Se incluyo el borrado de  RCC_PLLCFGR_PLLSRC_HSE_JIM.
		// Si antes estaba en 1 (HSE) y después quieres configurar HSI (0),
		// el bit se quedaría en 1.
	//PAG 105
	pc |= (cfg->pllm & RCC_PLLCFGR_PLLM_MASK_JIM);
	// aqui colocamos el valor de la estructura de la configuracion en el registro con el enmascaramiento y el |
	//PAG 105
	pc |= ((cfg->plln & RCC_PLLCFGR_PLLN_MASK_JIM) << RCC_PLLCFGR_PLLN_POS_JIM );
	//definimos el parametro N del prescaler
	//PAG 105
	pc |=  ((uint32_t)cfg->pllp << RCC_PLLCFGR_PLLP_POS_JIM);
	// aqui definimos el parametro P
	//PAG 105
	pc |=  ((cfg->pllq & 0xFu)  << RCC_PLLCFGR_PLLQ_POS_JIM);
	//aqui definimos el parametro Q
	//PAG 125
	pc |=  RCC_PLLCFGR_PLLSRC_HSE_JIM;
	/* PLLSRC = 1 (HSE) — [C3] */
	//PAG 105
	RCC_JIM->PLLCFGR = pc;

	//PAG 103
	if (!(RCC_JIM->CR & RCC_CR_HSERDY_JIM)) {  // ESPERAMOS  QUE EL RELOJ EXTERNO NO ESTE LISTO PARA HABILITAR LO QUE ESTA DENTRO
		if (cfg->hsebyp) {
			//PAG 104
			 RCC_JIM->CR |= RCC_CR_HSEBYP_JIM;  // HABILITAMOS EL BYPASS
		}
		if (cfg->css) {
			//PAG 103
			RCC_JIM->CR |= RCC_CR_CSSON_JIM;    // HABILITAMOS EL CLOCK SECURITY SYSTEM QUE DETECTA SI UN OSCILADOR FALLA
		}
	}

	//PAG
	RCC_JIM->CR |=  RCC_CR_HSEON_JIM; // HABILITAMOS EL RELOJ HSE
	//PAG
	 wait_bits_jim(&RCC_JIM->CR, RCC_CR_HSERDY_JIM, RCC_CR_HSERDY_JIM,
		                           RCC_TIMEOUT_JIM);
	 //ESPERAMOS LA BANDERA QUE NOS DICE QUE ESTE LISTO EL RELOJ hse
	//PAG 103
	RCC_JIM->CR |= RCC_CR_PLLON_JIM;
	//se habilita el pll

	//PAG 103
	wait_bits_jim(&RCC_JIM->CR, RCC_CR_PLLRDY_JIM, RCC_CR_PLLRDY_JIM, RCC_TIMEOUT_JIM);
	// ESPERAMOS A QUE ESTE LISTO EL RELOJ PLLRDY

	//PAG 107
	RCC_JIM->CFGR  = (RCC_JIM->CFGR & ~(RCC_CFGR_HPRE_MASK_JIM |
	             RCC_CFGR_PPRE1_MASK_JIM | RCC_CFGR_PPRE2_MASK_JIM)) |  // borramos los bits para iniciar en un valor conocido las operaciones bit a bit
        		         ((uint32_t)cfg->hpre  << RCC_CFGR_HPRE_POS_JIM)  // se colocan los bits de la estructura de configuracion del  prescaler del AHB
                       | ((uint32_t)cfg->ppre1 << RCC_CFGR_PPRE1_POS_JIM) //se colocan los bits de la estructura de configuracion del  prescaler del APB1
                       | ((uint32_t)cfg->ppre2 << RCC_CFGR_PPRE2_POS_JIM);//se colocan los bits de la estructura de configuracion del  prescaler del APB1
	//  A = A & ~(C|D|E)
	// (A)|F|G|H

	//PAG 127
	RCC_JIM->CFGR = (RCC_JIM->CFGR & ~RCC_CFGR_SW_MASK_JIM) | RCC_CFGR_SW_PLL_JIM;
	// configuras el reloj principal PLL SE SELECCIONO

	 //PAG 107
	wait_bits_jim(&RCC_JIM->CFGR, RCC_CFGR_SWS_MASK_JIM,
			          RCC_CFGR_SWS_PLL_JIM, RCC_TIMEOUT_JIM);

	//PAG 107
	RCC_JIM->CFGR = (RCC_JIM->CFGR & ~(0x3u << 21)) | (0x3u << 21);
	// para debug: configuramos la salida del MCO como el PLL - prestar atencion a la precedencia de operaciones y a los corrimientos de registro: <<

	 //PAG 107
	wait_bits_jim(&RCC_JIM->CFGR, 0x3<<21,
				 0x3<<21, RCC_TIMEOUT_JIM);

	//PAG 107
	//RCC_JIM->CFGR = ((RCC_JIM->CFGR & ~(0x7<<24)| (0x7 << 24)));
	RCC_JIM->CFGR = (RCC_JIM->CFGR & ~(0x7UL << 24)) | (0x7UL << 24);
	// SE CONFIGURA EL PRESCALR A 5 DEL MCO prestar atencion a la precedencia de operaciones y a los corrimientos de registro: <<
	//PAG 105
	wait_bits_jim(&RCC_JIM->CFGR, 0x7<<24,
				 0x7<<24, RCC_TIMEOUT_JIM);
	return 0;
}

