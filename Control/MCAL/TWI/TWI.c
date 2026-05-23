/******************************************************************************
 *
 * Module: TWI(I2C)
 *
 * File Name: TWI.c
 *
 * Description: Source file for the TWI(I2C) AVR driver
 *
 * Author: Mahmoud Abouzeid
 *
 *******************************************************************************/

#include "TWI.h"
#include "../../MCAL/GPIO/common_macros.h"
#include <avr/io.h>

/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

void TWI_init(const TWI_ConfigType * Config_Ptr)
{
    uint8 twbr_value;

    /* Check if configuration pointer is NULL */
    if(Config_Ptr == NULL){
        return;
    }

    /* Calculate TWBR value for standard bit rates */
    switch(Config_Ptr->bit_rate)
    {
        case TWI_BIT_RATE_100K:
            /* For 100Kbps with F_CPU=8MHz and prescaler=1 */
            TWBR = 0x20;   /* 32 decimal */
            TWSR = 0x00;   /* Prescaler = 1 */
            break;

        case TWI_BIT_RATE_400K:
            /* For 400Kbps with F_CPU=8MHz and prescaler=1 */
            TWBR = 0x02;   /* 2 decimal */
            TWSR = 0x00;   /* Prescaler = 1 */
            break;

        default:
            /* Default to 100Kbps if unknown bit rate */
            TWBR = 0x20;
            TWSR = 0x00;
            break;
    }

    /* Set this device address if it will act as slave */
    /* Shift address left by 1 to make room for GC bit */
    TWAR = (Config_Ptr->address << 1);

    /* Enable TWI Module */
    TWCR = (1 << TWEN);
}

void TWI_start(void)
{
    /*
     * Clear the TWINT flag before sending the start bit TWINT=1
     * send the start bit by TWSTA=1
     * Enable TWI Module TWEN=1
     */
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);

    /* Wait for TWINT flag set in TWCR Register (start bit is send successfully) */
    while(BIT_IS_CLEAR(TWCR, TWINT));
}

void TWI_stop(void)
{
    /*
     * Clear the TWINT flag before sending the stop bit TWINT=1
     * send the stop bit by TWSTO=1
     * Enable TWI Module TWEN=1
     */
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

void TWI_writeByte(uint8 data)
{
    /* Put data On TWI data Register */
    TWDR = data;
    /*
     * Clear the TWINT flag before sending the data TWINT=1
     * Enable TWI Module TWEN=1
     */
    TWCR = (1 << TWINT) | (1 << TWEN);
    /* Wait for TWINT flag set in TWCR Register(data is send successfully) */
    while(BIT_IS_CLEAR(TWCR, TWINT));
}

uint8 TWI_readByteWithACK(void)
{
    /*
     * Clear the TWINT flag before reading the data TWINT=1
     * Enable sending ACK after reading or receiving data TWEA=1
     * Enable TWI Module TWEN=1
     */
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    /* Wait for TWINT flag set in TWCR Register (data received successfully) */
    while(BIT_IS_CLEAR(TWCR, TWINT));
    /* Read Data */
    return TWDR;
}

uint8 TWI_readByteWithNACK(void)
{
    /*
     * Clear the TWINT flag before reading the data TWINT=1
     * Enable TWI Module TWEN=1
     */
    TWCR = (1 << TWINT) | (1 << TWEN);
    /* Wait for TWINT flag set in TWCR Register (data received successfully) */
    while(BIT_IS_CLEAR(TWCR, TWINT));
    /* Read Data */
    return TWDR;
}

uint8 TWI_getStatus(void)
{
    uint8 status;
    /* masking to eliminate first 3 bits and get the last 5 bits (status bits) */
    status = TWSR & 0xF8;
    return status;
}
