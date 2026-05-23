/******************************************************************************
 *
 * Module: Control ECU
 *
 * Author: Mahmoud Abouzeid
 *
 * Description: Control ECU for Vehicle Fault Detection System
 *
 *******************************************************************************/

#include "../MCAL/GPIO/std_type.h"
#include "../MCAL/GPIO/common_macros.h"
#include "../MCAL/UART/UART.h"
#include "../MCAL/ADC/ADC.h"
#include "../MCAL/TWI/TWI.h"
#include "../HAL/ULTRASONIC/ULTRASONIC.h"
#include "../HAL/DCMOTOR/DCMotor.h"
#include "../HAL/EXTERNAL_EEPROM/external_eeprom.h"
#include <avr/io.h>
#include <util/delay.h>

/* ------------------- Definitions ------------------- */
#define WINDOW_CLOSED            0
#define WINDOW_OPENED            1

#define I_READY                  0x01
#define START_MONITORING         0x10
#define SEND_LIVE_SENSOR_VALUES  0x20
#define SEND_LOGGED_FAULTS       0x30
#define STOP_MONITORING          0x40
#define CLEAR_EEPROM             0x50

#define TEMP_FAULT_ADDR  0x01   // EEPROM start for P002
#define DIST_FAULT_ADDR  0x05   // EEPROM start for P001

#define TEMP_FAULT_CODE  "P002"
#define DIST_FAULT_CODE  "P001"

/* ---------------- Helper Functions ---------------- */

/* Read temperature from LM35 sensor via ADC (PA0) */
uint8 Read_Temperature(void) {
	uint16 adc_value = ADC_readChannel(0);
	uint8 temperature = (uint8) ((adc_value * 500UL) / 1023UL);
	return temperature;
}

/* Write a 4-byte DTC into EEPROM only once (with verification) */
static void log_dtc_once_verify(uint16 start_addr, const char *dtc) {
	uint8 stored[4];
	uint8 already = 1;

	/* Check if already stored */
	for (uint8 i = 0; i < 4; i++) {
		EEPROM_readByte(start_addr + i, &stored[i]);
		_delay_ms(2);
		if (stored[i] != (uint8) dtc[i]) {
			already = 0;
			break;
		}
	}

	if (already)
		return;  // already logged

	/* Try writing and verify */
	for (uint8 retry = 0; retry < 3; retry++) {
		for (uint8 i = 0; i < 4; i++) {
			EEPROM_writeByte(start_addr + i, (uint8) dtc[i]);
			_delay_ms(10);
		}

		/* Verify */
		uint8 ok = 1;
		for (uint8 i = 0; i < 4; i++) {
			EEPROM_readByte(start_addr + i, &stored[i]);
			_delay_ms(2);
			if (stored[i] != (uint8) dtc[i]) {
				ok = 0;
				break;
			}
		}
		if (ok)
			return; // success
	}
}

/* Clear all logged faults in EEPROM */
void clear_all_faults(void) {
	for (uint16 addr = TEMP_FAULT_ADDR; addr <= DIST_FAULT_ADDR + 3; addr++) {
		EEPROM_writeByte(addr, 0xFF);
		_delay_ms(10);
	}
}

/* ----------------------- MAIN ---------------------- */

