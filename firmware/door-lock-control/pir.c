 /******************************************************************************
 *
 * Module: Passive infrared sensor
 *
 * File Name: pir.c
 *
 * Description: Source file for the PIR driver
 *
 *******************************************************************************/
#include "pir.h"
#include "gpio.h"

uint8 PIR_getState(void){

	uint8 state = GPIO_readPin(PIR_PORT, PIR_PIN); // Read the state of the PIR sensor pin
	if (state == LOGIC_HIGH) {
		return 1; // Motion detected
	} else {
		return 0; // No motion detected
	}
}

void PIR_init(void){
	GPIO_setupPinDirection(PIR_PORT, PIR_PIN, PIN_INPUT);
	GPIO_writePin(PIR_PORT, PIR_PIN, LOGIC_LOW); // Set the pin to low
}
