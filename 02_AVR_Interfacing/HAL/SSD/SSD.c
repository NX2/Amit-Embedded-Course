/*
 * SSD.c
 * Author: Nour Eldien Monzer
 * Seven-segment driver built on the DIO driver.
 */
#ifndef F_CPU
#define F_CPU 16000000UL
#endif
#include <util/delay.h>
#include "DIO_interface.h"
#include "SSD_config.h"
#include "SSD_interface.h"

static const uint8_t digits[10] =
    { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F };

static void show_digit(DIO_Pin_t enable, uint8_t digit)
{
    DIO_SetPortValue(SSD_DATA_PORT, digits[digit]);
    DIO_SetPinValue(SSD_EN_PORT, enable, DIO_LOW);
    _delay_ms(5);
    DIO_SetPinValue(SSD_EN_PORT, enable, DIO_HIGH); 
}

void SSD_Init(void)
{
    DIO_SetPortDirection(SSD_DATA_PORT, 0x7F);
    DIO_SetPinDirection(SSD_EN_PORT, SSD_EN_TENS, DIO_OUTPUT);
    DIO_SetPinDirection(SSD_EN_PORT, SSD_EN_UNITS, DIO_OUTPUT);
	DIO_SetPinValue(SSD_EN_PORT, SSD_EN_TENS, DIO_HIGH);
	DIO_SetPinValue(SSD_EN_PORT, SSD_EN_UNITS, DIO_HIGH);
}

void SSD_Refresh(uint8_t number)
{
    show_digit(SSD_EN_TENS, (number / 10) % 10);
    show_digit(SSD_EN_UNITS, number % 10);
}
