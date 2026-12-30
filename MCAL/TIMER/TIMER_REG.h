/*
 * TIMER_REG.h
 *
 *  Created on: Sep 28, 2026
 *      Author: abed
 */

#ifndef TIMER_REG_H_
#define TIMER_REG_H_

/* ================= TIMER 0 ================= */

#define TCCR0   (*(volatile uint8_t*)0x53)
#define TCNT0   (*(volatile uint8_t*)0x52)
#define OCR0    (*(volatile uint8_t*)0x5C)

/* ================= TIMER 1 ================= */

#define TCCR1A  (*(volatile uint8_t*)0x4F)
#define TCCR1B  (*(volatile uint8_t*)0x4E)

#define TCNT1H  (*(volatile uint8_t*)0x4D)
#define TCNT1L  (*(volatile uint8_t*)0x4C)

#define OCR1AH  (*(volatile uint8_t*)0x4B)
#define OCR1AL  (*(volatile uint8_t*)0x4A)

#define OCR1BH  (*(volatile uint8_t*)0x49)
#define OCR1BL  (*(volatile uint8_t*)0x48)

#define ICR1H   (*(volatile uint8_t*)0x47)
#define ICR1L   (*(volatile uint8_t*)0x46)

/* ================= TIMER 2 ================= */

#define TCCR2   (*(volatile uint8_t*)0x45)
#define TCNT2   (*(volatile uint8_t*)0x44)
#define OCR2    (*(volatile uint8_t*)0x43)

/* ================= INTERRUPTS ================= */

#define TIMSK   (*(volatile uint8_t*)0x59)
#define TIFR    (*(volatile uint8_t*)0x58)

/* ===================== TIMER 1 ============================ */
/* ========================================================= */

/* ================= TIMER 1 MODES ================= */

#define TIMER1_NORMAL_MODE        0
#define TIMER1_CTC_MODE           1

/* ================= TIMER 1 PRESCALER ================= */

#define TIMER1_NO_CLOCK           0
#define TIMER1_PRESCALER_1        1
#define TIMER1_PRESCALER_8        2
#define TIMER1_PRESCALER_64       3
#define TIMER1_PRESCALER_256      4
#define TIMER1_PRESCALER_1024     5

/* ================= TIMER 1 INTERRUPTS ================= */

#define TIMER1_COMPARE_A_INT      0
#define TIMER1_COMPARE_B_INT      1
#define TIMER1_OVERFLOW_INT       2

/* ================= TIMER 1 FUNCTIONS ================= */

uint8_t TIMER1_Init(uint8_t Copy_u8Mode);

void TIMER1_Start(uint8_t Copy_u8Prescaler);
void TIMER1_Stop(void);

void TIMER1_SetCounter(uint16_t Copy_u16Value);
uint16_t TIMER1_GetCounter(void);

void TIMER1_SetCompareAValue(uint16_t Copy_u16Value);
uint16_t TIMER1_GetCompareAValue(void);

void TIMER1_SetCompareBValue(uint16_t Copy_u16Value);

void TIMER1_EnableInterrupt(uint8_t Copy_u8Interrupt);
void TIMER1_DisableInterrupt(uint8_t Copy_u8Interrupt);

void TIMER1_SetCompareACallback(void (*Copy_pvCallback)(void));
void TIMER1_SetCompareBCallback(void (*Copy_pvCallback)(void));
void TIMER1_SetOverflowCallback(void (*Copy_pvCallback)(void));

void TIMER1_Delay_us(uint32_t Copy_u32Time);
void TIMER1_Delay_ms(uint32_t Copy_u32Time);

#endif
