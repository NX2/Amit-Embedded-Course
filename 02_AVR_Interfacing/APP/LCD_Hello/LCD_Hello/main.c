#include "LCD_interface.h"

int main(void)
{
	LCD_Init();
	LCD_SendString("Hello Nour");
	LCD_SendCommand(0xC0);          /* start of line 2 */
	LCD_SendString("AVR LCD Test");

	for (;;) { }
}