/******************************************************************************
 *
 * Module: HMI ECU
 *
 * Author: Mahmoud Abouzeid
 *
 * Description: HMI ECU for Vehicle Fault Detection System
 *
 *******************************************************************************/
#include "../HAL/KEYPAD/KEYPAD.h"
#include "../HAL/LCD/LCD.h"
#include "../MCAL/UART/UART.h"
#include "../MCAL/TIMER/TIMER.h"
#include "../MCAL/GPIO/common_macros.h"
#include <util/delay.h>
#include <avr/io.h>

#define  WINDOW_CLOSE            0
#define  WINDOW_OPEN             1

#define I_READY                  0x01
#define START_MONITORING         0x10
#define SEND_LIVE_SENSOR_VALUES  0x20
#define SEND_LOGGED_FAULTS       0x30
#define STOP_MONITORING          0x40
#define CLEAR_EEPROM             0x50


uint8 flag_10s = 0;


void Show_MainMenu(void)
{
	LCD_clearScreen();
	LCD_displayString("1.Start Operation ");
	LCD_moveCursor(1,0);
	LCD_displayString("2.Display Values  ");
	LCD_moveCursor(2,0);
	LCD_displayString("3.Retrieve Faults ");
	LCD_moveCursor(3,0);
	LCD_displayString("4.Stop Monitoring ");
}

void Timer_Tick(void)
{
	static uint8 seconds = 0;
	seconds++;
	if (seconds == 10)
	{
		flag_10s = 1;
		seconds = 0;
		Timer_deInit(TIMER1);
	}
}

