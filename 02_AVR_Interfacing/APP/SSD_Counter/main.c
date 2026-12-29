/*
 * main.c
 * Author: Nour Eldien Monzer
 * Demo: count 00 to 99 on the seven-segment display.
 */
#include <stdint.h>
#include "SSD_interface.h"

int main(void)
{
    SSD_Init();
    uint8_t count = 0;

    for (;;) {
        for (uint8_t i = 0; i < 50; i++) SSD_Refresh(count); /* about 0.5 s */
        count = (uint8_t)((count + 1) % 100);
    }
}
