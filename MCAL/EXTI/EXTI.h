/*
 * EXTI.h
 *
 *  Created on: Sep 20, 2026
 *      Author: abed
 */

#ifndef EXTI_EXTI_H_
#define EXTI_EXTI_H_

#include "STD_TYPES.h"
#include "BIT_MATH.h"

typedef void(*EXTI_ISR)(void);

typedef struct
{
	uint8_t EXTI_Number;
	uint8_t EXTI_ISC;
	EXTI_ISR EXTI_callbak;
}EXTI_setting_t;

enum
{
	INT0,
	INT1,
	INT2
};

enum
{
	SENSE_LOW_LEVEL,
	SENSE_LOGIC_CHANGE,
	SENSE_FALING_EDGE,
	SENSE_RISING_EDGE
};


STD_ReturnType EXTI_void_init(EXTI_setting_t* EXTI_setting);
STD_ReturnType EXTI_void_deinit(uint8_t EXTI_Number);
STD_ReturnType EXTI_void_poll(uint8_t EXTI_Number);

#endif /* EXTI_EXTI_H_ */
