/******************************************************************************
 *
 * Module: ADC
 *
 * File Name: ADC.c
 *
 * Description: source file for the ATmega16 ADC driver
 *
 * Author: Mahmoud Abouzeid
 *
 *******************************************************************************/

#include "../../MCAL/GPIO/GPIO.h"
#include "../../MCAL/GPIO/common_macros.h"
#include "avr/io.h"
#include "ADC.h"
#include <util/delay.h>

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description :
 * Function responsible for initialize the ADC driver.
 */
void ADC_init(const ADC_ConfigType *Config_Ptr)
{
    /* Clear ADMUX */
    ADMUX = 0;
    
    /* Configure reference voltage */
    ADMUX |= ((Config_Ptr->ref_volt) << 6);
    
    /* Right adjust result (ADLAR = 0 for 10-bit ADC) */
    CLEAR_BIT(ADMUX, ADLAR);
    
    /* Enable ADC */
    SET_BIT(ADCSRA, ADEN);
    
    /* Configure prescaler */
    ADCSRA = (ADCSRA & 0xF8) | (Config_Ptr->prescaler);
}

/*
 * Description :
 * Function responsible for read analog data from a certain ADC channel
 * and convert it to digital using the ADC driver.
 */
uint16 ADC_readChannel(uint8 channel_num)
{
    uint16 result = 0;
    
    /* Clear the channel selection bits and set the new channel */
    ADMUX = (ADMUX & 0xE0) | (channel_num & 0x07);
    
    /* Small delay to allow channel to settle */
    _delay_us(50);
    
    /* Start conversion */
    SET_BIT(ADCSRA, ADSC);
    
    /* Wait for conversion to complete */
    while(BIT_IS_CLEAR(ADCSRA, ADIF));
    
    /* Clear the interrupt flag */
    SET_BIT(ADCSRA, ADIF);
    
    /* Read low register first (important for 10-bit left adjust) */
    result = (uint16)ADCL;
    result |= ((uint16)ADCH << 8);

    return result;
}
