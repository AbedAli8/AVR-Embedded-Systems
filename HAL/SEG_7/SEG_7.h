/*
 * SEG_7.h
 *
 *  Created on: Aug 29, 2026
 *      Author: abed
 */

#ifndef SEG_7_SEG_7_H_
#define SEG_7_SEG_7_H_

#define COM_ANODE		HIGH
#define COM_CATHODE		LOW

typedef struct
{
	uint8_t PORT_ID;
	uint8_t PIN_ID;
}LED_t;

typedef struct
{
	LED_t SEG_A;
	LED_t SEG_B;
	LED_t SEG_C;
	LED_t SEG_D;
	LED_t SEG_E;
	LED_t SEG_F;
	LED_t SEG_G;
	uint8_t SEG_t;
}SEG7_t;

STD_ReturnType SEG7_void_init(SEG7_t* seg);
STD_ReturnType SEG7_void_write_number(SEG7_t* seg , uint8_t num);

#endif /* SEG_7_SEG_7_H_ */
