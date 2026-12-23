#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifndef __SYSFLASH_H
#define __SYSFLASH_H

/* Includes ------------------------------------------------------------------*/
#include "py32f0xx.h"

#define  FLASH_SYS_BASE  ((uint32_t)0x1FFF0000)
	
#if (defined(PY32F002APRE) || defined(PY32F003PRE) || defined(PY32F030PRE))
#define  FLASH_SYS_SIZE       ((uint32_t)0xD80)
#define  FLASH_SYS_PAGESIZE   128

#elif (defined(PY32F031PRE))
#define  FLASH_SYS_SIZE       ((uint32_t)0xD80)
#define  FLASH_SYS_PAGESIZE   128

#elif (defined(PY32F040PRE) || defined(PY32F071PRE) ||defined(PY32F072PRE))
#define  FLASH_SYS_SIZE       ((uint32_t)0x2F00)
#define  FLASH_SYS_PAGESIZE   256

#endif

/* defined return codes for Write */
#define		SF_OK						0
#define		SF_DATA_IDENTICAL 			1
#define     SF_RAM_ADDRESS_NOT_ALIGN	2
#define     SF_OFFSET_NOT_ALIGN			3
#define     SF_SIZE_NOT_ALIGN			4
#define 	SF_OFFSET_OUT_OF_RANGE		5
#define		SF_SIZE_OUT_OF_RANGE		6      


int SysFLASH_Erase( uint32_t offset, uint32_t size );
int SysFLASH_Read( uint32_t offset, uint32_t size, uint8_t* dstbuf );
int SysFLASH_Write( uint8_t* srcbuf, uint32_t offset, uint32_t size );
int SysFLASH_WriteOver( uint8_t* srcbuf, uint32_t offset, uint32_t size );

#endif /* __SYSFLASH_H */

#ifdef __cplusplus
}
#endif /* __cplusplus */
