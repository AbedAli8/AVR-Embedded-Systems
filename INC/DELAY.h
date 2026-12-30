/**
 * @file DELAY.h
 * @author abed
 * @brief Delay functions for AVR microcontrollers
 * @version 1.1
 * @date 2025-10-03
 *
 * @copyright Copyright (c) 2025
 *
 */

#ifndef _UTIL_DELAY_H_
#define _UTIL_DELAY_H_

#include "STD_TYPES.h"

// !! CRITICAL: Define the CPU frequency (e.g., 8 MHz) !!
#undef F_CPU
#define F_CPU 16000000UL

void _delay_us(uint32_t us);
void _delay_ms(uint32_t ms);

#endif /* _DELAY_H_ */
