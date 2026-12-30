/*
 * KEYPAD.h
 *
 *  Created on: Sep 11, 2026
 *      Author: abed
 */

#ifndef KEYPAD_KEYPAD_H_
#define KEYPAD_KEYPAD_H_

#include "KEYPAD_config.h"

STD_ReturnType KEYPAD_init(void);
STD_ReturnType KEYPAD_scan(uint8_t keys[NO_ROWS][NO_COULMNS]);

#endif /* KEYPAD_KEYPAD_H_ */
