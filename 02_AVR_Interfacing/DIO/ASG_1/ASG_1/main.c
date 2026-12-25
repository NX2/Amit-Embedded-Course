#define F_CPU 8000000UL
#include <util/delay.h>
#include "STD_TYPES.h"
#include "BIT_MATH.h"
#include "Memory_Mapped.h"

int main(void)
{
	SET_BIT(DDRA, PA0);   

	// Way 1: SET_BIT and CLR_BIT 
	for (u8 i = 0; i < 5; i++)
	{
		SET_BIT(PORTA, PA0);
		_delay_ms(500);
		CLR_BIT(PORTA, PA0);
		_delay_ms(500);
	}

	// Way 2: TOG_BIT 
	while (1)
	{
		TOG_BIT(PORTA, PA0);
		_delay_ms(500);
	}
}