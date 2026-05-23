/******************************************************************************
*
* Module: PWM
*
* File Name: pwm.h
*
* Description: Source file for the PWM driver
*
* Author: Mahmoud Abouzied
*
*******************************************************************************/

#ifndef PWM_H_
#define PWM_H_

#include "../../MCAL/GPIO/std_type.h"

#define PWM_MAX_VALUE 255u

/* PWM Functions for both motors */
void PWM_Timer0_Start(uint8 duty_cycle);  /* Motor 1 - OC0 (PB3) */
void PWM_Timer2_Start(uint8 duty_cycle);  /* Motor 2 - OC2 (PB7) */

#endif /* PWM_H_ */
