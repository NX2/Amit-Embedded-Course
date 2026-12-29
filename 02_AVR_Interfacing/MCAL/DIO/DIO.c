/*
 * DIO.c
 * Author: Nour Eldien Monzer
 * Table-driven implementation: one register set per port.
 */
#include <stddef.h>
#include "Memory_Mapped.h"
#include "BIT_MATH.h"
#include "DIO_interface.h"

typedef struct {
    volatile uint8_t *ddr;
    volatile uint8_t *port;
    volatile uint8_t *pin;
} DIO_Regs_t;

static const DIO_Regs_t regs[] = {
    { &DDRA, &PORTA, &PINA },
    { &DDRB, &PORTB, &PINB },
    { &DDRC, &PORTC, &PINC },
    { &DDRD, &PORTD, &PIND },
};

static uint8_t valid_port(DIO_Port_t port) { return (uint8_t)port <= DIO_PORTD; }
static uint8_t valid_pin(DIO_Pin_t pin)    { return (uint8_t)pin <= DIO_PIN7; }

void DIO_SetPinDirection(DIO_Port_t port, DIO_Pin_t pin, DIO_Direction_t direction)
{
    if (!valid_port(port) || !valid_pin(pin)) return;
    if (direction == DIO_OUTPUT) SET_BIT(*regs[port].ddr, pin);
    else                         CLR_BIT(*regs[port].ddr, pin);
}

void DIO_SetPinValue(DIO_Port_t port, DIO_Pin_t pin, DIO_Level_t level)
{
    if (!valid_port(port) || !valid_pin(pin)) return;
    if (level == DIO_HIGH) SET_BIT(*regs[port].port, pin);
    else                   CLR_BIT(*regs[port].port, pin);
}

DIO_Level_t DIO_GetPinValue(DIO_Port_t port, DIO_Pin_t pin)
{
    if (!valid_port(port) || !valid_pin(pin)) return DIO_LOW;
    return GET_BIT(*regs[port].pin, pin) ? DIO_HIGH : DIO_LOW;
}

void DIO_TogglePin(DIO_Port_t port, DIO_Pin_t pin)
{
    if (!valid_port(port) || !valid_pin(pin)) return;
    TOG_BIT(*regs[port].port, pin);
}

void DIO_SetPortDirection(DIO_Port_t port, uint8_t mask)
{
    if (valid_port(port)) *regs[port].ddr = mask;
}

void DIO_SetPortValue(DIO_Port_t port, uint8_t value)
{
    if (valid_port(port)) *regs[port].port = value;
}

void DIO_GetPortValue(DIO_Port_t port, uint8_t *value)
{
    if (valid_port(port) && value != NULL) *value = *regs[port].pin;
}
