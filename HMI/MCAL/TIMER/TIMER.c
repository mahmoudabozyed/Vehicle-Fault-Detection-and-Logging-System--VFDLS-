/******************************************************************************
 *
 * Module: TIMER
 *
 * File Name: TIMER.c
 *
 * Description: Source file for the TIMER AVR driver
 *
 * Author: Mahmoud Abouzeid
 *
 *******************************************************************************/
#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static volatile void (*g_callBackPtr0)(void) = NULL;
static volatile void (*g_callBackPtr1)(void) = NULL;
static volatile void (*g_callBackPtr2)(void) = NULL;

/*---------------- ISR SECTION ----------------*/
ISR(TIMER0_OVF_vect) {
	if (g_callBackPtr0)
		(*g_callBackPtr0)();
}
ISR(TIMER0_COMP_vect) {
	if (g_callBackPtr0)
		(*g_callBackPtr0)();
}

ISR(TIMER1_OVF_vect) {
	if (g_callBackPtr1)
		(*g_callBackPtr1)();
}
ISR(TIMER1_COMPA_vect) {
	if (g_callBackPtr1)
		(*g_callBackPtr1)();
}

ISR(TIMER2_OVF_vect) {
	if (g_callBackPtr2)
		(*g_callBackPtr2)();
}
ISR(TIMER2_COMP_vect) {
	if (g_callBackPtr2)
		(*g_callBackPtr2)();
}

/*---------------- INIT FUNCTION ----------------*/
void Timer_init(const Timer_ConfigType *Config_Ptr) {
	switch (Config_Ptr->timer_ID) {
	case TIMER0:
		TCNT0 = Config_Ptr->timer_InitialValue;
		OCR0 = Config_Ptr->timer_compare_MatchValue;
		TCCR0 = (1 << FOC0);

		if (Config_Ptr->timer_mode == NORMAL_mode) {
			TCCR0 &= ~(1 << WGM01);
			TIMSK |= (1 << TOIE0);
		} else if (Config_Ptr->timer_mode == CTC_mode) {
			TCCR0 |= (1 << WGM01);
			TIMSK |= (1 << OCIE0);
		}

		TCCR0 = (TCCR0 & 0xF8) | (Config_Ptr->timer_clock);
		break;

	case TIMER1:
		TCNT1 = Config_Ptr->timer_InitialValue;
		OCR1A = Config_Ptr->timer_compare_MatchValue;
		TCCR1A = (1 << FOC1A);

		if (Config_Ptr->timer_mode == NORMAL_mode) {
			TCCR1B &= ~(1 << WGM12);
			TIMSK |= (1 << TOIE1);
		} else if (Config_Ptr->timer_mode == CTC_mode) {
			TCCR1B |= (1 << WGM12);
			TIMSK |= (1 << OCIE1A);
		}

		TCCR1B = (TCCR1B & 0xF8) | (Config_Ptr->timer_clock);
		break;

	case TIMER2:
		TCNT2 = Config_Ptr->timer_InitialValue;
		OCR2 = Config_Ptr->timer_compare_MatchValue;
		TCCR2 = (1 << FOC2);

		if (Config_Ptr->timer_mode == NORMAL_mode) {
			TCCR2 &= ~(1 << WGM21);
			TIMSK |= (1 << TOIE2);
		} else if (Config_Ptr->timer_mode == CTC_mode) {
			TCCR2 |= (1 << WGM21);
			TIMSK |= (1 << OCIE2);
		}

		TCCR2 = (TCCR2 & 0xF8) | (Config_Ptr->timer_clock);
		break;
	}
	SREG |= (1 << 7); // Enable global interrupt
}

/*---------------- DEINIT FUNCTION ----------------*/
void Timer_deInit(Timer_ID_Type timer_type) {
	switch (timer_type) {
	case TIMER0:
		TCCR0 = 0;
		TCNT0 = 0;
		OCR0 = 0;
		TIMSK &= ~((1 << TOIE0) | (1 << OCIE0));
		break;
	case TIMER1:
		TCCR1A = 0;
		TCCR1B = 0;
		TCNT1 = 0;
		OCR1A = 0;
		TIMSK &= ~((1 << TOIE1) | (1 << OCIE1A));
		break;
	case TIMER2:
		TCCR2 = 0;
		TCNT2 = 0;
		OCR2 = 0;
		TIMSK &= ~((1 << TOIE2) | (1 << OCIE2));
		break;
	}
}

/*---------------- CALLBACK FUNCTION ----------------*/
void Timer_setCallBack(void (*a_ptr)(void), Timer_ID_Type a_timer_ID) {
	switch (a_timer_ID) {
	case TIMER0:
		g_callBackPtr0 = a_ptr;
		break;
	case TIMER1:
		g_callBackPtr1 = a_ptr;
		break;
	case TIMER2:
		g_callBackPtr2 = a_ptr;
		break;
	}
}
