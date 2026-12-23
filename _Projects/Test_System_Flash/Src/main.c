/**
  ******************************************************************************
  * @file    main.c
  * @author  MCU Application Team
  * @brief   Main program body
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "sysflash.h"

/**
  * @brief  Main program.
  * @param  None
  * @retval int
  */


static uint8_t buf_save[FLASH_SYS_PAGESIZE];
static uint8_t buf_new[FLASH_SYS_PAGESIZE];

int main(void)
{
  /* Init  new buffer */	
  for ( int i = 0; i < FLASH_SYS_PAGESIZE;  i++ ) { 
      buf_new[i] = 0xFF - i; 
  } 	
  
  /* Enable SYSCFG clock and PWR clock */
  RCC->APBENR1 |= RCC_APBENR1_PWREN;
  RCC->APBENR2 |= RCC_APBENR2_SYSCFGEN;

  /* Read page 0 into save buffer */
  SysFLASH_Read( 0, FLASH_SYS_PAGESIZE, buf_save );
  
  /* Write new buffer into page 0 */
  SysFLASH_Write( buf_new, 0, FLASH_SYS_PAGESIZE );

  /* reset bit 0  all data  */
  for ( int i = 0; i < FLASH_SYS_PAGESIZE;  i++ ) { 
      buf_new[i] &= ~1; 
  } 	

  /* Write OVER new buffer into page 0 */
  /* real reseting  bit 0 only from even bytes  */
  SysFLASH_WriteOver( buf_new, 0, FLASH_SYS_PAGESIZE );
  
  /* ReWrite save buffer into page 0 */
  SysFLASH_Write( buf_save, 0, FLASH_SYS_PAGESIZE );
  
  /* Read page 1 into save buffer */
  SysFLASH_Read( FLASH_SYS_PAGESIZE, FLASH_SYS_PAGESIZE, buf_save );
  
  /* Erase  page 1 */
  SysFLASH_Erase( FLASH_SYS_PAGESIZE, FLASH_SYS_PAGESIZE );

  /* ReWrite save buffer into page 1*/
  SysFLASH_Write( buf_save, FLASH_SYS_PAGESIZE, FLASH_SYS_PAGESIZE );

  /* Read page 4 into save buffer*/
  SysFLASH_Read( 0 + FLASH_SYS_PAGESIZE * 4, FLASH_SYS_PAGESIZE, buf_save );
  
  while(1);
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
