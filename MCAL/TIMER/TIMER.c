/*
 * TIMER.c
 *
 * Created on: Sep 28, 2026
 * Author: abed
 */

#include "TIMER.h"
#include "TIMER_private.h"
#include "TIMER_REG.h"
#include "BIT_MATH.h"


/* ========================================================= */
/* ===================== TIMER 0 ============================ */
/* ========================================================= */

uint8_t TIMER0_Init(uint8_t Copy_u8Mode)
{
    switch(Copy_u8Mode)
    {
        case TIMER0_NORMAL_MODE:
            CLR_BIT(TCCR0, WGM00);
            CLR_BIT(TCCR0, WGM01);
            break;

        case TIMER0_PHASE_CORRECT:
            SET_BIT(TCCR0, WGM00);
            CLR_BIT(TCCR0, WGM01);
            break;

        case TIMER0_CTC_MODE:
            CLR_BIT(TCCR0, WGM00);
            SET_BIT(TCCR0, WGM01);
            break;

        case TIMER0_FAST_PWM_MODE:
            SET_BIT(TCCR0, WGM00);
            SET_BIT(TCCR0, WGM01);
            break;

        default:
            return 1;
    }

    return 0;
}


void TIMER0_Start(uint8_t Copy_u8Prescaler)
{
    TCCR0 &= 0xF8;
    TCCR0 |= Copy_u8Prescaler;
}


void TIMER0_Stop(void)
{
    CLR_BIT(TCCR0, CS02);
    CLR_BIT(TCCR0, CS01);
    CLR_BIT(TCCR0, CS00);
}


void TIMER0_SetCounter(uint8_t Copy_u8Value)
{
    TCNT0 = Copy_u8Value;
}


uint8_t TIMER0_GetCounter(void)
{
    return TCNT0;
}


void TIMER0_SetCompareValue(uint8_t Copy_u8Value)
{
    OCR0 = Copy_u8Value;
}


void TIMER0_SetCompareOutputMode(uint8_t Copy_u8COMMode)
{
    TCCR0 &= 0xCF;
    TCCR0 |= (Copy_u8COMMode << 4);
}


void TIMER0_SetDutyCycle(uint8_t Copy_u8DutyPercent)
{
    OCR0 = ((uint16_t)Copy_u8DutyPercent * 255) / 100;
}


void TIMER0_EnableInterrupt(uint8_t Copy_u8Interrupt)
{
    if(Copy_u8Interrupt == TIMER0_COMPARE_MATCH_INT)
    {
        SET_BIT(TIMSK, OCIE0);
    }
    else if(Copy_u8Interrupt == TIMER0_OVERFLOW_INT)
    {
        SET_BIT(TIMSK, TOIE0);
    }
}


void TIMER0_DisableInterrupt(uint8_t Copy_u8Interrupt)
{
    if(Copy_u8Interrupt == TIMER0_COMPARE_MATCH_INT)
    {
        CLR_BIT(TIMSK, OCIE0);
    }
    else if(Copy_u8Interrupt == TIMER0_OVERFLOW_INT)
    {
        CLR_BIT(TIMSK, TOIE0);
    }
}


static void (*TIMER0_CompareCallback)(void) = NULL;
static void (*TIMER0_OverflowCallback)(void) = NULL;


void TIMER0_SetCompareCallback(void (*Copy_pvCallback)(void))
{
    TIMER0_CompareCallback = Copy_pvCallback;
}


void TIMER0_SetOverflowCallback(void (*Copy_pvCallback)(void))
{
    TIMER0_OverflowCallback = Copy_pvCallback;
}


void __vector_10(void) __attribute__((signal));
void __vector_11(void) __attribute__((signal));


void __vector_10(void)
{
    if(TIMER0_CompareCallback != NULL)
    {
        TIMER0_CompareCallback();
    }
}


void __vector_11(void)
{
    if(TIMER0_OverflowCallback != NULL)
    {
        TIMER0_OverflowCallback();
    }
}


