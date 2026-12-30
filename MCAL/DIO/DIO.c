/*
 * DIO.c
 *
 *  Created on: Aug 22, 2026
 *      Author: abed
 */

#include "BIT_MATH.h"
#include "DIO/DIO.h"
#include "DIO_REG.h"
#include "DIO_PRIVATE.h"


// Set pin direction as (OUTPUT/INPUT)
STD_ReturnType DIO_void_set_pin_direction(uint8_t port_no, uint8_t pin_no, uint8_t pin_direction)
{
	if(pin_no > P7_ID) return STD_FALSE;
	if(pin_direction > INPUT_PULLUP) return STD_FALSE;

	switch(port_no)
	{
		case PORTA_ID:
		{
			if(pin_direction == INPUT) RESET_BIT(DDRA->ByteAccess, pin_no);
			else if(pin_direction == OUTPUT) SET_BIT(DDRA->ByteAccess, pin_no);
			else if(pin_direction == INPUT_PULLUP)
			{
		        RESET_BIT(DDRA->ByteAccess, pin_no);
		        SET_BIT(PORTA->ByteAccess, pin_no);
			}
		}break;
		case PORTB_ID:
		{
			if(pin_direction == INPUT) RESET_BIT(DDRB->ByteAccess, pin_no);
			else if(pin_direction == OUTPUT) SET_BIT(DDRB->ByteAccess, pin_no);
			else if(pin_direction == INPUT_PULLUP)
			{
		        RESET_BIT(DDRB->ByteAccess, pin_no);
		        SET_BIT(PORTB->ByteAccess, pin_no);
			}
		}break;
		case PORTC_ID:
		{
			if(pin_direction == INPUT) RESET_BIT(DDRC->ByteAccess, pin_no);
			else if(pin_direction == OUTPUT) SET_BIT(DDRC->ByteAccess, pin_no);
			else if(pin_direction == INPUT_PULLUP)
			{
		        RESET_BIT(DDRC->ByteAccess, pin_no);
		        SET_BIT(PORTC->ByteAccess, pin_no);
			}
		}break;
		case PORTD_ID:
		{
			if(pin_direction == INPUT) RESET_BIT(DDRD->ByteAccess, pin_no);
			else if(pin_direction == OUTPUT) SET_BIT(DDRD->ByteAccess, pin_no);
			else if(pin_direction == INPUT_PULLUP)
			{
		        RESET_BIT(DDRD->ByteAccess, pin_no);
		        SET_BIT(PORTD->ByteAccess, pin_no);
			}
		}break;
		default: return STD_FALSE;
	}
	return STD_TRUE;
}

// Set pin value (HIGH/LOW)
STD_ReturnType DIO_void_set_pin_value(uint8_t port_no, uint8_t pin_no, uint8_t pin_value)
{
	if(pin_no > P7_ID) return STD_FALSE;
	if(pin_value > HIGH) return STD_FALSE;

	switch(port_no)
	{
		case PORTA_ID:
		{
			if(pin_value == LOW) RESET_BIT(PORTA->ByteAccess, pin_no);
			else SET_BIT(PORTA->ByteAccess, pin_no);
		}break;
		case PORTB_ID:
		{
			if(pin_value == LOW) RESET_BIT(PORTB->ByteAccess, pin_no);
			else SET_BIT(PORTB->ByteAccess, pin_no);
		}break;
		case PORTC_ID:
		{
			if(pin_value == LOW) RESET_BIT(PORTC->ByteAccess, pin_no);
			else SET_BIT(PORTC->ByteAccess, pin_no);
		}break;
		case PORTD_ID:
		{
			if(pin_value == LOW) RESET_BIT(PORTD->ByteAccess, pin_no);
			else SET_BIT(PORTD->ByteAccess, pin_no);
		}break;
		default: return STD_FALSE;
	}
	return STD_TRUE;
}

// Get pin value (HIGH/LOW)
STD_ReturnType DIO_u8_get_pin_value(uint8_t port_no, uint8_t pin_no, uint8_t* pin_value)
{
	if(pin_no > P7_ID) return STD_FALSE;
	if(pin_value == NULL) return STD_FALSE;

	switch(port_no)
	{
		case PORTA_ID:
		{
			*pin_value = GET_BIT(PINA->ByteAccess, pin_no);
		}break;
		case PORTB_ID:
		{
			*pin_value = GET_BIT(PINB->ByteAccess, pin_no);
		}break;
		case PORTC_ID:
		{
			*pin_value = GET_BIT(PINC->ByteAccess, pin_no);
		}break;
		case PORTD_ID:
		{
			*pin_value = GET_BIT(PIND->ByteAccess, pin_no);
		}break;
		default: return STD_FALSE;
	}
	return STD_TRUE;
}


	// Toggle pin Value
	STD_ReturnType DIO_void_toggle_pin_value(uint8_t port_no, uint8_t pin_no){
		if(pin_no > P7_ID) return STD_FALSE;

	    switch(port_no)
	    {
	        case PORTA_ID:
	        {
	            TOGGLE_BIT(PORTA->ByteAccess, pin_no);
	        }
	        break;

	        case PORTB_ID:
	        {
	            TOGGLE_BIT(PORTB->ByteAccess, pin_no);
	        }
	        break;

	        case PORTC_ID:
	        {
	            TOGGLE_BIT(PORTC->ByteAccess, pin_no);
	        }
	        break;

	        case PORTD_ID:
	        {
	            TOGGLE_BIT(PORTD->ByteAccess, pin_no);
	        }
	        break;

	        default:return STD_FALSE;

	    }
	    return STD_TRUE;
	}





