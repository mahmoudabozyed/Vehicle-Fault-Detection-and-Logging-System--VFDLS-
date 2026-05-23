/******************************************************************************
 *
 * Module: TWI (I2C)
 *
 * File Name: twi.h
 *
 * Description: Header file for the TWI (I2C) AVR driver
 *
 * Author: Mohamed Tarek
 *
 *******************************************************************************/

#ifndef TWI_H_
#define TWI_H_

#include "../../MCAL/GPIO/std_type.h"

/*******************************************************************************
 *                                Definitions                                  *
 *******************************************************************************/

/* I2C Status Bits in the TWSR Register */
#define TWI_START         0x08 /* start has been sent */
#define TWI_REP_START     0x10 /* repeated start */
#define TWI_MT_SLA_W_ACK  0x18 /* Master transmit (slave address + Write request) with ACK */
#define TWI_MT_SLA_R_ACK  0x40 /* Master transmit (slave address + Read request) with ACK */
#define TWI_MT_DATA_ACK   0x28 /* Master transmit data with ACK */
#define TWI_MR_DATA_ACK   0x50 /* Master received data with ACK */
#define TWI_MR_DATA_NACK  0x58 /* Master received data with NACK */

/*******************************************************************************
 *                               Types Declaration                             *
 *******************************************************************************/

/* TWI Address Type */
typedef uint8 TWI_AddressType;

/* TWI Baud Rate Type */
typedef enum {
    TWI_BIT_RATE_100K = 100000,   /* 100 Kbps */
    TWI_BIT_RATE_400K = 400000,   /* 400 Kbps */
    TWI_BIT_RATE_1M   = 1000000,  /* 1 Mbps */
    TWI_BIT_RATE_3M   = 3400000   /* 3.4 Mbps */
} TWI_BaudRateType;

/* TWI Configuration Structure */
typedef struct {
    TWI_AddressType address;      /* Slave address (if used as slave) */
    TWI_BaudRateType bit_rate;    /* SCL frequency */
} TWI_ConfigType;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description :
 * Functional responsible for Initialize the TWI(I2C) device by:
 * 1. Setup the Bit Rate.
 * 2. Setup the own address (if used as slave).
 * 3. Enable the TWI.
 */
void TWI_init(const TWI_ConfigType * Config_Ptr);

/*
 * Description :
 * Functional responsible for send start bit.
 */
void TWI_start(void);

/*
 * Description :
 * Functional responsible for send stop bit.
 */
void TWI_stop(void);

/*
 * Description :
 * Functional responsible for send byte.
 */
void TWI_writeByte(uint8 data);

/*
 * Description :
 * Functional responsible for read byte with ACK.
 */
uint8 TWI_readByteWithACK(void);

/*
 * Description :
 * Functional responsible for read byte with NACK.
 */
uint8 TWI_readByteWithNACK(void);

/*
 * Description :
 * Functional responsible for get status.
 */
uint8 TWI_getStatus(void);

#endif /* TWI_H_ */
