/*
 * GI.h
 *
 *  Created on: Sep 19, 2026
 *      Author: abed
 */

#ifndef _GI_H_
#define _GI_H_

#include "STD_TYPES.h"
#include "BIT_MATH.h"

void GI_enable(void)
{
	SET_BIT(*(volatile uint8_t*)0x5F, 7);
}

void GI_disable(void)
{
	RESET_BIT(*(volatile uint8_t*)0x5F, 7);
}

#endif /* _GI_H_ */
