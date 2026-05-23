/******************************************************************************
 *
 * Module: LM35
 *
 * File Name: LM35.h
 *
 * Description: Source file for the LM35 driver
 *
 * Author: Mahmoud Abouzied
 *
 *******************************************************************************/

/******************************************************************************
 *
 * Module: LM35
 *
 * File Name: LM35.c
 *
 * Description: Source file for the LM35 Temperature Sensor driver
 *
 * Author: Mahmoud Abouzied
 *
 *******************************************************************************/

#include "LM35.h"
#include "../../MCAL/ADC/ADC.h"
#include <util/delay.h>

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description :
 * Function to measure temperature from LM35 sensor using ADC channel
 * Returns: Temperature value in Celsius (0 to 150°C)
 */
uint8 LM35_getTemperature(void)
{
    uint8 temp_value = 0;
    uint16 adc_digital_value = 0;

    /* Small delay to allow ADC to settle */
    _delay_ms(10);
    
    /* Read the analog value from LM35 sensor */
    adc_digital_value = ADC_readChannel(SENSOR_CHANNEL_ID);

    /*
     * Calculate temperature in Celsius:
     * LM35 output: 10mV per °C (0.01V/°C)
     * For ADC with 5V reference and 10-bit resolution (0-1023):
     * ADC_Step_Size = 5V / 1024 ≈ 4.88mV per step
     *
     * Temperature = (ADC_Value * ADC_Step_Size) / (10mV/°C)
     *             = (ADC_Value * 5 / 1024) / 0.01
     *             = (ADC_Value * 5 * 100) / 1024
     *             = (ADC_Value * 500) / 1024
     * 
     * Simplified: temp = (adc_value * 500) / 1024
     */
    
    /* Check if ADC is reading actual values */
    if(adc_digital_value > 0)
    {
        /* Method 1: Simple division */
        temp_value = (uint8)(((uint32)adc_digital_value * 500) / 1024);
        
        /* Method 2: More precise calculation for debugging */
        /* temp_value = (uint8)(((uint32)adc_digital_value * 5) / 10); */
    }

    return temp_value;
}
