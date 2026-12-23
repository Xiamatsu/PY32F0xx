/**
  ******************************************************************************
  * @file    py32f0xx_it.c
  * @author  MCU Application Team
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  */

#include "sysflash.h"

// Flash Sys Keys
#define  FLASH_SYSKEY1  ((unsigned int)0x62734051)
#define  FLASH_SYSKEY2  ((unsigned int)0x46CE57DF)

#define FLASH_SYSCR_PG_Pos                 (0U)
#define FLASH_SYSCR_PG_Msk                 (0x1UL << FLASH_SYSCR_PG_Pos)       /*!< 0x00000001 */
#define FLASH_SYSCR_PG                     FLASH_SYSCR_PG_Msk
#define FLASH_SYSCR_PER_Pos                (1U)
#define FLASH_SYSCR_PER_Msk                (0x1UL << FLASH_SYSCR_PER_Pos)      /*!< 0x00000002 */
#define FLASH_SYSCR_PER                    FLASH_SYSCR_PER_Msk

//#define FLASH_PARAM  ((volatile uint32_t *)0x1FFF0F1C)

#if (defined(PY32F002APRE) || defined(PY32F003PRE) || defined(PY32F030PRE))
#define  __F030__
#define  RCC_HSI_24M_CALIBRATE_ADDR  (0x1FFF0F10)
#define  FLASH_SYS_CR     (*(volatile uint32_t *)(0x4002239C))
#define  FLASH_SYS_KEYR   (*(volatile uint32_t *)(0x4002229C))
#define  FLASH_PARAM_BASE (0x1FFF0F1C) 
uint32_t (*FLASH_PARAM)[5] = (uint32_t (*)[5])FLASH_PARAM_BASE;	

#elif (defined(PY32F031PRE))
#define  __F031__
#define  RCC_HSI_24M_CALIBRATE_ADDR  (0x1FFF0F10)
#define  FLASH_SYS_CR     (*(volatile uint32_t *)(0x4002239C))
#define  FLASH_SYS_KEYR   (*(volatile uint32_t *)(0x4002229C))
#define  FLASH_PARAM_BASE (0x1FFF0F1C) 
uint32_t (*FLASH_PARAM)[5] = (uint32_t (*)[5])FLASH_PARAM_BASE;	

#elif (defined(PY32F040PRE) || defined(PY32F071PRE) ||defined(PY32F072PRE))
#define  __F040__
#define  RCC_HSI_24M_CALIBRATE_ADDR  (0x1FFF3220)
#define  FLASH_SYS_CR     (*(volatile uint32_t *)(0x400222BC))
#define  FLASH_SYS_KEYR   (*(volatile uint32_t *)(0x400222B8))
#define  FLASH_PARAM_BASE (0x1FFF3238) 
uint32_t (*FLASH_PARAM)[10] = (uint32_t (*)[10])FLASH_PARAM_BASE;	
#endif

void sfw_init_flash_param();
void sfw_unlock();
void sfw_lock();
void sfw_erase_page( uint32_t offset );
void sfw_read_page( uint32_t offset, uint8_t* dstbuf );
void sfw_write_page( uint8_t *srcbuf, uint32_t offset );
void sfw_write_page_over( uint8_t *srcbuf, uint32_t offset );

int  sfw_check( uint8_t* buf, uint32_t offset, uint32_t size );

static uint32_t saved_hsi;

void sfw_save_hsi() { 
    saved_hsi = (*(uint16_t*)(&(RCC->ICSCR))); 
}

void sfw_restore_hsi() { 
    (*(uint16_t*)(&(RCC->ICSCR))) = saved_hsi; 
	while ( (RCC->CR & RCC_CR_HSIRDY) == 0 );
}

void sfw_set_hsi24() {
	(*(uint16_t*)(&(RCC->ICSCR))) = (*(uint16_t*)(RCC_HSI_24M_CALIBRATE_ADDR));
	while ( (RCC->CR & RCC_CR_HSIRDY) == 0 );
}
  

