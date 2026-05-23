/******************************************************************************
 *
 * Module: KEYPAD
 *
 * File Name: keypad.c
 *
 * Description: Header file for the Keypad driver
 *
 * Author: Mahmoud Abouzeid
 *
 ********************************************************************************/
#include "../../MCAL/GPIO/GPIO.h"
#include "KEYPAD.h"
#include <util/delay.h>


#if (KEYPAD_NUM_COLS == 3)
static uint8 KEYPAD_4x3_adjustKeyNumber(uint8 button_number);
#elif (KEYPAD_NUM_COLS == 4)
static uint8 KEYPAD_4x4_adjustKeyNumber(uint8 button_number);
#endif

uint8 KEYPAD_getPressedKey(void){
	uint8 col, row;
	GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID, pin_input);
	GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+1, pin_input);
	GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+2, pin_input);
	GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+3, pin_input);

	GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID, pin_input);
	GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID+1, pin_input);
	GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID+2, pin_input);
#if (KEYPAD_NUM_COLS == 4)
	GPIO_setupPinDirection(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID+3, pin_input);
#endif
	while(1){
		for(row = 0; row < KEYPAD_NUM_ROWS; row++){
			GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+row, pin_output);
			GPIO_writePin(KEYPAD_ROW_PORT_ID, KEYPAD_FIRST_ROW_PIN_ID+row, LOW);
			for(col = 0; col < KEYPAD_NUM_COLS; col++){
				GPIO_writePin(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID+col, HIGH);
				if(GPIO_readPin(KEYPAD_COL_PORT_ID, KEYPAD_FIRST_COL_PIN_ID+col) == KEYPAD_BUTTON_PRESSED){
#if (KEYPAD_NUM_COLS == 3)
					return KEYPAD_4x3_adjustKeyNumber((row*KEYPAD_NUM_COLS)+col+1);
#elif (KEYPAD_NUM_COLS == 4)
					return KEYPAD_4x4_adjustKeyNumber((row*KEYPAD_NUM_COLS)+col+1);
#endif
				}
			}
			GPIO_setupPinDirection(KEYPAD_ROW_PORT_ID,KEYPAD_FIRST_ROW_PIN_ID+row,pin_input);
			_delay_ms(10);
		}
	}
}
#if(KEYPAD_NUM_COLS == 3)
	static uint8 KEYPAD_4x3_adjustKeyNumber(uint8 button_number){
		uint8 BN = 0;
		switch(button_number){
		case 10:
			BN = '*';
			break;
		case 11:
			BN = 0;
			break;
		case 12:
			BN = '#';
			break;
		default:
			BN = button_number;
		}
		return BN;
	}

#elif (KEYPAD_NUM_COLS == 4)
	static uint8 KEYPAD_4x4_adjustKeyNumber(uint8 button_number){
		uint8 BN = 0;
		switch(button_number)
		{
		case 1: BN = 7;
		break;
		case 2: BN = 8;
		break;
		case 3: BN = 9;
		break;
		case 4: BN = '%'; // ASCII Code of %
		break;
		case 5: BN = 4;
		break;
		case 6: BN = 5;
		break;
		case 7: BN = 6;
		break;
		case 8: BN = '*'; /* ASCII Code of '*' */
		break;
		case 9: BN = 1;
		break;
		case 10: BN = 2;
		break;
		case 11: BN = 3;
		break;
		case 12: BN = '-'; /* ASCII Code of '-' */
		break;
		case 13: BN = 13;  /* ASCII of Enter */
		break;
		case 14: BN = 0;
		break;
		case 15: BN = '='; /* ASCII Code of '=' */
		break;
		case 16: BN = '+'; /* ASCII Code of '+' */
		break;
		default: BN = button_number;
		break;
		}
		return BN;
	}
#endif

