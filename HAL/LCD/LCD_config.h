/*
 * LCD_config.h
 *
 *  Created on: Sep 5, 2026
 *      Author: abed
 */
#ifndef _LCD_CONFIG_H_
#define _LCD_CONFIG_H_

// pre build
#define LCD_PORT	PORTA_ID

#define RS_PIN		P1_ID
#define E_PIN		P2_ID

#define D4_PIN		P3_ID
#define D5_PIN		P4_ID
#define D6_PIN		P5_ID
#define D7_PIN		P6_ID

// function set config 4 bit mode

#define DL			0
#define N			1
#define F			0

// display on/off config

#define D			1
#define C			0
#define B			0

// cursor shift config

#define I_D			1
#define SH			0

#endif /* _LCD_CONFIG_H_ */
