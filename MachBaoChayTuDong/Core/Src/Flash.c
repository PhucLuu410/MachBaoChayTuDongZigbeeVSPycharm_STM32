/*
 * Flash.c
 *
 *  Created on: Jun 20, 2024
 *      Author: ASUS
 */
#include <Flash.h>
void FlashErase (uint32_t address)
{
	HAL_FLASH_Unlock();
	FLASH_EraseInitTypeDef EraseInitStruct;
	EraseInitStruct.Banks = 1;
	EraseInitStruct.NbPages = 1;
	EraseInitStruct.PageAddress = address;
	EraseInitStruct.TypeErase = FLASH_TYPEERASE_PAGES;
	uint32_t pageeerr;
	HAL_FLASHEx_Erase(&EraseInitStruct , &pageeerr);
	HAL_FLASH_Lock();
}
void FlashWrite (int value , uint32_t address)
{
	HAL_FLASH_Unlock();
	HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD , address , value);
	HAL_FLASH_Lock();
}
int FlashRead (uint32_t address)
{
	return  *(__IO uint16_t*) (address);
}
void Flash_SaveDate(uint32_t address, RTC_DateTypeDef* date) {
    uint32_t data;

    // Encode the date into a 32-bit integer: Year (16 bits), Month (8 bits), Date (8 bits)
    data = ((uint32_t)(date->Year) << 16) | ((uint32_t)(date->Month) << 8) | ((uint32_t)(date->Date));

    // Erase the flash page before writing
    FlashErase(address);

    // Write the encoded date into flash
    FlashWrite(data & 0xFFFF, address);           // Write lower 16 bits
    FlashWrite((data >> 16) & 0xFFFF, address+2); // Write upper 16 bits
}

// Function to read date from flash
void Flash_ReadDate(uint32_t address, RTC_DateTypeDef* date) {
    uint32_t data;

    // Read the 32-bit data from flash (combine two 16-bit reads)
    data = FlashRead(address) | (FlashRead(address+2) << 16);

    // Decode the data back into the date structure
    date->Year = (uint8_t)((data >> 16) & 0xFF);
    date->Month = (uint8_t)((data >> 8) & 0xFF);
    date->Date = (uint8_t)(data & 0xFF);
}
