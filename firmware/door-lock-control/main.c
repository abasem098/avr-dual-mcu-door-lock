/**********************************************************
 *
 * Name: Door Lock Control
 *
 * Description: Door lock system - Control Unit
 *
 *
 ***********************************************************/
#include <avr/io.h>
#include <util/delay.h>
/*MCAL Layer:*/
#include "gpio.h"
#include "uart.h"
#include "timer.h"
#include "pwm.h"
#include "twi.h"
/**************************************/
/* CAL Layer:*/
#include "motor.h"
#include "pir.h"
#include "buzzer.h"
#include "eeprom.h"

#define READY_TO_CREATE 0x99
#define CHECK_PASSWORD 0xA1
#define PASSWORD_CREATED 0xA2
#define PASSWORD_CORRECT 0xB1
#define PASSWORD_INCORRECT 0xB2
#define MAX_PASSWORD_LENGTH 4
#define SYSTEM_BLOCKED 0xB3
typedef enum {
    OPENING, CLOSING, DOOR_IDLE, DOOR_CLOSED
} Door_StateType;

uint8 timer_ticks = 0;
uint8 password[MAX_PASSWORD_LENGTH];
uint8 trial[MAX_PASSWORD_LENGTH];
uint8 Door_State = DOOR_CLOSED;
uint8 password_loaded = FALSE;

extern UART_ConfigType uart_Config_Ptr;
extern Timer_Config timer1Config;

void ISR_Timer1_COMP(void);
void Create_Pass(void);
void Check_Pass(void);
uint8 Compare_Passwords(uint8 pass1[], uint8 pass2[], uint8 size);

int main(void) {
    /*MCAL init*/
    UART_init(&uart_Config_Ptr);
    Timer_Init(&timer1Config);
    TWI_init();

    /*CAL init*/
    DcMotor_Init();
    PIR_init();
    Buzzer_init();
    /**********************************/
    Timer_Stop(TIMER_1);
    Timer1_SetCompareMatchCallback(TIMER_CHANNEL_A, ISR_Timer1_COMP);

    while (UART_recieveByte() != READY_TO_CREATE) {

    }
    Create_Pass();  // Initial password creation

    while (1) {
        uint8 command = UART_recieveByte();

        switch (command) {
        case READY_TO_CREATE:
            Create_Pass();
            break;
        case CHECK_PASSWORD:
            Check_Pass();
            break;
        case SYSTEM_BLOCKED:
            Buzzer_on();
            break;
        default:
            // Invalid command, do nothing
            break;
        }
    }
}

void ISR_Timer1_COMP(void) {
    timer_ticks++;

    if (timer_ticks == 1 && Door_State == OPENING) {

        if (PIR_getState()) {
            UART_sendByte(DOOR_IDLE);
            while (PIR_getState())
                DcMotor_Rotate(IDLE, 30);

        }
        Door_State = CLOSING;
        UART_sendByte(CLOSING);
        DcMotor_Rotate(ACW, 30);

    }
    if (timer_ticks == 2 && Door_State == CLOSING) {
        Timer_Stop(TIMER_1);
        DcMotor_Rotate(IDLE, 30);
        UART_sendByte(DOOR_CLOSED);
        timer_ticks = 0;

    }

}

uint8 Compare_Passwords(uint8 pass1[], uint8 pass2[], uint8 size) {
    for (uint8 i = 0; i < size; i++) {
        if (pass1[i] != pass2[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

void Create_Pass(void) {
    // Receive new password from HMI
    for (uint8 j = 0x00; j < MAX_PASSWORD_LENGTH; j++) {
        uint8 temp = UART_recieveByte();
        _delay_ms(10);
        EEPROM_writeByte(j, temp);
        password[j] = temp;
    }

    // Send confirmation to HMI
    UART_sendByte(PASSWORD_CREATED);
}

void Check_Pass(void) {
    // Receive password attempt from HMI
    for (uint8 i = 0; i < MAX_PASSWORD_LENGTH; i++) {
        trial[i] = UART_recieveByte();
        _delay_ms(10);
    }

    // Compare with stored password
    if (Compare_Passwords(password, trial, MAX_PASSWORD_LENGTH)) {
        UART_sendByte(PASSWORD_CORRECT);

        // Initiate door opening
        Door_State = OPENING;
        UART_sendByte(OPENING);
        Timer_Start(TIMER_1);
        DcMotor_Rotate(CLKW, 30);
    } else {
        UART_sendByte(PASSWORD_INCORRECT);
    }
}
