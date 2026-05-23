/******************************************************************************
 *
 * Module: UART
 *
 * File Name: UART.c
 *
 * Description: Source file for the UART driver
 *
 * Author: Mostafa Minissy
 *
 *******************************************************************************/

#include "UART.h"

#include "avr/io.h"
#include "avr/interrupt.h"
#include "../../MCAL/GPIO/common_macros.h"

/*******************************************************************************
 *                          Functions Definitions                              *
 *******************************************************************************/

/*
 * Function : UART_init
 * ---------------------
 * Initialize UART driver:
 *  - Enable TX and RX
 *  - Configure frame format: data bits, parity, stop bits
 *  - Configure baud rate
 *
 * Inputs: Pointer to UART_ConfigType structure (contains baud, parity, stop, data size)
 */
void UART_init(const UART_ConfigType * Config_Ptr)
{
	uint16 ubrr_value = 0;
	uint8 ucsrc_value = 0;

	if(Config_Ptr == NULL){
		return;
	}

	/* U2X = 1 for double transmission speed */
	UCSRA = (1<<U2X);

	/************************** UCSRB Description **************************
	 * RXCIE = 0 Disable USART RX Complete Interrupt Enable
	 * TXCIE = 0 Disable USART TX Complete Interrupt Enable
	 * UDRIE = 0 Disable USART Data Register Empty Interrupt Enable
	 * RXEN  = 1 Receiver Enable
	 * TXEN  = 1 Transmitter Enable
	 * UCSZ2 = 0 For 5-8 bit data mode (set below for 9-bit)
	 ***********************************************************************/
	UCSRB = (1<<RXEN) | (1<<TXEN);

	/* Configure UCSZ2 bit for 9-bit data mode if needed */
	if (Config_Ptr->bit_data == UART_9_BIT_DATA) {
		SET_BIT(UCSRB, UCSZ2);
	} else {
		CLEAR_BIT(UCSRB, UCSZ2);
	}

	/************************** UCSRC Configuration **************************
	 * URSEL   = 1 The URSEL must be one when writing the UCSRC
	 * UMSEL   = 0 Asynchronous Operation
	 * UPM1:0  = Set based on parity configuration
	 * USBS    = Set based on stop bit configuration
	 * UCSZ1:0 = Set based on data bits configuration
	 * UCPOL   = 0 Used with the Synchronous operation only
	 ***********************************************************************/

	/* Start with URSEL bit set */
	ucsrc_value = (1<<URSEL);

	/* Configure data bits (UCSZ1:0) */
	switch (Config_Ptr->bit_data) {
		case UART_4_BIT_DATA:
			/* UCSZ1:0 = 00 */
			break;
		case UART_5_BIT_DATA:
			/* UCSZ1:0 = 00 */
			break;
		case UART_6_BIT_DATA:
			/* UCSZ1:0 = 01 */
			SET_BIT(ucsrc_value, UCSZ0);
			break;
		case UART_7_BIT_DATA:
			/* UCSZ1:0 = 10 */
			SET_BIT(ucsrc_value, UCSZ1);
			break;
		case UART_8_BIT_DATA:
			/* UCSZ1:0 = 11 */
			SET_BIT(ucsrc_value, UCSZ0);
			SET_BIT(ucsrc_value, UCSZ1);
			break;
		case UART_9_BIT_DATA:
			/* UCSZ1:0 = 11 (UCSZ2 is set in UCSRB) */
			SET_BIT(ucsrc_value, UCSZ0);
			SET_BIT(ucsrc_value, UCSZ1);
			break;
	}

	/* Configure parity bits (UPM1:0) */
	switch (Config_Ptr->parity) {
		case UART_PARITY_DISABLED:
			/* UPM1:0 = 00 */
			break;
		case UART_PARITY_EVEN:
			/* UPM1:0 = 10 */
			SET_BIT(ucsrc_value, UPM1);
			break;
		case UART_PARITY_ODD:
			/* UPM1:0 = 11 */
			SET_BIT(ucsrc_value, UPM1);
			SET_BIT(ucsrc_value, UPM0);
			break;
	}

	/* Configure stop bit (USBS) */
	if (Config_Ptr->stop_bit == UART_2_STOP_BIT) {
		SET_BIT(ucsrc_value, USBS);
	}

	/* Write the final configuration to UCSRC */
	UCSRC = ucsrc_value;

	/* Calculate the UBRR register value for double speed mode */
	ubrr_value = (uint16)(((F_CPU / (Config_Ptr->baud_rate * 8UL))) - 1);

	/* First 8 bits from the BAUD_PRESCALE inside UBRRL and last 4 bits in UBRRH*/
	UBRRH = (uint8)(ubrr_value>>8);
	UBRRL = (uint8)ubrr_value;
}

/*
 * Description :
 * Functional responsible for send byte to another UART device.
 */
void UART_sendByte(const uint8 data)
{
	/*
	 * UDRE flag is set when the Tx buffer (UDR) is empty and ready for
	 * transmitting a new byte so wait until this flag is set to one
	 */
	while(BIT_IS_CLEAR(UCSRA,UDRE)){}

	/*
	 * Put the required data in the UDR register and it also clear the UDRE flag as
	 * the UDR register is not empty now
	 */
	UDR = data;
}

/*
 * Description :
 * Functional responsible for receive byte from another UART device.
 */
uint8 UART_recieveByte(void)
{
	/* RXC flag is set when the UART receive data so wait until this flag is set to one */
	while(BIT_IS_CLEAR(UCSRA,RXC)){}

	/*
	 * Read the received data from the Rx buffer (UDR)
	 * The RXC flag will be cleared after read the data
	 */
    return UDR;
}

/*
 * Description :
 * Send the required string through UART to the other UART device.
 */
void UART_sendString(const uint8 *Str)
{
	uint8 i = 0;

	/* Send the whole string */
	while(Str[i] != '\0')
	{
		UART_sendByte(Str[i]);
		i++;
	}
}

/*
 * Description :
 * Receive the required string until the '#' symbol through UART from the other UART device.
 */
void UART_receiveString(uint8 *Str)
{
	uint8 i = 0;

	/* Receive the first byte */
	Str[i] = UART_recieveByte();

	/* Receive the whole string until the '#' */
	while(Str[i] != '#')
	{
		i++;
		Str[i] = UART_recieveByte();
	}

	/* After receiving the whole string plus the '#', replace the '#' with '\0' */
	Str[i] = '\0';
}

