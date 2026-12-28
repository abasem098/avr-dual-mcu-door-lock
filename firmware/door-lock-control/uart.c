 /******************************************************************************
 *
 * Module: UART
 *
 * File Name: uart.c
 *
 * Description: Source file for the UART AVR driver
 *
 *******************************************************************************/

#include "uart.h"
#include <avr/io.h> /* To use the UART Registers */
#include "common_macros.h" /* To use the macros like SET_BIT */

UART_ConfigType uart_Config_Ptr = {


	.bit_data = BITS_8,
	.parity = NO_PARITY,
	.stop_bit = ONE_STOP_BIT,
	.baud_rate = BAUD_9600


};
/*******************************************************************************
 *                      Functions Definitions                                  *
 *******************************************************************************/

/*
 * Description :
 * Functional responsible for Initialize the UART device by:
 * 1. Setup the Frame format like number of data bits, parity bit type and number of stop bits.
 * 2. Enable the UART.
 * 3. Setup the UART baud rate.
 */

void UART_init(const UART_ConfigType* Config_Ptr)
{
    uint16 ubrr_value = 0;

    /* Calculate the UBRR value based on the configured baud rate */
    switch(Config_Ptr->baud_rate)
    {
        case BAUD_4800:
            /* Use U2X for better accuracy if possible */
            UCSRA = (1 << U2X);
            ubrr_value = (F_CPU / (8UL * 4800)) - 1;
            break;
        case BAUD_9600:
            /* Use U2X for better accuracy if possible */
            UCSRA = (1 << U2X);
            ubrr_value = (F_CPU / (8UL * 9600)) - 1;
            break;
        case BAUD_19200:
            /* Use U2X for better accuracy if possible */
            UCSRA = (1 << U2X);
            ubrr_value = (F_CPU / (8UL * 19200)) - 1;
            break;
        case BAUD_38400:
            /* Use U2X for better accuracy if possible */
            UCSRA = (1 << U2X);
            ubrr_value = (F_CPU / (8UL * 38400)) - 1;
            break;
        case BAUD_57600:
            /* Use U2X for better accuracy if possible */
            UCSRA = (1 << U2X);
            ubrr_value = (F_CPU / (8UL * 57600)) - 1;
            break;
        case BAUD_115200:
            /* Use U2X for better accuracy if possible */
            UCSRA = (1 << U2X);
            ubrr_value = (F_CPU / (8UL * 115200)) - 1;
            break;
        default:
            /* Invalid baud rate */
          break;
    }

    /* Set the baud rate registers */
    UBRRH = (uint8)(ubrr_value >> 8);
    UBRRL = (uint8)(ubrr_value);

    /* Configure UCSRC register:
       - URSEL bit must be set when writing to UCSRC
       - Configuring frame format (data bits, parity, stop bits)
    */
    uint8 ucsrc_value = (1 << URSEL); /* Set URSEL bit to write to UCSRC */

    /* Set data bits */
    switch(Config_Ptr->bit_data)
    {
        case BITS_5:
            /* 5-bit data format (UCSZ1:0 = 00) */
            break;
        case BITS_6:
            /* 6-bit data format (UCSZ1:0 = 01) */
            ucsrc_value |= (1 << UCSZ0);
            break;
        case BITS_7:
            /* 7-bit data format (UCSZ1:0 = 10) */
            ucsrc_value |= (1 << UCSZ1);
            break;
        case BITS_8:
            /* 8-bit data format (UCSZ1:0 = 11) */
            ucsrc_value |= (1 << UCSZ1) | (1 << UCSZ0);
            break;
        case BITS_9:
            /* 9-bit data format (UCSZ2:0 = 111) */
            ucsrc_value |= (1 << UCSZ1) | (1 << UCSZ0);
            UCSRB |= (1 << UCSZ2);
            break;
        default:
            /* Invalid data bit selection */
            break;
    }

    /* Set parity */
    switch(Config_Ptr->parity)
    {
        case NO_PARITY:
            /* Parity disabled (UPM1:0 = 00) */
            break;
        case EVEN_PARITY:
            /* Even parity (UPM1:0 = 10) */
            ucsrc_value |= (1 << UPM1);
            break;
        case ODD_PARITY:
            /* Odd parity (UPM1:0 = 11) */
            ucsrc_value |= (1 << UPM1) | (1 << UPM0);
            break;
        default:
            /* Invalid parity selection */
         break;
    }

    /* Set stop bits */
    switch(Config_Ptr->stop_bit)
    {
        case ONE_STOP_BIT:
            /* 1 stop bit (USBS = 0) */
            break;
        case TWO_STOP_BITS:
            /* 2 stop bits (USBS = 1) */
            ucsrc_value |= (1 << USBS);
            break;
        default:
            /* Invalid stop bit selection */
           break;
    }

    /* Write the UCSRC value */
    UCSRC = ucsrc_value;

    /* Enable UART transmitter and receiver */
    UCSRB |= (1 << RXEN) | (1 << TXEN);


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

	/************************* Another Method *************************
	UDR = data;
	while(BIT_IS_CLEAR(UCSRA,TXC)){} // Wait until the transmission is complete TXC = 1
	SET_BIT(UCSRA,TXC); // Clear the TXC flag
	*******************************************************************/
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
	/************************* Another Method *************************
	while(*Str != '\0')
	{
		UART_sendByte(*Str);
		Str++;
	}		
	*******************************************************************/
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
