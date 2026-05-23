/******************************************************************************
*
* Module: DC Motor
*
* File Name: DCMotor.h
*
* Description: Header file for the DC Motor driver
*
* Author: Mahmoud Abouzeid
*
*******************************************************************************/

#ifndef DCMOTOR_H_
#define DCMOTOR_H_

#include "../../MCAL/GPIO/GPIO.h"

/*******************************************************************************
 *                                Definitions                                  *
 *******************************************************************************/

/* DC Motor 1 Pins */
#define MOTOR1_IN1_PORT             PORTB_ID
#define MOTOR1_IN1_PIN              PIN0_ID
#define MOTOR1_IN2_PORT             PORTB_ID
#define MOTOR1_IN2_PIN              PIN1_ID

/* DC Motor 2 Pins */
#define MOTOR2_IN1_PORT             PORTB_ID
#define MOTOR2_IN1_PIN              PIN2_ID   /* PB2 - IN3 */
#define MOTOR2_IN2_PORT             PORTB_ID
#define MOTOR2_IN2_PIN              PIN4_ID   /* PB4 - IN4 */
#define MOTOR2_EN_PORT              PORTD_ID
#define MOTOR2_EN_PIN               PIN7_ID   /* PD7 - EN2 */

/* Motor rotation states */
typedef enum
{
    MOTOR_STOP,   /* Stop the motor */
    MOTOR_CW,     /* Clockwise rotation */
    MOTOR_CCW     /* Counter Clockwise rotation */
} DcMotor_State;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description: Initialize both DC Motors
 */
void DcMotor_Init(void);

/*
 * Description: Control Motor 1 rotation and direction
 * Parameters: state -> MOTOR_STOP, MOTOR_CW, or MOTOR_CCW
 */
void DcMotor1_Rotate(DcMotor_State state);

/*
 * Description: Control Motor 2 rotation and direction
 * Parameters: state -> MOTOR_STOP, MOTOR_CW, or MOTOR_CCW
 */
void DcMotor2_Rotate(DcMotor_State state);

#endif /* DCMOTOR_H_ */
