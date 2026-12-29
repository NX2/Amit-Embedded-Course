/*
 * SSD_config.h
 * Author: Nour Eldien Monzer
 * Wiring: segments a..g on PA0..PA6, digit enables active high.
 */
#ifndef SSD_CONFIG_H_
#define SSD_CONFIG_H_

#define SSD_DATA_PORT   DIO_PORTA
#define SSD_EN_PORT     DIO_PORTB
#define SSD_EN_TENS     DIO_PIN1
#define SSD_EN_UNITS    DIO_PIN2

#endif
