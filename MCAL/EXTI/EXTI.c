/*
 * EXTI.c
 *
 *  Created on: Sep 20, 2026
 *      Author: abed
 */

#include "EXTI.h"
#include "EXTI_PRIVATE.h"
#include "EXTI_REG.h"
#include "DIO/DIO.h"

static EXTI_ISR _callbacks[3] = {NULL, NULL, NULL};

STD_ReturnType EXTI_void_init(EXTI_setting_t* EXTI_setting)
{
	if(EXTI_setting == NULL) return STD_FALSE;

	switch(EXTI_setting->EXTI_Number)
	{
		case INT0:
		{
			// Set the pin as Input
			DIO_void_set_pin_direction(PORTD_ID, P2_ID, INPUT);
			// Set the sense control level
			     if(EXTI_setting->EXTI_ISC == SENSE_LOW_LEVEL)   { MCUCR->B1 = 0; MCUCR->B0 = 0; } // SENSE_LOW_LEVEL =>    00
			else if(EXTI_setting->EXTI_ISC == SENSE_LOGIC_CHANGE){ MCUCR->B1 = 0; MCUCR->B0 = 1; } // SENSE_LOGIC_CHANGE => 01
			else if(EXTI_setting->EXTI_ISC == SENSE_FALING_EDGE) { MCUCR->B1 = 1; MCUCR->B0 = 0; } // SENSE_FALING_EDGE =>  10
			else if(EXTI_setting->EXTI_ISC == SENSE_RISING_EDGE) { MCUCR->B1 = 1; MCUCR->B0 = 1; } // SENSE_RISING_EDGE =>  11
			else { return STD_FALSE; }
			// Set vector interrupt enable
			GICR->B6 = 1;
		}break;
		case INT1:
		{
			// Set the pin as Input
			DIO_void_set_pin_direction(PORTD_ID, P3_ID, INPUT);
			// Set the sense control level
				 if(EXTI_setting->EXTI_ISC == SENSE_LOW_LEVEL)   { MCUCR->B3 = 0; MCUCR->B2 = 0; } // SENSE_LOW_LEVEL =>    00
			else if(EXTI_setting->EXTI_ISC == SENSE_LOGIC_CHANGE){ MCUCR->B3 = 0; MCUCR->B2 = 1; } // SENSE_LOGIC_CHANGE => 01
			else if(EXTI_setting->EXTI_ISC == SENSE_FALING_EDGE) { MCUCR->B3 = 1; MCUCR->B2 = 0; } // SENSE_FALING_EDGE =>  10
			else if(EXTI_setting->EXTI_ISC == SENSE_RISING_EDGE) { MCUCR->B3 = 1; MCUCR->B2 = 1; } // SENSE_RISING_EDGE =>  11
			else { return STD_FALSE; }
			// Set vector interrupt enable
			GICR->B7 = 1;
		}break;
		case INT2:
		{
		    DIO_void_set_pin_direction(PORTB_ID, P2_ID, INPUT);
		    GICR->B5 = 0;
		    if(EXTI_setting->EXTI_ISC == SENSE_FALING_EDGE)
		        MCUCSR->B6 = 0;
		    else if(EXTI_setting->EXTI_ISC == SENSE_RISING_EDGE)
		        MCUCSR->B6 = 1;
		    else
		        return STD_FALSE;
		    GIFR->B5 = 1;

		    GICR->B5 = 1;
		}
		break;
		{

		}break;
		default: return STD_FALSE;
	}

	// Set the callback
	_callbacks[EXTI_setting->EXTI_Number] = EXTI_setting->EXTI_callbak;
	return STD_TRUE;
}

STD_ReturnType EXTI_void_deinit(uint8_t EXTI_Number)
{
	switch(EXTI_Number)
	{
		case INT0:
		{
			// Clear vector interrupt enable
			GICR->B6 = 0;
		}break;
		case INT1:
		{
			// Clear vector interrupt enable
			GICR->B7 = 0;
		}break;
		case INT2:
		{
		    GICR->B5 = 0;
		}break;
		default: return STD_FALSE;
	}

	// Set the callback
	_callbacks[EXTI_Number] = NULL;
	return STD_TRUE;
}

STD_ReturnType EXTI_void_poll(uint8_t EXTI_Number)
{
	switch(EXTI_Number)
	{
		case INT0:
		{
			if(GIFR->B6){ GIFR->B6 = 1; if(_callbacks[INT0] != NULL)_callbacks[EXTI_Number](); }
		}break;
		case INT1:
		{
			if(GIFR->B7){ GIFR->B7 = 1; if(_callbacks[INT1] != NULL)_callbacks[EXTI_Number](); }
		}break;
		case INT2:
		{
		    if(GIFR->B5){ GIFR->B5 = 1; if(_callbacks[INT2] != NULL)_callbacks[INT2](); }
		}break;
		default: return STD_FALSE;
	}
	return STD_TRUE;
}

// Interrupt service routine

void __vector_1(void) __attribute__((signal, used));
void __vector_2(void) __attribute__((signal, used));
void __vector_3(void) __attribute__((signal, used));

void __vector_1(void)
{
    if(_callbacks[INT0] != NULL)
        _callbacks[INT0]();
}

void __vector_2(void)
{
    if(_callbacks[INT1] != NULL)
        _callbacks[INT1]();
}

void __vector_3(void)
{
    if(_callbacks[INT2] != NULL)
        _callbacks[INT2]();
}


