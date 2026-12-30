/*
 * KEYPAD.c
 *
 *  Created on: Sep 11, 2026
 *      Author: abed
 */

#include "KEYPAD_config.h"
#include "KEYPAD_private.h"
#include "KEYPAD.h"
#include "DIO/DIO.h"

STD_ReturnType KEYPAD_init(void)
{
	//initialize all Rows as OUTPUT
	DIO_void_set_pin_direction(ROW_PORT, ROW1_PIN, OUTPUT);
	DIO_void_set_pin_direction(ROW_PORT, ROW2_PIN, OUTPUT);
	DIO_void_set_pin_direction(ROW_PORT, ROW3_PIN, OUTPUT);
	DIO_void_set_pin_direction(ROW_PORT, ROW4_PIN, OUTPUT);
	//initialize all Coulmns as INPUT
	DIO_void_set_pin_direction(COL_PORT, COL1_PIN, INPUT);
	DIO_void_set_pin_direction(COL_PORT, COL2_PIN, INPUT);
	DIO_void_set_pin_direction(COL_PORT, COL3_PIN, INPUT);
	DIO_void_set_pin_direction(COL_PORT, COL4_PIN, INPUT);
	// initialize all Coulmns as HIGH
    DIO_void_set_pin_value(COL_PORT, COL1_PIN, HIGH);
    DIO_void_set_pin_value(COL_PORT, COL2_PIN, HIGH);
    DIO_void_set_pin_value(COL_PORT, COL3_PIN, HIGH);
    DIO_void_set_pin_value(COL_PORT, COL4_PIN, HIGH);

    // initialize all Rows as HIGH
    DIO_void_set_pin_value(ROW_PORT, ROW1_PIN, HIGH);
    DIO_void_set_pin_value(ROW_PORT, ROW2_PIN, HIGH);
    DIO_void_set_pin_value(ROW_PORT, ROW3_PIN, HIGH);
    DIO_void_set_pin_value(ROW_PORT, ROW4_PIN, HIGH);

	return STD_TRUE;
}

STD_ReturnType KEYPAD_scan(uint8_t keys[NO_ROWS][NO_COULMNS])
{
	if(NULL == keys) return STD_FALSE;

	for(uint8_t r = 0 ; r < NO_ROWS ; r++)
	{
	DIO_void_set_pin_value(ROW_PORT, ROW1_PIN, LOW);
	_select_row(r);
	_read_row(keys[r]); // arr[4]
	}
	return STD_TRUE;
}

void _select_row(uint8_t r_no)
{
	for(uint8_t r=0 ; r<NO_ROWS ; r++)
	{
	   if(r == r_no)
	   {
		   DIO_void_set_pin_value(ROW_PORT, (ROW1_PIN + r), LOW);
	   }
	   else
	   {
		   DIO_void_set_pin_value(ROW_PORT, (ROW1_PIN + r), HIGH);
	   }
	}
}

void _read_row(uint8_t r_val[4])
{
	for(uint8_t c = 0 ; c < NO_COULMNS ; c++)
	{
         DIO_u8_get_pin_value(COL_PORT, (COL1_PIN + c), &r_val[c]);
	}
}