void sfw_init_flash_param() {
    uint32_t f;

	f = (RCC->ICSCR & RCC_ICSCR_HSI_FS_Msk) >> RCC_ICSCR_HSI_FS_Pos;	

	FLASH->TS0  = (FLASH_PARAM[f][0] >>  0) & 0x000000FF;
	FLASH->TS3  = (FLASH_PARAM[f][0] >>  8) & 0x000000FF;
	FLASH->TS1  = (FLASH_PARAM[f][0] >> 16) & 0x000001FF;
#if defined(__F030__) || defined(__F031__)
    FLASH->TS2P = (FLASH_PARAM[f][1] >>  0) & 0x000000FF;
    FLASH->TPS3 = (FLASH_PARAM[f][1] >> 16) & 0x000007FF;
    FLASH->PERTPE  = (FLASH_PARAM[f][2] >>  0) & 0x0001FFFF;
    FLASH->SMERTPE = (FLASH_PARAM[f][3] >>  0) & 0x0001FFFF;
    FLASH->PRGTPE  = (FLASH_PARAM[f][4] >>  0) & 0x0000FFFF;
    FLASH->PRETPE  = (FLASH_PARAM[f][4] >> 16) & 0x0000FFFF;
#elif  defined(__F040__)	
    FLASH->TS2P = (FLASH_PARAM[f][2] >>  0) & 0x000000FF;
    FLASH->TPS3 = (FLASH_PARAM[f][2] >> 16) & 0x000007FF;
    FLASH->PERTPE  = (FLASH_PARAM[f][4] >>  0) & 0x0001FFFF;
    FLASH->SMERTPE = (FLASH_PARAM[f][6] >>  0) & 0x0001FFFF;
    FLASH->PRGTPE  = (FLASH_PARAM[f][8] >>  0) & 0x0000FFFF;
    FLASH->PRETPE  = (FLASH_PARAM[f][8] >> 16) & 0x0000FFFF;
#endif

}	

void sfw_flash_unlock() {
  FLASH->KEYR = FLASH_KEY1;                             // Unlock Flash
  FLASH->KEYR = FLASH_KEY2;
  FLASH->OPTKEYR = FLASH_OPTKEY1;                       // Unlock Option Bytes
  FLASH->OPTKEYR = FLASH_OPTKEY2;

  FLASH_SYS_KEYR = FLASH_SYSKEY1;                       // Unlock System Flash
  FLASH_SYS_KEYR = FLASH_SYSKEY2;
}	

void sfw_flash_lock() {
  FLASH->CR |= FLASH_CR_LOCK;                          // Lock Flash
  FLASH->CR |= FLASH_CR_OPTLOCK;                       // Lock Option Bytes
}	

uint32_t swf_compare_buf(uint8_t* srcbuf, uint32_t offset, uint32_t size) {
    int i = 0;	

    uint32_t (*sfbuf) = (uint32_t (*))(FLASH_SYS_BASE + offset);	

	while ( size ) {
		if ( sfbuf[i] != ((uint32_t*)srcbuf)[i] ) break;
		size -= 4; 
		i += 1;
	}
    return size;
}	

void sfw_erase_page(uint32_t offset) {

    uint32_t (*sfbuf) = (uint32_t (*))(FLASH_SYS_BASE + offset);	

	
    FLASH->SR |= FLASH_SR_EOP;
    FLASH_SYS_CR |= FLASH_SYSCR_PER;
	FLASH->CR |= FLASH_CR_EOPIE;
	
	//*((uint32_t*)dst) = 0xFF;  
	sfbuf[0] = 0xFF;
	__asm("DSB");
	
	while (FLASH->SR & FLASH_SR_BSY) {
		IWDG->KR = 0xAAAA;
	}	

    FLASH_SYS_CR &= ~FLASH_SYSCR_PER;
	FLASH->CR &= ~FLASH_CR_EOPIE;
	
}	

/*
    Writing on one page.
*/
void sfw_write_page(uint8_t* srcbuf, uint32_t offset) {

    uint32_t (*sfbuf) = (uint32_t (*))(FLASH_SYS_BASE + offset);	
	uint32_t nw = FLASH_SYS_PAGESIZE / sizeof(uint32_t);

	FLASH->SR |= FLASH_SR_EOP;
    FLASH_SYS_CR |= FLASH_SYSCR_PER;
	FLASH->CR |= FLASH_CR_EOPIE;
	
	//*((uint32_t*)dst) = 0xFF;  // ???
	sfbuf[0] = 0xFF;
	__asm("DSB");
	
    FLASH_SYS_CR &= ~FLASH_SYSCR_PER;
	FLASH->CR &= ~FLASH_CR_EOPIE;

	FLASH_SYS_CR |= FLASH_SYSCR_PG;
	FLASH->CR |= FLASH_CR_EOPIE;
	
	for (uint8_t i = 0; i < nw; i++) {
		sfbuf[i] = ((uint32_t*)srcbuf)[i];
		if ( i == (nw-2) ) {
			FLASH->CR |= FLASH_CR_PGSTRT;
		} 		
	}	
	__asm("DSB");
	
	while (FLASH->SR & FLASH_SR_BSY) {
		IWDG->KR = 0xAAAA;
	}	
	
	FLASH_SYS_CR &= ~FLASH_SYSCR_PG;
	FLASH->CR &= ~FLASH_CR_EOPIE;
}	