void TIMER0_Delay_us(uint32_t Copy_u32Time)
{
    uint32_t NumberOfCounts;

    TIMER0_Init(TIMER0_CTC_MODE);
    TIMER0_Start(TIMER0_PRESCALER_1);

    while(Copy_u32Time > 0)
    {
        if(Copy_u32Time > 256)
        {
            NumberOfCounts = 256;
        }
        else
        {
            NumberOfCounts = Copy_u32Time;
        }

        TIMER0_SetCounter(0);
        TIMER0_SetCompareValue(NumberOfCounts - 1);

        SET_BIT(TIFR, OCF0);

        while(GET_BIT(TIFR, OCF0) == 0);

        Copy_u32Time -= NumberOfCounts;
    }

    TIMER0_Stop();
}


void TIMER0_Delay_ms(uint32_t Copy_u32Time)
{
    TIMER0_Delay_us(Copy_u32Time * 1000);
}


/* ========================================================= */
/* ===================== TIMER 1 ============================ */
/* ========================================================= */

uint8_t TIMER1_Init(uint8_t Copy_u8Mode)
{
    switch(Copy_u8Mode)
    {
        case TIMER1_NORMAL_MODE:

            CLR_BIT(TCCR1A, WGM10);
            CLR_BIT(TCCR1A, WGM11);
            CLR_BIT(TCCR1B, WGM12);
            CLR_BIT(TCCR1B, WGM13);

            break;


        case TIMER1_CTC_MODE:

            CLR_BIT(TCCR1A, WGM10);
            CLR_BIT(TCCR1A, WGM11);
            SET_BIT(TCCR1B, WGM12);
            CLR_BIT(TCCR1B, WGM13);

            break;


        default:
            return 1;
    }

    return 0;
}


void TIMER1_Start(uint8_t Copy_u8Prescaler)
{
    TCCR1B &= 0xF8;
    TCCR1B |= Copy_u8Prescaler;
}


void TIMER1_Stop(void)
{
    CLR_BIT(TCCR1B, CS12);
    CLR_BIT(TCCR1B, CS11);
    CLR_BIT(TCCR1B, CS10);
}


void TIMER1_SetCounter(uint16_t Copy_u16Value)
{
    TCNT1H = (uint8_t)(Copy_u16Value >> 8);
    TCNT1L = (uint8_t)(Copy_u16Value);
}


uint16_t TIMER1_GetCounter(void)
{
    uint16_t Value;

    Value = TCNT1L;
    Value |= ((uint16_t)TCNT1H << 8);

    return Value;
}


void TIMER1_SetCompareAValue(uint16_t Copy_u16Value)
{
    OCR1AH = (uint8_t)(Copy_u16Value >> 8);
    OCR1AL = (uint8_t)(Copy_u16Value);
}


uint16_t TIMER1_GetCompareAValue(void)
{
    uint16_t Value;

    Value = OCR1AL;
    Value |= ((uint16_t)OCR1AH << 8);

    return Value;
}


void TIMER1_SetCompareBValue(uint16_t Copy_u16Value)
{
    OCR1BH = (uint8_t)(Copy_u16Value >> 8);
    OCR1BL = (uint8_t)(Copy_u16Value);
}


/* ================= TIMER 1 OC1A OUTPUT MODE ================= */

void TIMER1_SetCompareAOutputMode(uint8_t Copy_u8COMMode)
{
    switch(Copy_u8COMMode)
    {
        case TIMER1_OC1A_NORMAL:

            CLR_BIT(TCCR1A, 6);
            CLR_BIT(TCCR1A, 7);

            break;


        case TIMER1_OC1A_TOGGLE:

            SET_BIT(TCCR1A, 6);
            CLR_BIT(TCCR1A, 7);

            break;


        case TIMER1_OC1A_CLEAR:

            CLR_BIT(TCCR1A, 6);
            SET_BIT(TCCR1A, 7);

            break;


        case TIMER1_OC1A_SET:

            SET_BIT(TCCR1A, 6);
            SET_BIT(TCCR1A, 7);

            break;
    }
}


void TIMER1_EnableInterrupt(uint8_t Copy_u8Interrupt)
{
    if(Copy_u8Interrupt == TIMER1_COMPARE_A_INT)
    {
        SET_BIT(TIMSK, OCIE1A);
    }
    else if(Copy_u8Interrupt == TIMER1_COMPARE_B_INT)
    {
        SET_BIT(TIMSK, OCIE1B);
    }
    else if(Copy_u8Interrupt == TIMER1_OVERFLOW_INT)
    {
        SET_BIT(TIMSK, TOIE1);
    }
}


