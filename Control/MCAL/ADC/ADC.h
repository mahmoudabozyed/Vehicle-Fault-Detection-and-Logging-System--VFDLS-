/******************************************************************************
 *
 * Module: ADC
 *
 * File Name: ADC.h
 *
 * Description: header file for the ATmega16 ADC driver
 *
 * Author: Mahmoud Abouzeid
 *
 *******************************************************************************/

#ifndef ADC_H_
#define ADC_H_

#include "../../MCAL/GPIO/std_type.h"

/*******************************************************************************
 *                              Types Declaration                              *
 *******************************************************************************/

/* Enum for ADC Reference Voltage */
typedef enum {
    ADC_REF_AREF,       /* AREF, Internal Vref turned off */
    ADC_REF_AVCC,       /* AVCC with external capacitor at AREF pin */
    ADC_REF_INTERNAL    /* Internal 2.56V Voltage Reference with external capacitor at AREF pin */
} ADC_ReferenceVolatge;

/* Enum for ADC Prescaler */
typedef enum {
    ADC_PRESCALER_2 = 1,
    ADC_PRESCALER_4,
    ADC_PRESCALER_8,
    ADC_PRESCALER_16,
    ADC_PRESCALER_32,
    ADC_PRESCALER_64,
    ADC_PRESCALER_128
} ADC_Prescaler;

/* Configuration Structure for ADC */
typedef struct {
    ADC_ReferenceVolatge ref_volt;
    ADC_Prescaler prescaler;
} ADC_ConfigType;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description :
 * Function responsible for initialize the ADC driver.
 */
void ADC_init(const ADC_ConfigType *Config_Ptr);

/*
 * Description :
 * Function responsible for read analog data from a certain ADC channel
 * and convert it to digital using the ADC driver.
 */
uint16 ADC_readChannel(uint8 channel_num);

#endif /* ADC_H_ */
