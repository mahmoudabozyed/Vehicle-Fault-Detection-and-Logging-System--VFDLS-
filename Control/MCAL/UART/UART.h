/******************************************************************************
 *
 * Module: UART
 *
 * File Name: UART.h
 *
 * Description: Header file for the UART driver
 *
 * Author: Mostafa Minissy
 *
 *******************************************************************************/

#ifndef UART_H_
#define UART_H_

#include "../../MCAL/GPIO/std_type.h"

/*******************************************************************************
 *                               Types Declaration                             *
 *******************************************************************************/

/*
 * UART data bit configuration
 * Supported: 5, 6, 7, 8, or 9 data bits
 */
typedef enum {
    UART_4_BIT_DATA = 0,    /* 4 bits data length */
    UART_5_BIT_DATA,        /* 5 bits data length */
    UART_6_BIT_DATA,        /* 6 bits data length */
    UART_7_BIT_DATA,        /* 7 bits data length */
    UART_8_BIT_DATA,        /* 8 bits data length */
    UART_9_BIT_DATA         /* 9 bits data length */
} UART_BitDataType;

/* UART Parity Type */
typedef enum {
    UART_PARITY_DISABLED = 0,  /* No parity bit */
    UART_PARITY_EVEN = 2,      /* Even parity */
    UART_PARITY_ODD = 3        /* Odd parity */
} UART_ParityType;

/* UART Stop Bit Type */
typedef enum {
    UART_1_STOP_BIT = 0,   /* 1 stop bit */
    UART_2_STOP_BIT = 1    /* 2 stop bits */
} UART_StopBitType;

/* UART Baud Rate Type - Common baud rates for AVR */
typedef enum {
    UART_BAUD_2400 = 2400,     /* 2400 baud */
    UART_BAUD_4800 = 4800,     /* 4800 baud */
    UART_BAUD_9600 = 9600,     /* 9600 baud - Most common */
    UART_BAUD_14400 = 14400,   /* 14400 baud */
    UART_BAUD_19200 = 19200,   /* 19200 baud */
    UART_BAUD_28800 = 28800,   /* 28800 baud */
    UART_BAUD_38400 = 38400,   /* 38400 baud */
    UART_BAUD_57600 = 57600,   /* 57600 baud */
    UART_BAUD_76800 = 76800,   /* 76800 baud */
    UART_BAUD_115200 = 115200, /* 115200 baud - High speed */
    UART_BAUD_128000 = 128000, /* 128000 baud */
    UART_BAUD_256000 = 256000  /* 256000 baud - Very high speed */
} UART_BaudRateType;

/* UART Configuration Structure */
typedef struct {
    UART_BitDataType bit_data;   /* Data bits length (4-9 bits) */
    UART_ParityType parity;      /* Parity type (None, Even, Odd) */
    UART_StopBitType stop_bit;   /* Stop bits (1 or 2) */
    UART_BaudRateType baud_rate; /* Baud rate (communication speed) */
} UART_ConfigType;

/*******************************************************************************
 *                      Functions Prototypes                                   *
 *******************************************************************************/

/*
 * Description :
 * Functional responsible for Initialize the UART device by:
 * 1. Setup the Frame format like number of data bits, parity bit type and number of stop bits.
 * 2. Enable the UART.
 * 3. Setup the UART baud rate.
 * Input: Pointer to UART configuration structure
 * Return: None
 */
void UART_init(const UART_ConfigType * Config_Ptr);

/*
 * Description :
 * Functional responsible for send byte to another UART device.
 * Input: data byte to send
 * Return: None
 */
void UART_sendByte(const uint8 data);

/*
 * Description :
 * Functional responsible for receive byte from another UART device.
 * Input: None
 * Return: Received data byte
 */
uint8 UART_recieveByte(void);

/*
 * Description :
 * Send the required string through UART to the other UART device.
 * Input: Pointer to string to send
 * Return: None
 */
void UART_sendString(const uint8 *Str);

/*
 * Description :
 * Receive the required string until the '#' symbol through UART from the other UART device.
 * The '#' symbol acts as string terminator.
 * Input: Pointer to buffer to store received string
 * Return: None
 */
void UART_receiveString(uint8 *Str); // Receive until #

#endif /* UART_H_ */
