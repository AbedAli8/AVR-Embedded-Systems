/**
 * @file BIT_MATH.h
 * @author abed
 * @brief Bit manipulation macros for AVR microcontrollers
 * @version 1.1
 * @date 2025-10-03
 *
 * @copyright Copyright (c) 2025
 *
 */

#ifndef BIT_math_h
#define BIT_math_h

	#define  SET_BIT(REG, bit_no)         	(REG) 	|=	(1			<<	(bit_no))
	#define  RESET_BIT(REG, bit_no)       	(REG)	&=	(~(1		<<	(bit_no)))
    #define CLR_BIT(REG, bit_no)          RESET_BIT(REG, bit_no) //same of reset bit
	#define  GET_BIT(REG, bit_no)         	(((REG)	>>	(bit_no))	& 	(1))
	#define  TOGGLE_BIT(REG, bit_no)      	(REG)	^=	((1)		<<	(bit_no))
	#define  ASSIGN_BIT(REG, bit_no, val)	do{ if(REG) SET_BIT(REG, bit_no); 	\
												else RESET_BIT(REG, bit_no);	\
											}while(0);

#endif
