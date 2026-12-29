/*
 * DIO_interface.h
 * Author: Nour Eldien Monzer
 * ATmega32 digital I/O driver (MCAL).
 */
#ifndef DIO_INTERFACE_H_
#define DIO_INTERFACE_H_

#include <stdint.h>

typedef enum { DIO_PORTA, DIO_PORTB, DIO_PORTC, DIO_PORTD } DIO_Port_t;
typedef enum { DIO_PIN0, DIO_PIN1, DIO_PIN2, DIO_PIN3,
               DIO_PIN4, DIO_PIN5, DIO_PIN6, DIO_PIN7 } DIO_Pin_t;
typedef enum { DIO_INPUT, DIO_OUTPUT } DIO_Direction_t;
typedef enum { DIO_LOW, DIO_HIGH } DIO_Level_t;

/* Invalid ports or pins are ignored; reads of them return DIO_LOW. */
void DIO_SetPinDirection(DIO_Port_t port, DIO_Pin_t pin, DIO_Direction_t direction);
void DIO_SetPinValue(DIO_Port_t port, DIO_Pin_t pin, DIO_Level_t level); /* on an input: HIGH enables pull-up */
DIO_Level_t DIO_GetPinValue(DIO_Port_t port, DIO_Pin_t pin);
void DIO_TogglePin(DIO_Port_t port, DIO_Pin_t pin);

void DIO_SetPortDirection(DIO_Port_t port, uint8_t mask); /* 1 = output */
void DIO_SetPortValue(DIO_Port_t port, uint8_t value);
void DIO_GetPortValue(DIO_Port_t port, uint8_t *value);

#endif
