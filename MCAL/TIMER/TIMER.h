/*
 * TIMER.h
 *
 *  Created on: Sep 28, 2026
 *      Author: abed
 */

#ifndef TIMER_H_
#define TIMER_H_

#include "STD_TYPES.h"

/* ================= TIMER 0 MODES ================= */

#define TIMER0_NORMAL_MODE       0
#define TIMER0_PHASE_CORRECT     1
#define TIMER0_CTC_MODE          2
#define TIMER0_FAST_PWM_MODE     3

/* ================= TIMER 0 PRESCALER ================= */

#define TIMER0_NO_CLOCK          0
#define TIMER0_PRESCALER_1       1
#define TIMER0_PRESCALER_8       2
#define TIMER0_PRESCALER_64      3
#define TIMER0_PRESCALER_256     4
#define TIMER0_PRESCALER_1024    5
#define TIMER0_EXT_FALLING       6
#define TIMER0_EXT_RISING        7



/* ================= TIMER 0 INTERRUPTS ================= */

#define TIMER0_COMPARE_MATCH_INT     0
#define TIMER0_OVERFLOW_INT          1

/* ================= TIMER 0 FUNCTIONS ================= */

uint8_t TIMER0_Init(uint8_t Copy_u8Mode);          /* returns 0 = OK, 1 = invalid mode */
void    TIMER0_Start(uint8_t Copy_u8Prescaler);
void    TIMER0_Stop(void);

void    TIMER0_SetCounter(uint8_t Copy_u8Value);
uint8_t TIMER0_GetCounter(void);
void    TIMER0_SetCompareValue(uint8_t Copy_u8Value);

void    TIMER0_SetCompareOutputMode(uint8_t Copy_u8COMMode);
void    TIMER0_SetDutyCycle(uint8_t Copy_u8DutyPercent);   /* Fast PWM, 0..100 % */

void    TIMER0_EnableInterrupt(uint8_t Copy_u8Interrupt);
void    TIMER0_DisableInterrupt(uint8_t Copy_u8Interrupt);

uint8_t TIMER0_GetFlag(uint8_t Copy_u8Flag);
void    TIMER0_ClearFlag(uint8_t Copy_u8Flag);

void    TIMER0_SetCompareCallback(void (*Copy_pvCallback)(void));
void    TIMER0_SetOverflowCallback(void (*Copy_pvCallback)(void));

/* ================= TIMER delay ================= */

void TIMER0_Delay_us(uint32_t Copy_u32Time);
void TIMER0_Delay_ms(uint32_t Copy_u32Time);

/* ================= TIMER 1 ======================= */
/* ================================================= */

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

/* ================= TIMER 1 OC1A MODES ================= */

#define TIMER1_OC1A_NORMAL        0
#define TIMER1_OC1A_TOGGLE        1
#define TIMER1_OC1A_CLEAR         2
#define TIMER1_OC1A_SET           3

/* ================= TIMER 1 CAPTURE ================= */

#define TIMER1_CAPTURE_RISING  1
#define TIMER1_CAPTURE_FALLING 0

/* ================= TIMER 1 FUNCTIONS ================= */

uint8_t TIMER1_Init(uint8_t Copy_u8Mode);

void TIMER1_Start(uint8_t Copy_u8Prescaler);
void TIMER1_Stop(void);

void TIMER1_SetCounter(uint16_t Copy_u16Value);
uint16_t TIMER1_GetCounter(void);

void TIMER1_SetCompareAValue(uint16_t Copy_u16Value);
uint16_t TIMER1_GetCompareAValue(void);

void TIMER1_SetCompareBValue(uint16_t Copy_u16Value);

void TIMER1_SetCompareAOutputMode(uint8_t Copy_u8COMMode);

void TIMER1_EnableInterrupt(uint8_t Copy_u8Interrupt);
void TIMER1_DisableInterrupt(uint8_t Copy_u8Interrupt);

void TIMER1_SetCompareACallback(void (*Copy_pvCallback)(void));
void TIMER1_SetCompareBCallback(void (*Copy_pvCallback)(void));
void TIMER1_SetOverflowCallback(void (*Copy_pvCallback)(void));

/* ================= TIMER 1 DELAY ================= */

void TIMER1_Delay_us(uint32_t Copy_u32Time);
void TIMER1_Delay_ms(uint32_t Copy_u32Time);

/* ================= TIMER 1 CAPTURE ================= */

void TIMER1_InputCaptureInit(void);
uint16_t TIMER1_GetCaptureValue(void);
void TIMER1_SetCaptureEdge(uint8_t edge);
void TIMER1_EnableCaptureInterrupt(void);
void TIMER1_DisableCaptureInterrupt(void);



#endif
