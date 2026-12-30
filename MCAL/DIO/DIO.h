/*
 * DIO.c
 *
 *  Created on: Aug 22, 2026
 *      Author: abed
 */

#ifndef _DIO_H_
#define _DIO_H_

#include "STD_TYPES.h"

#define PORTA_ID	0
#define PORTB_ID	1
#define PORTC_ID	2
#define PORTD_ID	3

#define P0_ID		0
#define P1_ID		1
#define P2_ID		2
#define P3_ID		3
#define P4_ID		4
#define P5_ID		5
#define P6_ID		6
#define P7_ID		7

#define INPUT		0
#define OUTPUT		1
#define INPUT_PULLUP   2

#define LOW			0
#define HIGH		1

/*******  Set Pin Direction/Value  ********/
// Set pin direction as (OUTPUT/INPUT)
STD_ReturnType DIO_void_set_pin_direction(uint8_t port_no, uint8_t pin_no, uint8_t pin_direction);

// Set pin value (HIGH/LOW)
STD_ReturnType DIO_void_set_pin_value(uint8_t port_no, uint8_t pin_no, uint8_t pin_value);

// Get pin value (HIGH/LOW)
STD_ReturnType DIO_u8_get_pin_value(uint8_t port_no, uint8_t pin_no, uint8_t* pin_value);

// Toggle pin Value
STD_ReturnType DIO_void_toggle_pin_value(uint8_t port_no, uint8_t pin_no);
/*******  Set Port Direction/Value  ********/


#endif /* DIO_DIO_H_ */
