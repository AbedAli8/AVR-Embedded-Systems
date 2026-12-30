/*
 * SEG_7.c
 *
 *  Created on: Aug 29, 2026
 *      Author: abed
 */
#include "DIO/DIO.h"
#include "STD_TYPES.h"
#include "SEG_7/SEG_7.h"
#include "SEG_7/SEG_7_CONFG.h"

#define SELECT !SEGMENT_TYPE
#define NON_SELECT SEGMENT_TYPE

STD_ReturnType SEG7_void_init(SEG7_t* seg)
{
    DIO_void_set_pin_direction(PORT_A_ID, PA_ID, OUTPUT);
    DIO_void_set_pin_direction(PORT_B_ID, PB_ID, OUTPUT);
    DIO_void_set_pin_direction(PORT_C_ID, PC_ID, OUTPUT);
    DIO_void_set_pin_direction(PORT_D_ID, PD_ID, OUTPUT);
    DIO_void_set_pin_direction(PORT_E_ID, PE_ID, OUTPUT);
    DIO_void_set_pin_direction(PORT_F_ID, PF_ID, OUTPUT);
    DIO_void_set_pin_direction(PORT_G_ID, PG_ID, OUTPUT);
    return STD_TRUE;
}

STD_ReturnType SEG7_void_write_number(SEG7_t* seg , uint8_t num)
{
	switch(num){
	case 0:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, NON_SELECT);
	}
	break;

	case 1:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, NON_SELECT);
	}
	break;

	case 2:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, SELECT);
	}
	break;

	case 3:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, SELECT);
	}
	break;

	case 4:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, SELECT);
	}
	break;

	case 5:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, SELECT);
	}
	break;

	case 6:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, SELECT);
	}
	break;

	case 7:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, NON_SELECT);
	}
	break;

	case 8:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, SELECT);
	}
	break;

	case 9:
	{
	    DIO_void_set_pin_value(PORT_A_ID, PA_ID, SELECT);
	    DIO_void_set_pin_value(PORT_B_ID, PB_ID, SELECT);
	    DIO_void_set_pin_value(PORT_C_ID, PC_ID, SELECT);
	    DIO_void_set_pin_value(PORT_D_ID, PD_ID, SELECT);
	    DIO_void_set_pin_value(PORT_E_ID, PE_ID, NON_SELECT);
	    DIO_void_set_pin_value(PORT_F_ID, PF_ID, SELECT);
	    DIO_void_set_pin_value(PORT_G_ID, PG_ID, SELECT);
	}
	break;
	}
	return STD_TRUE;

}
