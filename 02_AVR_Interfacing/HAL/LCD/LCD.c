/*
 * LCD.c
 * Author: Nour Eldien Monzer
 * Write-only HD44780 driver built on the DIO driver.
 */
#ifndef F_CPU
#define F_CPU 16000000UL
#endif
#include <stddef.h>
#include <util/delay.h>
#include "DIO_interface.h"
#include "LCD_config.h"
#include "LCD_interface.h"

/* Puts the upper four bits of value on D4..D7 and pulses EN. */
static void send_nibble(uint8_t value)
{
    for (uint8_t i = 0; i < 4; i++) {
        DIO_SetPinValue(LCD_DATA_PORT, (DIO_Pin_t)(LCD_D4_PIN + i),
                        ((value >> (4 + i)) & 1U) ? DIO_HIGH : DIO_LOW);
    }
    DIO_SetPinValue(LCD_CTRL_PORT, LCD_EN_PIN, DIO_HIGH);
    _delay_us(1);
    DIO_SetPinValue(LCD_CTRL_PORT, LCD_EN_PIN, DIO_LOW);
    _delay_us(100);
}

static void send_byte(uint8_t byte, DIO_Level_t rs)
{
    DIO_SetPinValue(LCD_CTRL_PORT, LCD_RS_PIN, rs);
    send_nibble(byte);
    send_nibble((uint8_t)(byte << 4));
    _delay_ms(2); /* long enough for the slowest command (clear) */
}

void LCD_SendCommand(uint8_t command) { send_byte(command, DIO_LOW); }
void LCD_SendChar(uint8_t character)  { send_byte(character, DIO_HIGH); }

void LCD_SendString(const char *string)
{
    if (string == NULL) return;
    while (*string) LCD_SendChar((uint8_t)*string++);
}

void LCD_Init(void)
{
    for (uint8_t i = 0; i < 4; i++)
        DIO_SetPinDirection(LCD_DATA_PORT, (DIO_Pin_t)(LCD_D4_PIN + i), DIO_OUTPUT);
    DIO_SetPinDirection(LCD_CTRL_PORT, LCD_RS_PIN, DIO_OUTPUT);
    DIO_SetPinDirection(LCD_CTRL_PORT, LCD_EN_PIN, DIO_OUTPUT);

    DIO_SetPinValue(LCD_CTRL_PORT, LCD_RS_PIN, DIO_LOW);
    DIO_SetPinValue(LCD_CTRL_PORT, LCD_EN_PIN, DIO_LOW);
    _delay_ms(50);              /* power-up wait */

    send_nibble(0x30); _delay_ms(5);
    send_nibble(0x30); _delay_ms(1);
    send_nibble(0x30);
    send_nibble(0x20);          /* switch to 4-bit */

    LCD_SendCommand(0x28);      /* 4-bit, 2 lines, 5x8 font */
    LCD_SendCommand(0x0C);      /* display on, cursor off */
    LCD_SendCommand(0x06);      /* cursor moves right */
    LCD_SendCommand(0x01);      /* clear */
}
