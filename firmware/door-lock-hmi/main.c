/**********************************************************
 *
 * Name: Door Lock HMI
 *
 * Description: Door lock system - HMI Unit
 *
 *
 ***********************************************************/
/*MCAL Layer:
 * Common Drivers:*/
#include "gpio.h"
#include "uart.h"
#include "timer.h"
#include "lcd.h"
#include "keypad.h"
#include <util/delay.h>

#define READY_TO_CREATE 0x99
#define CHECK_PASSWORD 0xA1
#define PASSWORD_CREATED 0xA2
#define PASSWORD_CORRECT 0xB1
#define PASSWORD_INCORRECT 0xB2
#define MAX_PASSWORD_LENGTH 4
#define MAX_PASSWORD_ATTEMPTS 2
#define SYSTEM_BLOCKED 0xB3
typedef enum {
    OPENING, CLOSING, DOOR_IDLE, DOOR_CLOSED
} Door_StateType;

typedef enum {
    MAIN_MENU_STATE,
    PASSWORD_ENTRY_STATE,
    PASSWORD_CREATE_STATE,
    DOOR_OPERATION_STATE,
    SYSTEM_BLOCKED_STATE
} System_StateType;

uint8 key = 0;
uint8 count = 0;
uint8 password_attempts = 0;
uint8 Door_State = DOOR_CLOSED;
uint8 System_State = MAIN_MENU_STATE;
uint8 block_timer_ticks = 0;

extern UART_ConfigType uart_Config_Ptr;
extern Timer_Config timer1Config;

void Send_Pass(void);
void Create_Pass(void);
void Main_Menu(void);
void Door(void);
void Block_System(void);
void ISR_Timer1_Block(void);

int main(void) {
    /*MCAL init*/
    UART_init(&uart_Config_Ptr);
    Timer_Init(&timer1Config);
    LCD_init();
    Timer_Stop(TIMER_1);
    // Set callback for timer
    Timer1_SetCompareMatchCallback(TIMER_CHANNEL_A, ISR_Timer1_Block);

    // Initial password creation
    Create_Pass();

    // Display main menu
    Main_Menu();

    while (1) {
        switch (System_State) {
        case MAIN_MENU_STATE:
            Main_Menu();
            break;

        case PASSWORD_ENTRY_STATE:
            LCD_clearScreen();
            LCD_displayString("Enter password:");
            UART_sendByte(CHECK_PASSWORD);
            Send_Pass();

            // Get verification result
            uint8 result = UART_recieveByte();

            if (result == PASSWORD_CORRECT) {
                password_attempts = 0;
                System_State = DOOR_OPERATION_STATE;
            } else {
                password_attempts++;
                LCD_clearScreen();
                LCD_displayString("Wrong Password!");
                _delay_ms(900);

                if (password_attempts >= MAX_PASSWORD_ATTEMPTS) {
                    Block_System();
                } else {
                    LCD_displayStringRowColumn(ROW2, COL1, "Attempts left: ");
                    LCD_integerToString(MAX_PASSWORD_ATTEMPTS - password_attempts);
                    _delay_ms(1500);
                    System_State = MAIN_MENU_STATE;
                }
            }
            break;

        case PASSWORD_CREATE_STATE:
            Create_Pass();
            System_State = MAIN_MENU_STATE;
            break;

        case DOOR_OPERATION_STATE:
            Door();
            if (Door_State == DOOR_CLOSED) {
                System_State = MAIN_MENU_STATE;
            }
            break;

        case SYSTEM_BLOCKED_STATE:

            // Just wait for the timer to expire
            break;
        }
    }
}

void Create_Pass(void) {
    UART_sendByte(READY_TO_CREATE);
    LCD_clearScreen();
    LCD_displayString("Create password:");

    count = 0;
    Send_Pass();

    // Wait for confirmation
    if (UART_recieveByte() == PASSWORD_CREATED) {
        LCD_clearScreen();
        LCD_displayString("Password created");
        LCD_displayStringRowColumn(ROW2, COL1, "successfully!");
        _delay_ms(500);
    }
}

void Send_Pass(void) {
    count = 0;
    while (count < MAX_PASSWORD_LENGTH) {
        key = KEYPAD_getPressedKey();

        // Only accept digits 0-9
        if (key >= 0 && key <= 9) {
            _delay_ms(300); // Debounce delay
            UART_sendByte(key);
            LCD_displayCharacterRowColumn(ROW2, count, '*');
            count++;
        }
    }

}

void Main_Menu(void) {
    LCD_clearScreen();
    LCD_displayString("+: Open door");
    LCD_displayStringRowColumn(ROW2, COL1, "-: Change pass");

    key = KEYPAD_getPressedKey();
    _delay_ms(300); // Debounce delay

    if (key == '-') {
        System_State = PASSWORD_CREATE_STATE;
    } else if (key == '+') {
        System_State = PASSWORD_ENTRY_STATE;
    }
}

void Door(void) {
    Door_State = UART_recieveByte();

    switch (Door_State) {
    case DOOR_CLOSED:
        LCD_clearScreen();
        LCD_displayString("Door closed");
        _delay_ms(1000);
        break;

    case OPENING:
        LCD_clearScreen();
        LCD_displayString("Door opening...");
        break;

    case CLOSING:
        LCD_clearScreen();
        LCD_displayString("Door closing...");
        break;

    case DOOR_IDLE:
        LCD_clearScreen();
        LCD_displayString("wait for people");
        LCD_displayStringRowColumn(ROW2, COL1, "to enter");
        break;
    }
}

void Block_System(void) {
    UART_sendByte(SYSTEM_BLOCKED);
    LCD_clearScreen();
    LCD_displayString("System blocked!");
    LCD_displayStringRowColumn(ROW2, COL1, "Wait 1 minute");

    // Start the blocking timer
    System_State = SYSTEM_BLOCKED_STATE;
    Timer_Start(TIMER_1);
}

void ISR_Timer1_Block(void) {
    block_timer_ticks++;
    LCD_clearScreen();
    LCD_displayString("System blocked!");

    // After 60 seconds (adjust based on your timer configuration)
    if (block_timer_ticks == 8) {
        Timer_Stop(TIMER_1);
        password_attempts = 0;
        System_State = MAIN_MENU_STATE;
    }
}
