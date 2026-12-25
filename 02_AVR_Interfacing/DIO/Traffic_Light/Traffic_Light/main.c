/*
 * Traffic_Light.c
 *
 * Created: 12/20/2026 6:13:07 PM
 * Author : NX2
 */ 

#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
	DDRA |= (1 << PA0);
	DDRB |= (1 << PB6);
	DDRC |= (1 << PC2);

	while (1)
	{
		PORTA |= (1 << PA0);
		_delay_ms(1000);
		PORTA &= ~(1 << PA0);

		PORTB |= (1 << PB6);
		_delay_ms(1000);
		PORTB &= ~(1 << PB6);

		PORTC |= (1 << PC2);
		_delay_ms(1000);
		PORTC &= ~(1 << PC2);
	}
}

