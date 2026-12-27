/*
*   GPIO_Reg_felipe.c
*
*   Created on: 3 ago 2026
*      Author: FELIPE
*/
// --- stm32f407_felipe.c ---
#include "stm32f411_jim.h"
#include  "RCC_STM32F411_JIM.h"
//#include "RCC_4EE.h"
// Variable global que incrementaremos cada milisegundo
volatile uint32_t g_Tick_JIM = 0;

// --- stm32f407_felipe.c ---

void SysTick_Handler(void) {
    // Aumentamos en 1 el contador de milisegundos globales
    g_Tick_JIM++;
}

void Delay_ms_JIM(uint32_t delay_ms) {
    // Guardamos la marca de tiempo en el momento en que se llama a la función
    uint32_t start_time = g_Tick_JIM;

    // Esperamos bloqueando la ejecución.
    // La resta maneja de forma segura el desbordamiento (overflow) de la variable de 32 bits.
    while ((g_Tick_JIM - start_time) < delay_ms) {
        // El procesador se queda aquí dando vueltas

        // mientras la interrupción actualiza g_Tick_4EE en el fondo
    }
}


void SysTick_Init_JIM(uint32_t system_clock_hz) {
    // 1. Apagar el SysTick antes de realizar configuraciones
    SYSTICK_JIM->CTRL = 0;

    // 2. Cargar el valor necesario para que el contador tarde 1 ms
    SYSTICK_JIM->LOAD = (system_clock_hz / 1000) - 1;

    // 3. Reiniciar el contador actual a cero (se limpia escribiendo cualquier valor)
    SYSTICK_JIM->VAL = 0;

    // 4. Encender el SysTick y sus interrupciones
    // Bit 2 (CLKSOURCE): Usa el reloj del procesador
    // Bit 1 (TICKINT):   Habilita la interrupción al llegar a cero
    // Bit 0 (ENABLE):    Arranca el contador
    SYSTICK_JIM->CTRL = (1 << 2) | (1 << 1) | (1 << 0);
}



void GPIO_Init_JIM(GPIO_RegDef_tjim *pGPIOx, const GPIO_PinConfig_tjim *pPinConfig){
    uint32_t temp = 0;
    //1.-CONFIGURAR EL MODER
    temp = (uint32_t)(pPinConfig->Mode << (2 * pPinConfig->PinNumber));
    pGPIOx->MODER &= ~(0x03 << (2 * pPinConfig->PinNumber)); //LIMPIAMOS LOS BITS QUE SE VAN A USAR
    pGPIOx->MODER |= temp;
    //2.-VELOCIDAD
    temp = (uint32_t)(pPinConfig->Speed << (2 * pPinConfig->PinNumber));
    pGPIOx->OSPEEDR &= ~(0x03 << (2 * pPinConfig->PinNumber));
    pGPIOx->OSPEEDR  |= temp;
    //3.-CONFIGURAR RESISTENCIAS PULL
    temp = (uint32_t)(pPinConfig->PuPd << (2 * pPinConfig->PinNumber));
    pGPIOx->PUPDR &= ~(0x03 << (2 * pPinConfig->PinNumber));
    pGPIOx->PUPDR |= temp;
    //4.-CONGIGURAR EL TIPO
    temp = (uint32_t)(pPinConfig->OType << pPinConfig->PinNumber);
    pGPIOx->OTYPER &= ~(0x01 << pPinConfig->PinNumber);
    pGPIOx->OTYPER |= temp;
    //5-FUNCIONES ALTERNATIVAS
    if(pPinConfig->Mode == GPIO_MODE_AF_JIM) {
        uint8_t regIndex =  pPinConfig->PinNumber / 8;
        uint8_t bitShift = (pPinConfig->PinNumber % 8)*4;
        pGPIOx->AFR[regIndex] &= ~(0xF << bitShift);
        pGPIOx->AFR[regIndex] |= (uint32_t)(pPinConfig->AltFun << bitShift);
    }
}
    uint8_t GPIO_ReadPin_JIM(GPIO_RegDef_tjim *pGPIOx, const GPIO_PinConfig_tjim *pPinConfig){
        return (uint8_t)((pGPIOx->IDR >> pPinConfig->PinNumber) & 0x01U);
    }

    void GPIO_Toggle_JIM(GPIO_RegDef_tjim *pGPIOx, uint32_t pin)
    {
   // 	port->DDR ^= (1U << pin); //toggle al pin
    }

    void GPIO_WritePin_JIM(GPIO_RegDef_tjim *pGPIOx, const GPIO_PinConfig_tjim *pPinConfig, uint8_t PinState){
        if(PinState == GPIO_PIN_SET_JIM){
            pGPIOx->BSRR = (0x01 << pPinConfig->PinNumber);
        }else{
            pGPIOx->BSRR = (0x01 << (pPinConfig->PinNumber + 16));
        }
    }




void GPIO_ClockControl_JIM(GPIO_RegDef_tjim *pGPIOx, uint8_t EnOrDis){
    if(EnOrDis == 1){
         if(pGPIOx == GPIOA_JIM){RCC_JIM->AHB1ENR |= (0x01 << 0); }
            else if(pGPIOx == GPIOB_JIM) {RCC_JIM->AHB1ENR |= (0x01 << 1); }
            else if(pGPIOx == GPIOC_JIM) {RCC_JIM->AHB1ENR |= (0x01 << 2); }
            else if(pGPIOx == GPIOD_JIM) {RCC_JIM->AHB1ENR |= (0x01 << 3); }
    }
    else{
        if(pGPIOx == GPIOA_JIM) {RCC_JIM->AHB1ENR &= ~(0x01 << 0 ); }
        else if(pGPIOx == GPIOB_JIM) {RCC_JIM->AHB1ENR &= ~(0x01 << 1); }
        else if(pGPIOx == GPIOC_JIM) {RCC_JIM->AHB1ENR &= ~(0x01 << 2); }
        else if(pGPIOx == GPIOD_JIM) {RCC_JIM->AHB1ENR &= ~(0x01 << 3); }
    }

}

void GPIO_ClockControl2_JIM(GPIO_RegDef_tjim *pGPIOx, uint8_t EnOrDis){
    if(EnOrDis == 1){
         if(pGPIOx == GPIOA_JIM){
        	 RCC_JIM->AHB1ENR |= (0x01 << 0);
         }
         else if(pGPIOx == GPIOB_JIM) {
        	 RCC_JIM->AHB1ENR |= (0x01 << 1);
         }
         else if(pGPIOx == GPIOC_JIM) {
        	 RCC_JIM->AHB1ENR |= (0x01 << 2);
         }
         else if(pGPIOx == GPIOD_JIM) {
        	 RCC_JIM->AHB1ENR |= (0x01 << 3);
         }
    }
    else{
        if(pGPIOx == GPIOA_JIM) {
        	RCC_JIM->AHB1ENR &= ~(0x01 << 0 );
        }
        else if(pGPIOx == GPIOB_JIM) {
        	RCC_JIM->AHB1ENR &= ~(0x01 << 1);
        }
        else if(pGPIOx == GPIOC_JIM) {
        	RCC_JIM->AHB1ENR &= ~(0x01 << 2);
        }
        else if(pGPIOx == GPIOD_JIM) {
        	RCC_JIM->AHB1ENR &= ~(0x01 << 3);
        }
    }

}
