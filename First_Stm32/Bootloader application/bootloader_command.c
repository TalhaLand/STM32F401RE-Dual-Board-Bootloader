#include "bootloader_command.h"


HAL_StatusTypeDef Bootloader_Uygulama_Alanini_Sil(void)
{
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t SectorError = 0;
    HAL_StatusTypeDef durum;

    EraseInitStruct.TypeErase     = FLASH_TYPEERASE_SECTORS;
    EraseInitStruct.VoltageRange  = FLASH_VOLTAGE_RANGE_3;
    EraseInitStruct.Sector        = FLASH_SECTOR_4;
    EraseInitStruct.NbSectors     = 1;

    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |
                           FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);


    HAL_FLASH_Unlock();

    durum = HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError);

    HAL_FLASH_Lock();

    return durum;
}

void flash_yaz(uint32_t TypeProgram, uint32_t Address, uint8_t* Data)
{
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |  FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);

    HAL_FLASH_Unlock();

    for (int i = 0; i < 512; i += 4)
    {
        HAL_FLASH_Program(TypeProgram, Address + i, *(uint32_t *)(Data + i));

    }

    HAL_FLASH_Lock();
}


void flash_yaz2(uint32_t TypeProgram, uint32_t Address, uint8_t* Data)
{
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |  FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);
    uint32_t j = 0;
    HAL_FLASH_Unlock();

    for (int i = 512; i < 1024; i += 4)
    {
        HAL_FLASH_Program(TypeProgram, Address + j, *(uint32_t *)(Data + i));
        j+=4;

    }

    HAL_FLASH_Lock();
}


