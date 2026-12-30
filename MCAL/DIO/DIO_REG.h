/*
 * DIO_REG.h
 *
 *  Created on: Aug 22, 2026
 *      Author: abed
 */

#ifndef _DIO_REG_H_
#define _DIO_REG_H_

#include "STD_TYPES.h"

#define PORTA	((volatile Register_t*)0x3B)
#define DDRA	((volatile Register_t*)0x3A)
#define PINA	((volatile Register_t*)0x39)

#define PORTB	((volatile Register_t*)0x38)
#define DDRB	((volatile Register_t*)0x37)
#define PINB	((volatile Register_t*)0x36)

#define PORTC	((volatile Register_t*)0x35)
#define DDRC	((volatile Register_t*)0x34)
#define PINC	((volatile Register_t*)0x33)

#define PORTD	((volatile Register_t*)0x32)
#define DDRD	((volatile Register_t*)0x31)
#define PIND	((volatile Register_t*)0x30)

#endif /* _DIO_REG_H_ */
