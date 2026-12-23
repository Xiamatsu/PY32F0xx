/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 Puya Semiconductor Co.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by Puya under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2016 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "py32f0xx.h"
#include "coremark.h"


/* Private define ------------------------------------------------------------*/
#define SYSTICK_1MS ((uint32_t)1000)
#define SYSTICK_COUNTER_DIASBLE ((uint32_t)0xFFFFFFFE)
#define SYSTICK_COUNTER_ENABLE ((uint32_t)0x00000001)
#define SYSTICK_COUNTER_CLEAR ((uint32_t)0x00000000)
#define COREMARK_USART_BAUDRATE ((uint32_t)115200)

/* Private variables ---------------------------------------------------------*/


/* Private user code ---------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
static void APP_SystemClockConfig(uint32_t);
static void APP_USART_Config(void);
void SysTick_Init(uint32_t);
void SysTick_Stop_time(void);

/**
 *  iCache_CoreMark
 */


extern int CoreMark(void);

/**
  * @brief  Main program.
  * @param  None
  * @retval int
  */
int main(void)
{
  /* Configure Systemclock  12,24,48 and  overclocked 52 and 56  MHz */
  /* 52 and 56 MHz  only trimmed this my chip */
  APP_SystemClockConfig(48);
  /* Initialize USART(for printf use) */
  APP_USART_Config();

  ee_printf("** CoreMark Test Start\r\n");

  CoreMark();

  ee_printf("** CoreMark Test Stop\r\n");
}

/**
  * @brief  Configure Systemclock
  * @param  None
  * @retval None
  */

static void APP_SystemClockConfig(uint32_t freq) {

if ( freq < 48 ) {
  // WS=0 for 24 MHz and low
  FLASH->ACR &= ~FLASH_ACR_LATENCY_Msk;

  if ( freq == 24 ) {
      /*Set the HSI clock to 24MHz by default*/
      RCC->ICSCR = (RCC->ICSCR & 0xFFFF0000) | ((*(uint32_t *)(0x1FFF0100)) & 0xFFFF);
  } else if ( freq == 12 ) {
      /*Set the HSI clock to 24MHz by default*/
      RCC->ICSCR = (RCC->ICSCR & 0xFFFF0000) | ((*(uint32_t *)(0x1FFF0100)) & 0xFFFF);
      /* Set divider: SYSCLK = HSI/2 */
      RCC->CR = (RCC->CR & ~RCC_CR_HSIDIV_Msk) | (1 << RCC_CR_HSIDIV_Pos);  
  } else if ( freq == 6 ) {
      /*Set the HSI clock to 24MHz by default*/
      RCC->ICSCR = (RCC->ICSCR & 0xFFFF0000) | ((*(uint32_t *)(0x1FFF0100)) & 0xFFFF);
      /* Set divider: SYSCLK = HSI/4 */
      RCC->CR = (RCC->CR & ~RCC_CR_HSIDIV_Msk) | (2 << RCC_CR_HSIDIV_Pos);  
  }    	
	
} else {
  // WS=1 for 48 MHz and high
  FLASH->ACR |= FLASH_ACR_LATENCY;  
  if ( freq == 48 ) {
      /*Set the HSI clock to 48MHz by default*/
      RCC->ICSCR = (RCC->ICSCR & 0xFFFF0000) | ((*(uint32_t *)(0x1FFF0104)) & 0xFFFF);
  } else if ( freq == 52 ) {
      //  52 MHz
      RCC->ICSCR = (RCC->ICSCR & 0xFFFF0000) | 0xBC69;
  } else if ( freq == 56 ) {  	  
      //  56 MHz
      RCC->ICSCR = (RCC->ICSCR & 0xFFFF0000) | 0xBCBD;
  } 	  
}	
    
  SystemCoreClock = freq * 1000000;
}

static void APP_USART_Config(void) {
    // 1. Включение тактирования периферии

    // GPIOA Clock enable
    RCC->IOPENR |= RCC_IOPENR_GPIOAEN;

    RCC->APBENR2 |= RCC_APBENR2_USART1EN; // Включаем тактирование USART1

	
    // 2. Настройка GPIO выводов
    // Сбрасываем настройки режима для PA6 и PA4  (TX/RX)
    GPIOA->MODER &= ~(GPIO_MODER_MODE6_Msk | GPIO_MODER_MODE4_Msk);
    // Устанавливаем альтернативную функцию для PA6 и PA4
    GPIOA->MODER |= (0x02 << GPIO_MODER_MODE6_Pos) | (0x02 << GPIO_MODER_MODE4_Pos);
    // Настраиваем тип альтернативной функции (AF1 для USART1 на PY32F002B)
    GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL6_Msk | GPIO_AFRL_AFSEL4_Msk);
    GPIOA->AFR[0] |= (0x01 << GPIO_AFRL_AFSEL6_Pos) | (0x01 << GPIO_AFRL_AFSEL4_Pos);

    // 3. Настройка параметров UART
    // Сбрасываем регистры USART2 в исходное состояние
    USART1->CR1 = 0;
    USART1->CR2 = 0;
    USART1->CR3 = 0;

    // Устанавливаем скорость передачи (бод)
    // Формула: BRR = PCLK1 / baudrate
    // 115200 бод
    USART1->BRR = SystemCoreClock/115200; 

    // Включаем передатчик, 8 бит данных, 1 стоп-бит, без контроля четности
    USART1->CR1 |= USART_CR1_RE | USART_CR1_TE;

    // 4. Включение UART
    USART1->CR1 |= USART_CR1_UE;
}


/**
 * @brief  SysTick Init.
 * @param  NUM   Interrupt Time(us)
 */
void SysTick_Init(uint32_t NUM)
{
    /* SystemCoreClock / NUM */
    if (SysTick_Config(SystemCoreClock / NUM))
    {
        while (1)
            ;
    }
}

/**
 * @brief  SysTick_Stop_time.
 */
void SysTick_Stop_time(void)
{
    SysTick->CTRL &= SYSTICK_COUNTER_DIASBLE;
    /* Clear the SysTick Counter */
    SysTick->VAL = SYSTICK_COUNTER_CLEAR;
}


/**
  * @brief  Error handling function
  * @param  None
  * @retval None
  */
void APP_ErrorHandler(void)
{
  /* Infinite loop */
  while (1);
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file：Pointer to the source file name
  * @param  line：assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* User can add His own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* Infinite loop */
  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
