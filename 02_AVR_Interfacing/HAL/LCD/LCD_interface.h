/*
 * LCD_interface.h
 * Author: Nour Eldien Monzer
 * HD44780 character LCD, 4-bit mode (HAL).
 */
#ifndef LCD_INTERFACE_H_
#define LCD_INTERFACE_H_

#include <stdint.h>

void LCD_Init(void);
void LCD_SendCommand(uint8_t command);
void LCD_SendChar(uint8_t character);
void LCD_SendString(const char *string);

#endif