int main(void) {
	/* Configurations */
	TWI_ConfigType TWI_Config = { 0x02, TWI_BIT_RATE_400K };
	UART_ConfigType UART_Config = { UART_8_BIT_DATA, UART_PARITY_DISABLED,
			UART_1_STOP_BIT, UART_BAUD_9600 };
	ADC_ConfigType ADC_Config = { ADC_REF_AVCC, ADC_PRESCALER_128 };

	/* Variables */
	uint8 command = 0;
	uint8 temp = 0;
	uint16 distance = 0;
	uint8 window1 = WINDOW_CLOSED, window2 = WINDOW_CLOSED;
	uint8 btn1, btn2, btn3, btn4;
	uint8 system_active = 1;

	/* Initialize modules */
	TWI_init(&TWI_Config);
	UART_init(&UART_Config);
	ADC_init(&ADC_Config);
	Ultrasonic_init();
	DcMotor_Init();

	/* Configure buttons on PORTC PIN2..PIN5 with pull-ups */
	for (uint8 i = PIN2_ID; i <= PIN5_ID; i++) {
		GPIO_setupPinDirection(PORTC_ID, i, pin_input);
		GPIO_writePin(PORTC_ID, i, HIGH);
	}

	SREG |= (1 << 7); // Enable global interrupts

	/* Stop both motors initially */
	DcMotor1_Rotate(MOTOR_STOP);
	DcMotor2_Rotate(MOTOR_STOP);

	/* ---------- NEW: Clear EEPROM on every startup ---------- */
	for (uint16 addr = TEMP_FAULT_ADDR; addr <= DIST_FAULT_ADDR + 3; addr++) {
		EEPROM_writeByte(addr, 0xFF);  // Reset all stored fault bytes
		_delay_ms(10);
	}
	/* -------------------------------------------------------- */

	while (1) {
		/* Receive new command from HMI if available */
		if (BIT_IS_SET(UCSRA, RXC))
			command = UART_recieveByte();

		/* Read button states (active low) */
		btn1 = BIT_IS_CLEAR(PINC, PIN2_ID);
		btn2 = BIT_IS_CLEAR(PINC, PIN3_ID);
		btn3 = BIT_IS_CLEAR(PINC, PIN4_ID);
		btn4 = BIT_IS_CLEAR(PINC, PIN5_ID);

		/* --- Window 1 Control --- */
		if (btn1) {
			DcMotor1_Rotate(MOTOR_CW);
			window1 = WINDOW_OPENED;
		} else if (btn2) {
			DcMotor1_Rotate(MOTOR_CCW);
			window1 = WINDOW_CLOSED;
		} else {
			DcMotor1_Rotate(MOTOR_STOP);
		}

		/* --- Window 2 Control --- */
		if (btn3) {
			DcMotor2_Rotate(MOTOR_CW);
			window2 = WINDOW_OPENED;
		} else if (btn4) {
			DcMotor2_Rotate(MOTOR_CCW);
			window2 = WINDOW_CLOSED;
		} else {
			DcMotor2_Rotate(MOTOR_STOP);
		}

		/* --- Handle Commands --- */
		switch (command) {
		case START_MONITORING:
			system_active = 1;
			command = 0;
			break;

		case SEND_LIVE_SENSOR_VALUES:
			if (system_active) {
				temp = Read_Temperature();
				_delay_ms(5);
				distance = Ultrasonic_readDistance();
				if (distance > 255)
					distance = 255;

				/* Fault detection and logging (once) */
				if (temp > 90)
					log_dtc_once_verify(TEMP_FAULT_ADDR, TEMP_FAULT_CODE);
				if (distance < 10 && distance > 0)
					log_dtc_once_verify(DIST_FAULT_ADDR, DIST_FAULT_CODE);

				/* Send live data to HMI */
				UART_sendByte(I_READY);
				_delay_ms(3);
				UART_sendByte(window1);
				_delay_ms(3);
				UART_sendByte(window2);
				_delay_ms(3);
				UART_sendByte(temp);
				_delay_ms(3);
				UART_sendByte((uint8) distance);
			} else {
				UART_sendByte(0xFF);
				_delay_ms(3);
				UART_sendByte(WINDOW_CLOSED);
				_delay_ms(3);
				UART_sendByte(WINDOW_CLOSED);
				_delay_ms(3);
				UART_sendByte(0);
				_delay_ms(3);
				UART_sendByte(0);
			}
			command = 0;
			break;

		case SEND_LOGGED_FAULTS:
			for (uint8 i = 0; i < 4; i++) {
				uint8 val;
				EEPROM_readByte(TEMP_FAULT_ADDR + i, &val);
				UART_sendByte(val);
				_delay_ms(2);
			}
			for (uint8 i = 0; i < 4; i++) {
				uint8 val;
				EEPROM_readByte(DIST_FAULT_ADDR + i, &val);
				UART_sendByte(val);
				_delay_ms(2);
			}
			command = 0;
			break;

		case STOP_MONITORING:
			system_active = 0;
			command = 0;
			break;

		case CLEAR_EEPROM:
			clear_all_faults();
			command = 0;
			break;

		default:
			break;
		}

		_delay_ms(50);
	}
}