int main(void)
{
	uint8 Choise;
	uint8 temp;
	uint8 Distance;
	uint8 window1;
	uint8 window2;
	uint8 distancefault1[5] = {"p001"};
	uint8 tempfault2[5] = {"p002"};
	uint8 f_temp = 0;
	uint8 f_dis = 0;
	uint8 system_active = 0;  // 0 = off, 1 = on (activated after pressing key '1')

	UART_ConfigType UartConfig = {UART_8_BIT_DATA, UART_PARITY_DISABLED, UART_1_STOP_BIT, UART_BAUD_9600};
	Timer_ConfigType TimerConfig = {0, 62499, TIMER1, F_CPU_64, CTC_mode};

	SREG |= (1 << 7);
	UART_init(&UartConfig);
	LCD_init();
	Timer_setCallBack(Timer_Tick, TIMER1);

	Show_MainMenu();

	while(1)
	{
	    Choise = KEYPAD_getPressedKey();
	    _delay_ms(300);

	    /* --- Prevent any action unless system is activated by pressing key '1' --- */
	    if(system_active == 0 && Choise != 1)
	    {
	        LCD_clearScreen();
	        LCD_displayStringRowColumn(0,0,"Press 1 to Start");
	        _delay_ms(800);
	        Show_MainMenu();
	        continue; // Ignore all other keys until '1' is pressed
	    }

		switch (Choise)
		{
		case 1:
		    system_active = 1;  // Activate system once key '1' is pressed

			UART_sendByte(START_MONITORING);
			LCD_clearScreen();
			LCD_displayString("MonitoringActive");
			Timer_init(&TimerConfig);
			while (!flag_10s);
			flag_10s = 0;
			Show_MainMenu();
			break;

		case 2:
			while(1)
			{
				_delay_ms(100);
				UART_sendByte(SEND_LIVE_SENSOR_VALUES);

				/* --- Wait for the "I_READY" signal from Control ECU --- */
				uint8 ready_byte = 0;
				uint16 timeout = 0;

				while (ready_byte != I_READY && timeout < 1000)
				{
					if (BIT_IS_SET(UCSRA, RXC))
					{
						ready_byte = UART_recieveByte();
					}
					timeout++;
					_delay_ms(1);
				}

				/* --- Receive data in the exact same order as Control sends it --- */
				if (ready_byte == I_READY)
				{
					_delay_ms(3);
					window1 = UART_recieveByte();  // Window 1 state
					_delay_ms(3);
					window2 = UART_recieveByte();  // Window 2 state
					_delay_ms(3);
					temp = UART_recieveByte();     // Temperature
					_delay_ms(3);
					Distance = UART_recieveByte(); // Distance
				}
				else
				{
					window1 = WINDOW_CLOSE;
					window2 = WINDOW_CLOSE;
					temp = 0;
					Distance = 0;
				}

				/* --- Display received data on LCD --- */
				LCD_clearScreen();
				LCD_displayStringRowColumn(0,0,"Temp: ");
				LCD_intToString(temp);
				LCD_displayString(" C");

				LCD_displayStringRowColumn(1,0,"Dist: ");
				LCD_intToString(Distance);
				LCD_displayString(" cm");

				LCD_displayStringRowColumn(2,0,"Win1: ");
				if(window1 == WINDOW_CLOSE) LCD_displayString("Closed");
				else if(window1 == WINDOW_OPEN) LCD_displayString("Open");
				else LCD_displayString("N/A");

				LCD_displayStringRowColumn(3,0,"Win2: ");
				if(window2 == WINDOW_CLOSE) LCD_displayString("Closed");
				else if(window2 == WINDOW_OPEN) LCD_displayString("Open");
				else LCD_displayString("N/A");

				/* --- Wait 10 seconds before showing again --- */
				Timer_init(&TimerConfig);
				while (!flag_10s);
				flag_10s = 0;

				/* --- Ask user to display again or go back --- */
				LCD_clearScreen();
				LCD_displayStringRowColumn(0,0,"Display again?");
				LCD_displayStringRowColumn(1,0,"Press 2 = YES");
				LCD_displayStringRowColumn(2,0,"Other = MENU");

				uint8 key = 0;
				while(key == 0)
				{
					key = KEYPAD_getPressedKey();
					_delay_ms(100);
				}

				if(key != 2)
				{
					break;
				}
			}
			Show_MainMenu();
			break;

		case 3:
			while(1)
			{
				LCD_clearScreen();
				LCD_displayStringRowColumn(0,0,"Fault Log...");
				_delay_ms(300);

				/* 1. Request the Control ECU to send the stored fault codes */
				UART_sendByte(SEND_LOGGED_FAULTS);

				/* 2. Receive 8 bytes total (4 for Temperature: P002 + 4 for Distance: P001) */
				uint8 eeprom_data[8];
				for(uint8 i = 0; i < 8; i++)
				{
					uint16 timeout = 0;

					/* Wait until data is received or timeout occurs */
					while(!BIT_IS_SET(UCSRA, RXC) && timeout < 1000)
					{
						timeout++;
						_delay_ms(1);
					}

					/* If data is received within time, store it; otherwise, store 0xFF */
					if (BIT_IS_SET(UCSRA, RXC))
						eeprom_data[i] = UART_recieveByte();
					else
						eeprom_data[i] = 0xFF;  // In case of timeout or lost data
				}

				/* 3. Display the actual fault codes read from EEPROM */
				LCD_clearScreen();
				LCD_displayStringRowColumn(0,0,"Logged Faults:");

				/* --- Fault #1: Temperature Fault (P002) --- */
				if (eeprom_data[0] == 'P' && eeprom_data[1] == '0' && eeprom_data[2] == '0' && eeprom_data[3] == '2')
				{
					LCD_displayStringRowColumn(1,0,"p002: OverHeat");
				}
				else
				{
					LCD_displayStringRowColumn(1,0,"No Temp Fault");
				}

				/* --- Fault #2: Distance Fault (P001) --- */
				if (eeprom_data[4] == 'P' && eeprom_data[5] == '0' && eeprom_data[6] == '0' && eeprom_data[7] == '1')
				{
					LCD_displayStringRowColumn(2,0,"p001: TooClose");
				}
				else
				{
					LCD_displayStringRowColumn(2,0,"No Dist Fault");
				}

				/* Display a footer line */
				LCD_displayStringRowColumn(3,0,"End of List");

				/* 4. Wait 10 seconds before returning to menu */
				Timer_init(&TimerConfig);
				while (!flag_10s);
				flag_10s = 0;

				/* 5. Ask the user if they want to view the faults again */
				LCD_clearScreen();
				LCD_displayStringRowColumn(0,0,"Display again?");
				LCD_displayStringRowColumn(1,0,"Press 3 = YES");
				LCD_displayStringRowColumn(2,0,"Other key=MENU");

				/* If any key other than '3' is pressed, return to main menu */
				if(KEYPAD_getPressedKey() != 3)
					break;
			}

			/* Go back to the main menu after displaying the faults */
			Show_MainMenu();
			break;


		case 4:
			UART_sendByte(STOP_MONITORING);
			UART_sendByte(CLEAR_EEPROM);
			LCD_clearScreen();
			LCD_displayStringRowColumn(0,0,"System Monitoring");
			LCD_displayStringRowColumn(1,0,"Stopped!");
			LCD_displayStringRowColumn(2,0,"Returning Menu");

			/* ------------------- Added DeInit Section ------------------- */
			/* Stop any running timers */
			Timer_deInit(TIMER1);

			/* Optionally clear LCD before turning off */
			LCD_clearScreen();

			/* ---- Manually Deinitialize UART ---- */
			UCSRB = 0x00;   // Disable Transmitter and Receiver
			UCSRC = 0x00;   // Reset UART Control Register
			UBRRL = 0x00;   // Clear Baud Rate Low Register
			UBRRH = 0x00;   // Clear Baud Rate High Register
			/* ------------------------------------ */

			/* Disable global interrupts */
			SREG &= ~(1 << 7);   // Disable Global Interrupts (bit 7 = I-bit)


			/* Disable ADC */
			ADCSRA &= ~(1 << ADEN);   // Turn off ADC

			/* Optional small delay for stabilization */
			_delay_ms(500);
			/* ------------------------------------------------------------ */

			Timer_init(&TimerConfig);
			while (!flag_10s);
			flag_10s = 0;

			Show_MainMenu();
			break;


		}
	}
}
