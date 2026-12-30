/*
 * TIMER_private.h
 *
 *  Created on: Sep 28, 2026
 *      Author: abed
 */


#ifndef TIMER_TIMER_PRIVATE_H_
#define TIMER_TIMER_PRIVATE_H_


/* ================= TIMER 0 BITS ================= */

#define FOC0    7
#define WGM00   6
#define COM01   5
#define COM00   4
#define WGM01   3
#define CS02    2
#define CS01    1
#define CS00    0


/* ================= TIMER 1A BITS ================= */

#define COM1A1  7
#define COM1A0  6
#define COM1B1  5
#define COM1B0  4
#define FOC1A   3
#define FOC1B   2
#define WGM11   1
#define WGM10   0


/* ================= TIMER 1B BITS ================= */

#define ICNC1   7
#define ICES1   6
#define WGM13   4
#define WGM12   3
#define CS12    2
#define CS11    1
#define CS10    0


/* ================= TIMER 2 BITS ================= */

#define FOC2    7
#define WGM20   6
#define COM21   5
#define COM20   4
#define WGM21   3
#define CS22    2
#define CS21    1
#define CS20    0


/* ================= TIMSK BITS ================= */

#define OCIE2   7
#define TOIE2   6

#define TICIE1  5
#define OCIE1A  4
#define OCIE1B  3
#define TOIE1   2

#define OCIE0   1
#define TOIE0   0


/* ================= TIFR BITS ================= */

#define OCF2    7
#define TOV2    6

#define ICF1    5
#define OCF1A   4
#define OCF1B   3
#define TOV1    2

#define OCF0    1
#define TOV0    0


/* ================= TIMER 0 MODES ================= */

#define TIMER0_NORMAL_MODE          0
#define TIMER0_PHASE_CORRECT_MODE   1
#define TIMER0_CTC_MODE             2
#define TIMER0_FAST_PWM_MODE        3


/* ================= TIMER 2 MODES ================= */

#define TIMER2_NORMAL_MODE          0
#define TIMER2_PHASE_CORRECT_MODE   1
#define TIMER2_CTC_MODE             2
#define TIMER2_FAST_PWM_MODE        3


/* ================= TIMER STATES ================= */

#define TIMER_STOPPED               0
#define TIMER_RUNNING               1


#endif /* TIMER_TIMER_PRIVATE_H_ */
