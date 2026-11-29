#include "ikinci_stm32_bootloader.h"

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart6;
extern DMA_HandleTypeDef hdma_usart1_rx;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern DMA_HandleTypeDef hdma_usart6_rx;

uint8_t sayac = 0;
uint8_t veri_hata;
uint8_t rx_buffer[1024];

uint32_t gecici = 0;

void printMessage(char *format, ...)
{
	char comingMessage[100];

	va_list vaList;

	va_start(vaList , format);

	vsnprintf(comingMessage, sizeof(comingMessage), format, vaList);

	HAL_UART_Transmit(&huart2, (uint8_t*)comingMessage, strlen(comingMessage), 100);

	va_end(vaList);

}

void bootloader_jump_to_user_applicaton()
{

	void (*bootloader_application_reset_handler)(void);

	uint32_t mspValue = *(volatile uint32_t*)FLASH_SECTOR2_BASE_ADDRESS;
	printMessage("MSP VALUE = 0x%08lX\r\n",(unsigned long)mspValue);

	uint32_t resetValue =  *(volatile uint32_t*)(FLASH_SECTOR2_BASE_ADDRESS + 4U);

	printMessage("RESET VALUE = 0x%08lX\r\n", (unsigned long)resetValue);
	bootloader_application_reset_handler = (void*) resetValue;

	__set_MSP(mspValue);

	bootloader_application_reset_handler();

}


HAL_StatusTypeDef Bootloader_Uygulama_Alanini_Sil(void)
{
    FLASH_EraseInitTypeDef EraseInitStruct;
    uint32_t SectorError = 0;
    HAL_StatusTypeDef durum;

    EraseInitStruct.TypeErase     = FLASH_TYPEERASE_SECTORS;
    EraseInitStruct.VoltageRange  = FLASH_VOLTAGE_RANGE_3;
    EraseInitStruct.Sector        = FLASH_SECTOR_2;
    EraseInitStruct.NbSectors     = 2;

    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR | FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);


    HAL_FLASH_Unlock();

    durum = HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError);

    HAL_FLASH_Lock();

    return durum;
}
void flash_update()
{
	//uint8_t gelen_Veri;


	while(1)
	{

		if(veri_hata == 1)
		{
			HAL_FLASH_Lock();
			sayac = 0;
			gecici = 0;
			HAL_UART_DMAStop(&huart6);
			return;
		}

		if(sayac == 0)
		{
			gecici = 0;
			veri_hata = 0;
			sayac = 1;
		}


		if(sayac == 1)
		{

			HAL_StatusTypeDef durum = Bootloader_Uygulama_Alanini_Sil();

			if(durum == HAL_OK)
			{
				HAL_UART_Transmit(&huart2, (uint8_t*)"boot alan silindi \r\n", strlen("boot alan silindi \r\n"), 100);
				HAL_StatusTypeDef DMA_durum = HAL_UART_Receive_DMA(&huart6, rx_buffer, 1024);

				if(DMA_durum == HAL_OK)
				{

					HAL_UART_Transmit(&huart6, (uint8_t*)"a", 1, 100);

					HAL_UART_Transmit(&huart2, (uint8_t*)"dma calisiyor\r\n", strlen("dma calisiyor\r\n"), 100);

					sayac = 2;
				}
				else
				{
					HAL_UART_Transmit(&huart2, (uint8_t*)"dma calismiyor\r\n", strlen("dma calismiyor\r\n"), 100);
					return;

				}


			}
			else
			{
				HAL_UART_Transmit(&huart2, (uint8_t*)"bootloader silinmedi\r\n", strlen("bootloader silinmedi\r\n"), 100);
				return;
			}


		}



		if(sayac == 34 && veri_hata == 0)
		{
			HAL_UART_Transmit(&huart2, (uint8_t*)"user application geciliyor \r\n", strlen("user application geciliyor \r\n"), 100);
			bootloader_jump_to_user_applicaton();
		}



	}


}

void flash_ikinci_yaz(uint32_t TypeProgram, uint32_t Address, uint8_t* Data)
{
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |  FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);

	HAL_FLASH_Unlock();

 	 for (int i = 0; i < 512; i += 4)
 	 {
 		HAL_StatusTypeDef flash_durum = HAL_FLASH_Program(TypeProgram, Address + i, *(uint32_t *)(Data + i));

 		if(flash_durum != HAL_OK)
 		{
 			veri_hata = 1;
 			HAL_FLASH_Lock();
 			return;
 		}

 	 }

 	 HAL_FLASH_Lock();
}

void flash_ikinci_yaz_2(uint32_t TypeProgram, uint32_t Address, uint8_t* Data)
{
	__HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR |  FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);

	HAL_FLASH_Unlock();

 	 for (int i = 512; i < 1024; i += 4)
 	 {
 		HAL_StatusTypeDef flash_durum =  HAL_FLASH_Program(TypeProgram, Address + i, *(uint32_t *)(Data + i));

 		if(flash_durum != HAL_OK)
 		{
 			veri_hata = 1;
 			HAL_FLASH_Lock();
 			return;
 		}

 	 }

 	 HAL_FLASH_Lock();
}



void HAL_UART_RxHalfCpltCallback(UART_HandleTypeDef *huart)
{
	flash_ikinci_yaz(FLASH_TYPEPROGRAM_WORD, FLASH_SECTOR2_BASE_ADDRESS + gecici, rx_buffer);


}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	flash_ikinci_yaz_2(FLASH_TYPEPROGRAM_WORD, FLASH_SECTOR2_BASE_ADDRESS + gecici , rx_buffer);

	if(veri_hata == 0)
	{

		gecici+=1024;
		sayac++;
	}

	if(gecici >= 32768 && veri_hata == 0)
	{
		HAL_UART_DMAStop(&huart6);
	}
}
