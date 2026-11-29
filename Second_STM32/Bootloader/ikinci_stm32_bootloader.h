#include "main.h"
#include "stdarg.h"
#include "string.h"
#include "stdio.h"

#define FLASH_SECTOR2_BASE_ADDRESS 0x08008000

#ifndef INC_IKINCI_STM32_BOOTLOADER_H_
#define INC_IKINCI_STM32_BOOTLOADER_H_

void printMessage(char *format, ... );

void bootloader_jump_to_user_applicaton();
HAL_StatusTypeDef Bootloader_Uygulama_Alanini_Sil(void);
void flash_update();
void flash_write_bilmem_ne();

void flash_ikinci_yaz(uint32_t TypeProgram, uint32_t Address, uint8_t* Data);

void flash_ikinci_yaz_2(uint32_t TypeProgram, uint32_t Address, uint8_t* Data);


#endif /* INC_IKINCI_STM32_BOOTLOADER_H_ */