/*
    Writing on the page over the current one without erasing.
*/
void sfw_write_page_over(uint8_t* srcbuf, uint32_t offset) {

	uint32_t nw = FLASH_SYS_PAGESIZE / sizeof(uint32_t);
    uint32_t (*sfbuf) = (uint32_t (*))(FLASH_SYS_BASE + offset);	
	
	FLASH->SR |= FLASH_SR_EOP;

	FLASH_SYS_CR |= FLASH_SYSCR_PG;
	FLASH->CR |= FLASH_CR_EOPIE;
	
	for (uint8_t i = 0; i < nw; i++) {
		sfbuf[i] = ((uint32_t*)srcbuf)[i];
		if ( i == (nw-2) ) {
			FLASH->CR |= FLASH_CR_PGSTRT;
		} 		
	}	
	__asm("DSB");
	
	while (FLASH->SR & FLASH_SR_BSY) {
		IWDG->KR = 0xAAAA;
	}	
	
	FLASH_SYS_CR &= ~FLASH_SYSCR_PG;
	FLASH->CR &= ~FLASH_CR_EOPIE;
}	

int sfw_check(uint8_t *buf, uint32_t offset, uint32_t size) {

	if ( (offset % FLASH_SYS_PAGESIZE) != 0 ) 
		return SF_OFFSET_NOT_ALIGN;

	if ( (size % FLASH_SYS_PAGESIZE) != 0 ) 
		return SF_SIZE_NOT_ALIGN;
	
	if ( offset  >=  FLASH_SYS_SIZE ) 
		return SF_OFFSET_OUT_OF_RANGE;
    
	if ( size > (FLASH_SYS_SIZE - offset) )
		return SF_SIZE_OUT_OF_RANGE;

	/* check align sizeof(uint32_t) - 4 bytes */
	if ( ( ((uint32_t)buf) % sizeof(uint32_t) ) != 0 ) 
		return SF_RAM_ADDRESS_NOT_ALIGN;
	
	return SF_OK;
}	


/*
	Erasing on one page.
*/
int SysFLASH_Erase(uint32_t offset, uint32_t size) {

    //uint32_t (*sfbuf) = (uint32_t (*))(FLASH_SYS_BASE + offset);	

    uint32_t k;
	
	k = sfw_check( 0, offset, size );
	
	if ( k != 0 ) return k;
	
	sfw_save_hsi();
	sfw_set_hsi24();
	sfw_flash_unlock();
	sfw_init_flash_param();
    
	while ( size ) {
		
		sfw_erase_page( offset + k );

		size -= FLASH_SYS_PAGESIZE;	
        k += FLASH_SYS_PAGESIZE;
	}	

	sfw_flash_lock();
	sfw_restore_hsi();
	return SF_OK;
}	

int SysFLASH_Write(uint8_t* srcbuf, uint32_t offset, uint32_t size ) {
    uint32_t k;

	k = sfw_check( srcbuf, offset, size );
	if ( k != 0 ) return k;

	if ( swf_compare_buf( srcbuf, offset, size ) == 0 ) 
		return SF_DATA_IDENTICAL;
	
	sfw_save_hsi();
	sfw_set_hsi24();
	sfw_flash_unlock();
	sfw_init_flash_param();
	
    while ( size ) {

		sfw_write_page( srcbuf + k, offset + k );
        
        k += FLASH_SYS_PAGESIZE;
        size -= FLASH_SYS_PAGESIZE;	
		IWDG->KR = 0xAAAA;                  // Reload IWDG
    } 
	sfw_flash_lock();
	sfw_restore_hsi();

	return SF_OK;
}	

int SysFLASH_WriteOver(uint8_t* srcbuf, uint32_t offset, uint32_t size ) {
    uint32_t k;

	k = sfw_check( srcbuf, offset, size );
	if ( k != 0 ) return k;

	if ( swf_compare_buf( srcbuf, offset, size ) == 0 ) 
		return SF_DATA_IDENTICAL;
	
	sfw_save_hsi();
	sfw_set_hsi24();
	sfw_flash_unlock();
	sfw_init_flash_param();
	
    while ( size ) {

		sfw_write_page_over( srcbuf + k, offset + k );
        
        k += FLASH_SYS_PAGESIZE;
        size -= FLASH_SYS_PAGESIZE;	
		IWDG->KR = 0xAAAA;                  // Reload IWDG
    } 
	sfw_flash_lock();
	sfw_restore_hsi();

	return SF_OK;
}	

int SysFLASH_Read(uint32_t offset, uint32_t size, uint8_t* dstbuf ) {
    uint32_t k;

    uint32_t (*sfbuf) = (uint32_t (*))(FLASH_SYS_BASE + offset);	
	k = sfw_check( dstbuf, offset, size );
	if ( k != 0 ) return k;

    while ( size ) {
		((uint32_t*)dstbuf)[k] = sfbuf[k];
        size -= sizeof(uint32_t);	
        k += 1;
    } 
	return SF_OK;
}
