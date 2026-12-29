/*
 * SSD_interface.h
 * Author: Nour Eldien Monzer
 * Two multiplexed seven-segment digits (HAL).
 */
#ifndef SSD_INTERFACE_H_
#define SSD_INTERFACE_H_

#include <stdint.h>

void SSD_Init(void);
void SSD_Refresh(uint8_t number); /* 0..99; one pass takes about 10 ms, call repeatedly */

#endif
