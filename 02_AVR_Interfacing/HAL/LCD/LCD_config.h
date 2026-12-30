/*
 * LCD_config.h
 * Author: Nour Eldien Monzer
 * Wiring: D4..D7 on PA4..PA7, RS on PB1, EN on PB2, RW to ground.
 */
#ifndef LCD_CONFIG_H_
#define LCD_CONFIG_H_

#define LCD_DATA_PORT   DIO_PORTA
#define LCD_D4_PIN      DIO_PIN4
#define LCD_CTRL_PORT   DIO_PORTB
#define LCD_RS_PIN      DIO_PIN1
#define LCD_EN_PIN      DIO_PIN2

#endif
