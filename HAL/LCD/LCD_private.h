/*
 * LCD_private.h
 *
 *  Created on: Sep 5, 2026
 *      Author: abed
 */
#ifndef _LCD_PRIVATE_H_
#define _LCD_PRIVATE_H_

void send_data(const uint8_t data);
void send_cmd(const uint8_t instruction);

#define FS(DL, N, F)			(0x20 | (DL << 4) | (N << 3) | (F << 2))
#define DISP_ON_OFF(D, C, B)	(0x08 | (D << 2) | (C << 1) | (B << 0))
#define ENTRY_MODE(I_D, SH)		(0x04 | (I_D << 1) | (SH << 0))

#endif /* _LCD_PRIVATE_H_ */
