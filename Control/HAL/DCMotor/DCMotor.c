/******************************************************************************
*
* Module: DC Motor
*
* File Name: DCMotor.c
*
* Description: Source file for the DC Motor driver
* Simple DC Motor control without PWM for window control
*
* Author: Mahmoud Abouzeid
*
*******************************************************************************/
#include "DCMotor.h"
#include "../../MCAL/GPIO/GPIO.h"

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description: Initialize both DC Motors
 * Set motor pins as outputs and initialize to STOP state
 */
void DcMotor_Init(void)
{
    /* Initialize Motor 1 pins as outputs */
    GPIO_setupPinDirection(MOTOR1_IN1_PORT, MOTOR1_IN1_PIN, pin_output);
    GPIO_setupPinDirection(MOTOR1_IN2_PORT, MOTOR1_IN2_PIN, pin_output);

    /* Initialize Motor 2 pins as outputs */
    GPIO_setupPinDirection(MOTOR2_IN1_PORT, MOTOR2_IN1_PIN, pin_output);
    GPIO_setupPinDirection(MOTOR2_IN2_PORT, MOTOR2_IN2_PIN, pin_output);
    GPIO_setupPinDirection(MOTOR2_EN_PORT, MOTOR2_EN_PIN, pin_output);

    /* Stop both motors initially */
    DcMotor1_Rotate(MOTOR_STOP);
    DcMotor2_Rotate(MOTOR_STOP);
}

/*
 * Description: Control Motor 1 rotation and direction
 * Parameters: state -> MOTOR_STOP, MOTOR_CW, or MOTOR_CCW
 */
void DcMotor1_Rotate(DcMotor_State state)
{
    switch (state)
    {
        case MOTOR_STOP:
            /* Stop motor - set both pins LOW */
            GPIO_writePin(MOTOR1_IN1_PORT, MOTOR1_IN1_PIN, LOW);
            GPIO_writePin(MOTOR1_IN2_PORT, MOTOR1_IN2_PIN, LOW);
            break;

        case MOTOR_CW:
            /* Clockwise rotation - IN1=HIGH, IN2=LOW */
            GPIO_writePin(MOTOR1_IN1_PORT, MOTOR1_IN1_PIN, HIGH);
            GPIO_writePin(MOTOR1_IN2_PORT, MOTOR1_IN2_PIN, LOW);
            break;

        case MOTOR_CCW:
            /* Counter Clockwise rotation - IN1=LOW, IN2=HIGH */
            GPIO_writePin(MOTOR1_IN1_PORT, MOTOR1_IN1_PIN, LOW);
            GPIO_writePin(MOTOR1_IN2_PORT, MOTOR1_IN2_PIN, HIGH);
            break;
    }
}

/*
 * Description: Control Motor 2 rotation and direction
 * Parameters: state -> MOTOR_STOP, MOTOR_CW, or MOTOR_CCW
 */
void DcMotor2_Rotate(DcMotor_State state)
{
    switch (state)
    {
        case MOTOR_STOP:
            /* Stop motor - disable EN pin and set both pins LOW */
            GPIO_writePin(MOTOR2_EN_PORT, MOTOR2_EN_PIN, LOW);
            GPIO_writePin(MOTOR2_IN1_PORT, MOTOR2_IN1_PIN, LOW);
            GPIO_writePin(MOTOR2_IN2_PORT, MOTOR2_IN2_PIN, LOW);
            break;

        case MOTOR_CW:
            /* Clockwise rotation - Enable EN, IN1=HIGH, IN2=LOW */
            GPIO_writePin(MOTOR2_EN_PORT, MOTOR2_EN_PIN, HIGH);
            GPIO_writePin(MOTOR2_IN1_PORT, MOTOR2_IN1_PIN, HIGH);
            GPIO_writePin(MOTOR2_IN2_PORT, MOTOR2_IN2_PIN, LOW);
            break;

        case MOTOR_CCW:
            /* Counter Clockwise rotation - Enable EN, IN1=LOW, IN2=HIGH */
            GPIO_writePin(MOTOR2_EN_PORT, MOTOR2_EN_PIN, HIGH);
            GPIO_writePin(MOTOR2_IN1_PORT, MOTOR2_IN1_PIN, LOW);
            GPIO_writePin(MOTOR2_IN2_PORT, MOTOR2_IN2_PIN, HIGH);
            break;
    }
}
