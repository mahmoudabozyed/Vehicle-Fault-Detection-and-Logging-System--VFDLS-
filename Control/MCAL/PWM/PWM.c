/******************************************************************************
 *
 * Module: PWM
 *
 * File Name: pwm.c
 *
 * Description: Source file for the PWM driver
 *
 * Author: Mahmoud Abouzied
 *
 *******************************************************************************/

#include "PWM.h"
#include <avr/io.h>
#include "../../MCAL/GPIO/GPIO.h"

/* Motor 1 PWM - Timer0 */
void PWM_Timer0_Start(uint8 duty_cycle)
{
    /* Configure OC0 (PB3) as output pin for PWM - Motor 1 Enable */
    GPIO_setupPinDirection(PORTB_ID, PIN3_ID, pin_output);

    /* Set Timer0 initial value to 0 */
    TCNT0 = 0;

    /* Calculate compare value based on duty cycle percentage */
    OCR0 = (uint8)(((uint16)duty_cycle * 255) / 100);

    /* Configure Timer0 in Fast PWM mode with non-inverting output */
    TCCR0 = (1 << WGM00) | (1 << WGM01) |  /* Fast PWM Mode */
            (1 << COM01) |                  /* Non-inverting mode */
            (1 << CS01) | (1 << CS00);      /* Prescaler = F_CPU/64 */
}

/* Motor 2 PWM - Timer2 */
void PWM_Timer2_Start(uint8 duty_cycle)
{
    /* Configure OC2 (PB7) as output pin for PWM - Motor 2 Enable */
    GPIO_setupPinDirection(PORTB_ID, PIN7_ID, pin_output);

    /* Set Timer2 initial value to 0 */
    TCNT2 = 0;

    /* Calculate compare value based on duty cycle percentage */
    OCR2 = (uint8)(((uint16)duty_cycle * 255) / 100);

    /* Configure Timer2 in Fast PWM mode with non-inverting output */
    TCCR2 = (1 << WGM20) | (1 << WGM21) |  /* Fast PWM Mode */
            (1 << COM21) |                  /* Non-inverting mode */
            (1 << CS21) | (1 << CS20);      /* Prescaler = F_CPU/64 */
}
