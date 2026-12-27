/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include  "RCC_STM32F411_JIM.h"
#include  "stm32F411_jim.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
#define HSE_HZ  (80000000UL)
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
//PRUEBA DRIVER GPIO
void led_on(void);
void led_off(void);
#define LD3_PIN    13
#define LD3_PORT   GPIOD_JIM
static const GPIO_PinConfig_tjim cfg_ld3 = {
		.PinNumber = LD3_PIN,
		.Mode      = GPIO_MODE_OUTPUT_JIM,
		.Speed     = GPIO_SPEED_HIGH_JIM,
		.OType     = GPIO_OTYPE_PUSHPULL_JIM,
		.PuPd      = GPIO_NO_PULL_JIM,
		.AltFun    = 0
};

static const GPIO_PinConfig_tjim cfg_b1 = {
    .PinNumber = 0,
    .Mode      = GPIO_MODE_INPUT_JIM,
    .Speed     = GPIO_SPEED_MEDIUM_JIM,
    .OType     = GPIO_OTYPE_PUSHPULL_JIM,
    .PuPd      = GPIO_NO_PULL_JIM,
    .AltFun    = 0
};

// retardo bloqueante para probar el reloj interno y externo
static void delay_ms_jim(uint32_t ms, uint32_t hclk_hz)
{
    /* Habilita el contador de ciclos DWT del Cortex-M4 */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CTRL        |= DWT_CTRL_CYCCNTENA_Msk;

    uint32_t ciclos_por_ms = hclk_hz / 1000u;

    for (uint32_t i = 0; i < ms; i++) {
        uint32_t start = DWT->CYCCNT;
        while ((DWT->CYCCNT - start) < ciclos_por_ms) { }
    }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  static RCC_Config_tjim cfg_hse = {
      .hse_hz  = HSE_HZ,
      .hpre    = RCC_HPRE_DIV1_JIM,   /* AHB  = 8 MHz */
      .ppre1   = RCC_PPRE_DIV2_JIM,   /* APB1 = 4 MHz */
      .ppre2   = RCC_PPRE_DIV1_JIM,   /* APB2 = 8 MHz */
      .latency = 0u,                  /* 0 wait states */
      .css     = 0u,
      .hsebyp  = 0u,
  };
  //RCC_ClockInitHSE_JIM(&cfg_hse);
  RCC_ClockInit_JIM(&cfg_hse);
  /*
    static RCC_Config_t4ee cfg_hsi = {
        .hpre    = RCC_HPRE_DIV1_4EE,   // AHB  = 16 MHz
        .ppre1   = RCC_PPRE_DIV2_4EE,   // APB1 = 8 MHz
        .ppre2   = RCC_PPRE_DIV1_4EE,   // APB2 = 16 MHz
        .latency = 0u,                  // 0 wait states
    };
    RCC_ClockInitHSI_4EE(&cfg_hsi);
  */
  //IMPLEMENTACION GPIO

  GPIO_ClockControl_JIM(LD3_PORT, GPIO_CLOCK_SET_JIM);  //// PRIMERO SIEMPRE SE CONFIGURA EL RELOJ DEL PERI
  GPIO_Init_JIM(LD3_PORT, &cfg_ld3);
  // Botón B1 (PA0)
  GPIO_ClockControl_JIM(GPIOA_JIM, GPIO_CLOCK_SET_JIM);
  GPIO_Init_JIM(GPIOA_JIM, &cfg_b1);
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	    //if (GPIO_ReadPin_4EE(GPIOA_4EE, &cfg_b1) == GPIO_PIN_SET_4EE)
	    //{
	        led_on();
	        //HAL_Delay(10);
	        //delay_ms_jim(500u, 8000000);
	        delay_ms_jim(10000u, HSE_HZ);
	    //}
	    //else
	    //{
	        led_off();
	        //HAL_Delay(10);
	        //delay_ms_jim(500u, 8000000);
	        delay_ms_jim(10000u, HSE_HZ);
	    //}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void led_on(void) {
	GPIO_WritePin_JIM(LD3_PORT, &cfg_ld3, GPIO_PIN_SET_JIM);
}

void led_off(void) {
	GPIO_WritePin_JIM(LD3_PORT, &cfg_ld3, GPIO_PIN_RESET_JIM);
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