void TIMER1_DisableInterrupt(uint8_t Copy_u8Interrupt)
{
    if(Copy_u8Interrupt == TIMER1_COMPARE_A_INT)
    {
        CLR_BIT(TIMSK, OCIE1A);
    }
    else if(Copy_u8Interrupt == TIMER1_COMPARE_B_INT)
    {
        CLR_BIT(TIMSK, OCIE1B);
    }
    else if(Copy_u8Interrupt == TIMER1_OVERFLOW_INT)
    {
        CLR_BIT(TIMSK, TOIE1);
    }
}


/* ================= TIMER 1 CALLBACKS ================= */

static void (*TIMER1_CompareACallback)(void) = NULL;
static void (*TIMER1_CompareBCallback)(void) = NULL;
static void (*TIMER1_OverflowCallback)(void) = NULL;


void TIMER1_SetCompareACallback(void (*Copy_pvCallback)(void))
{
    TIMER1_CompareACallback = Copy_pvCallback;
}


void TIMER1_SetCompareBCallback(void (*Copy_pvCallback)(void))
{
    TIMER1_CompareBCallback = Copy_pvCallback;
}


void TIMER1_SetOverflowCallback(void (*Copy_pvCallback)(void))
{
    TIMER1_OverflowCallback = Copy_pvCallback;
}


/* ================= TIMER 1 INTERRUPT VECTORS ================= */

void __vector_7(void) __attribute__((signal));
void __vector_8(void) __attribute__((signal));
void __vector_9(void) __attribute__((signal));


void __vector_7(void)
{
    if(TIMER1_CompareACallback != NULL)
    {
        TIMER1_CompareACallback();
    }
}


void __vector_8(void)
{
    if(TIMER1_CompareBCallback != NULL)
    {
        TIMER1_CompareBCallback();
    }
}


void __vector_9(void)
{
    if(TIMER1_OverflowCallback != NULL)
    {
        TIMER1_OverflowCallback();
    }
}


/* ================= TIMER 1 DELAY ================= */

void TIMER1_Delay_us(uint32_t Copy_u32Time)
{
    uint32_t NumberOfCounts;

    TIMER1_Init(TIMER1_CTC_MODE);
    TIMER1_Start(TIMER1_PRESCALER_1);

    while(Copy_u32Time > 0)
    {
        if(Copy_u32Time > 65536UL)
        {
            NumberOfCounts = 65536UL;
        }
        else
        {
            NumberOfCounts = Copy_u32Time;
        }

        TIMER1_SetCounter(0);
        TIMER1_SetCompareAValue((uint16_t)(NumberOfCounts - 1));

        SET_BIT(TIFR, OCF1A);

        while(GET_BIT(TIFR, OCF1A) == 0);

        Copy_u32Time -= NumberOfCounts;
    }

    TIMER1_Stop();
}


void TIMER1_Delay_ms(uint32_t Copy_u32Time)
{
    TIMER1_Delay_us(Copy_u32Time * 1000UL);
}

/* ================= TIMER 1 CAPTURE ================= */

void TIMER1_InputCaptureInit(void)
{
    TCCR1A = 0;
    TCCR1B = 0;

    TCNT1H = 0;
    TCNT1L = 0;

    TCCR1B |= (1 << ICNC1);
    TCCR1B |= (1 << ICES1);
    TCCR1B |= (1 << CS11);

    TIMSK |= (1 << TICIE1);
}

uint16_t TIMER1_GetCaptureValue(void)
{
    uint8_t low;
    uint8_t high;

    low = ICR1L;
    high = ICR1H;

    return ((uint16_t)high << 8) | low;
}

void TIMER1_SetCaptureEdge(uint8_t edge)
{
    if (edge == TIMER1_CAPTURE_RISING)
    {
        TCCR1B |= (1 << ICES1);
    }
    else
    {
        TCCR1B &= ~(1 << ICES1);
    }
}

void TIMER1_EnableCaptureInterrupt(void)
{
    TIMSK |= (1 << TICIE1);
}

void TIMER1_DisableCaptureInterrupt(void)
{
    TIMSK &= ~(1 << TICIE1);
}
