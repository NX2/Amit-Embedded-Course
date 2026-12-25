#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "STD_TYPES.h"
#include "BIT_MATH.h"

int main(void)
{
    SET_BIT(DDRA, 0);   /* PA0 output */
    SET_BIT(DDRB, 6);   /* PB6 output */
    SET_BIT(DDRC, 2);   /* PC2 output */

    while (1)
    {
        SET_BIT(PORTA, 0);
        _delay_ms(1000);
        CLR_BIT(PORTA, 0);

        SET_BIT(PORTB, 6);
        _delay_ms(1000);
        CLR_BIT(PORTB, 6);

        SET_BIT(PORTC, 2);
        _delay_ms(1000);
        CLR_BIT(PORTC, 2);
    }
}