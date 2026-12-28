 /******************************************************************************
 *
 * Module: Passive infrared sensor
 *
 * File Name: pir.h
 *
 * Description: Header file for the PIR driver
 *
 *******************************************************************************/

#ifndef PIR_H_
#define PIR_H_

#include "std_types.h"

#define PIR_PORT PORTC_ID
#define PIR_PIN PIN2_ID



uint8 PIR_getState(void);
void PIR_init(void);

#endif /* PIR_H_ */
