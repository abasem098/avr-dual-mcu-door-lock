/*
 * File: timer.c
 * Description: Implementation of general timer driver for ATmega32
 */

#include "timer.h"

/* Private functions */
static void Timer0_Init(const Timer_Config *config);
static void Timer1_Init(const Timer_Config *config);
static void Timer2_Init(const Timer_Config *config);

/*********************************************************/




/***********************************/
/*callback function pointers for each timer interrupt*/

static void (*Timer0_OVF_Handler)(void) = 0;
static void (*Timer0_COMP_Handler)(void) = 0;

static void (*Timer1_OVF_Handler)(void) = 0;
static void (*Timer1_COMPA_Handler)(void) = 0;
static void (*Timer1_COMPB_Handler)(void) = 0;
static void (*Timer1_CAPT_Handler)(void) = 0;

static void (*Timer2_OVF_Handler)(void) = 0;
static void (*Timer2_COMP_Handler)(void) = 0;

static uint8 tccr0, tccr1b, tccr2;
/*********************************************************/
/* Timer configuration structs for different timers */

Timer_Config timer0Config = {
		.id = TIMER_0,
		.mode = TIMER_MODE_CTC,
		.clock = TIMER_PRESCALER_1024,
		.compareMode = TIMER_COM_NORMAL,
        .compareValue = 250,
        .counterValue = 6,
		.enableOverflowInt = FALSE,
		.enableCompareMatchInt = TRUE
};
Timer_Config timer1Config = {
		.id = TIMER_1,
		.mode = TIMER_MODE_CTC,
		.clock = TIMER_PRESCALER_1024,
		.compareMode = TIMER_COM_NORMAL,
		.channel = TIMER_CHANNEL_A,
        .compareValue = 58594,
        .counterValue = 0,
		.enableOverflowInt = FALSE,
		.enableCompareMatchInt = TRUE
};

Timer_Config timer2Config = {
    .id = TIMER_2,
    .mode = TIMER_MODE_CTC,
    .clock = TIMER_PRESCALER_256,
    .compareMode = TIMER_COM_NORMAL,
    .compareValue = 124,
    .counterValue = 0,
    .enableOverflowInt = FALSE,
    .enableCompareMatchInt = TRUE
};

/*********************************************************/

void Timer_Init(const Timer_Config *config) {
	if (config == NULL_PTR) {
		/* Error: NULL pointer - you may want to handle this differently */
		return;
	}

	switch (config->id) {
	case TIMER_0:
		Timer0_Init(config);
		break;
	case TIMER_1:
		Timer1_Init(config);
		break;
	case TIMER_2:
		Timer2_Init(config);
		break;
	default:
		/* Error: Invalid timer ID - you may want to handle this differently */
		break;
	}
}

void Timer_Start(Timer_ID timer) {

	switch (timer) {
	case TIMER_0:

		TCCR0 = tccr0;
		break;
	case TIMER_1:

		TCCR1B = tccr1b;
		break;
	case TIMER_2:
		TCCR2 = tccr2;
		break;
	default:
		break; /* Error: Invalid timer ID */
	}

}

void Timer_Stop(Timer_ID timer) {
	switch (timer) {
	case TIMER_0:
		tccr0 = TCCR0 & TIMER0_CLK_MASK; //save previous settings
		/* Clear the clock select bits to stop the timer */
		TCCR0 &= ~TIMER0_CLK_MASK;
		break;
	case TIMER_1:
		tccr1b = TCCR1B & TIMER1_CLK_MASK; //save previous settings
		/* Clear the clock select bits to stop the timer */
		TCCR1B &= ~TIMER1_CLK_MASK;
		break;
	case TIMER_2:
		tccr2 = TCCR2 & TIMER2_CLK_MASK; //save previous settings
		/* Clear the clock select bits to stop the timer */
		TCCR2 &= ~TIMER2_CLK_MASK;
		break;
	default:
		break; /* Error: Invalid timer ID */

	}

}

uint16 Timer_GetCounterValue(Timer_ID timer) {
	switch (timer) {
	case TIMER_0:
		return TCNT0;
	case TIMER_1:
		return TCNT1;
	case TIMER_2:
		return TCNT2;
	default:
		return 0; /* Error: Invalid timer ID */
	}
}

void Timer_SetCounterValue(Timer_ID timer, uint16 value) {
	switch (timer) {
	case TIMER_0:
		TCNT0 = (uint8) (value & 0xFF);
		break;
	case TIMER_1:
		TCNT1 = value;
		break;
	case TIMER_2:
		TCNT2 = (uint8) (value & 0xFF);
		break;
	default:
		break; /* Error: Invalid timer ID */
	}

}

void Timer_SetCompareValue(Timer_ID timer, Timer_Channel channel, uint16 value) {
	switch (timer) {
	case TIMER_0:
		OCR0 = (uint8) (value & 0xFF);
		break;
	case TIMER_1:
		if (channel == TIMER_CHANNEL_A) {
			OCR1A = value;
		} else if (channel == TIMER_CHANNEL_B) {
			OCR1B = value;
		} else {
			break; /* Error: Invalid channel for Timer1 */
		}
		break;
	case TIMER_2:
		OCR2 = (uint8) (value & 0xFF);
		break;
	default:
		break; /* Error: Invalid timer ID */
	}

}

void Timer_EnableOverflowInterrupt(Timer_ID timer) {
	switch (timer) {
	case TIMER_0:
		TIMSK |= (1 << TOIE0);
		break;
	case TIMER_1:
		TIMSK |= (1 << TOIE1);
		break;
	case TIMER_2:
		TIMSK |= (1 << TOIE2);
		break;
	default:
		break; /* Error: Invalid timer ID */
	}

	sei(); /* Global interrupt enable */

}

void Timer_DisableOverflowInterrupt(Timer_ID timer) {
	switch (timer) {
	case TIMER_0:
		TIMSK &= ~(1 << TOIE0);
		break;
	case TIMER_1:
		TIMSK &= ~(1 << TOIE1);
		break;
	case TIMER_2:
		TIMSK &= ~(1 << TOIE2);
		break;
	default:
		break; /* Error: Invalid timer ID */
	}

}

void Timer_EnableCompareMatchInterrupt(Timer_ID timer, Timer_Channel channel) {
	switch (timer) {
	case TIMER_0:
		TIMSK |= (1 << OCIE0);
		break;
	case TIMER_1:
		if (channel == TIMER_CHANNEL_A) {
			TIMSK |= (1 << OCIE1A);
		} else if (channel == TIMER_CHANNEL_B) {
			TIMSK |= (1 << OCIE1B);
		} else {
			break; /* Error: Invalid channel for Timer1 */
		}
		break;
	case TIMER_2:
		TIMSK |= (1 << OCIE2);
		break;
	default:
		break; /* Error: Invalid timer ID */
	}

	sei(); /* Global interrupt enable */

}

void Timer_DisableCompareMatchInterrupt(Timer_ID timer, Timer_Channel channel) {
	switch (timer) {
	case TIMER_0:
		TIMSK &= ~(1 << OCIE0);
		break;
	case TIMER_1:
		if (channel == TIMER_CHANNEL_A) {
			TIMSK &= ~(1 << OCIE1A);
		} else if (channel == TIMER_CHANNEL_B) {
			TIMSK &= ~(1 << OCIE1B);
		} else {
			break; /* Error: Invalid channel for Timer1 */
		}
		break;
	case TIMER_2:
		TIMSK &= ~(1 << OCIE2);
		break;
	default:
		break; /* Error: Invalid timer ID */
	}

}

/* Private function implementations */
static void Timer0_Init(const Timer_Config *config) {
	/* Clear current settings */
	TCCR0 = 0x00;

	/* Configure timer mode */
	switch (config->mode) {
	case TIMER_MODE_NORMAL:
		/* Normal mode (default) */
		break;
	case TIMER_MODE_CTC:
		TCCR0 |= (1 << WGM01);
		break;
	case TIMER_MODE_FAST_PWM:
		TCCR0 |= (1 << WGM01) | (1 << WGM00);
		break;
	case TIMER_MODE_PHASE_CORRECT_PWM:
		TCCR0 |= (1 << WGM00);
		break;
	default:
		/* Error: Invalid timer mode */
		break;
	}

	/* Configure compare output mode */
	switch (config->compareMode) {
	case TIMER_COM_NORMAL:
		/* Normal port operation (default) */
		break;
	case TIMER_COM_TOGGLE:
		TCCR0 |= (1 << COM00);
		break;
	case TIMER_COM_CLEAR:
		TCCR0 |= (1 << COM01);
		break;
	case TIMER_COM_SET:
		TCCR0 |= (1 << COM01) | (1 << COM00);
		break;
	default:
		/* Error: Invalid timer mode */
		break;
	}

	/* Configure output pin if needed */
	if (config->compareMode != TIMER_COM_NORMAL) {
		DDRB |= (1 << PB3); /* OC0 is on PORTB pin 3 */
	}

	/* Set initial counter value */
	TCNT0 = (uint8) (config->counterValue & 0xFF);

	/* Set compare value */
	OCR0 = (uint8) (config->compareValue & 0xFF);

	/* Configure clock source/prescaler */
	uint8 clockBits = 0;
	switch (config->clock) {
	case TIMER_NO_CLOCK:
		clockBits = 0;
		break;
	case TIMER_PRESCALER_1:
		clockBits = 1;
		break;
	case TIMER_PRESCALER_8:
		clockBits = 2;
		break;
	case TIMER_PRESCALER_64:
		clockBits = 3;
		break;
	case TIMER_PRESCALER_256:
		clockBits = 4;
		break;
	case TIMER_PRESCALER_1024:
		clockBits = 5;
		break;
	case TIMER_EXTERNAL_FALLING:
		clockBits = 6;
		break;
	case TIMER_EXTERNAL_RISING:
		clockBits = 7;
		break;
	default:
		break; /* Error: Invalid clock source/prescaler */
	}
	TCCR0 |= (clockBits & 0x07);

	/* Configure interrupts */
	if (config->enableOverflowInt) {
		TIMSK |= (1 << TOIE0);
	}

	if (config->enableCompareMatchInt) {
		TIMSK |= (1 << OCIE0);
	}

	/* Enable global interrupts if any timer interrupt is enabled */
	if (config->enableOverflowInt || config->enableCompareMatchInt) {
		sei();
	}

}

static void Timer1_Init(const Timer_Config *config) {
	/* Clear current settings */
	TCCR1A = 0x00;
	TCCR1B = 0x00;

	/* Configure timer mode */
	switch (config->mode) {
	case TIMER_MODE_NORMAL:
		/* Normal mode (default) */
		break;
	case TIMER_MODE_CTC:
		TCCR1B |= (1 << WGM12);
		break;
	case TIMER_MODE_FAST_PWM:
		/* Using Fast PWM, 8-bit mode */
		TCCR1A |= (1 << WGM10);
		TCCR1B |= (1 << WGM12);
		break;
	case TIMER_MODE_PHASE_CORRECT_PWM:
		/* Using Phase Correct PWM, 8-bit mode */
		TCCR1A |= (1 << WGM10);
		break;
	default:
		break; /* Error: Invalid timer mode */
	}

	/* Configure compare output mode */
	switch (config->compareMode) {
	case TIMER_COM_NORMAL:
		/* Normal port operation (default) */
		break;
	case TIMER_COM_TOGGLE:
		if (config->channel == TIMER_CHANNEL_A) {
			TCCR1A |= (1 << COM1A0);
		} else if (config->channel == TIMER_CHANNEL_B) {
			TCCR1A |= (1 << COM1B0);
		} else {
			break; /* Error: Invalid channel for Timer1 */
		}
		break;
	case TIMER_COM_CLEAR:
		if (config->channel == TIMER_CHANNEL_A) {
			TCCR1A |= (1 << COM1A1);
		} else if (config->channel == TIMER_CHANNEL_B) {
			TCCR1A |= (1 << COM1B1);
		} else {
			break; /* Error: Invalid channel for Timer1 */
		}
		break;
	case TIMER_COM_SET:
		if (config->channel == TIMER_CHANNEL_A) {
			TCCR1A |= (1 << COM1A1) | (1 << COM1A0);
		} else if (config->channel == TIMER_CHANNEL_B) {
			TCCR1A |= (1 << COM1B1) | (1 << COM1B0);
		} else {
			break; /* Error: Invalid channel for Timer1 */
		}
		break;
	default:
		break; /* Error: Invalid compare mode */
	}

	/* Configure output pins if needed */
	if (config->compareMode != TIMER_COM_NORMAL) {
		if (config->channel == TIMER_CHANNEL_A
				|| config->channel == TIMER_CHANNEL_B) {
			/* OC1A is on PORTD pin 5 */
			if (config->channel == TIMER_CHANNEL_A) {
				DDRD |= (1 << PD5);
			}
			/* OC1B is on PORTD pin 4 */
			if (config->channel == TIMER_CHANNEL_B) {
				DDRD |= (1 << PD4);
			}
		}
	}

	/* Set initial counter value */
	TCNT1 = config->counterValue;

	/* Set compare value */
	if (config->channel == TIMER_CHANNEL_A) {
		OCR1A = config->compareValue;
	} else if (config->channel == TIMER_CHANNEL_B) {
		OCR1B = config->compareValue;
	}

	/* Configure clock source/prescaler */
	uint8 clockBits = 0;
	switch (config->clock) {
	case TIMER_NO_CLOCK:
		clockBits = 0;
		break;
	case TIMER_PRESCALER_1:
		clockBits = 1;
		break;
	case TIMER_PRESCALER_8:
		clockBits = 2;
		break;
	case TIMER_PRESCALER_64:
		clockBits = 3;
		break;
	case TIMER_PRESCALER_256:
		clockBits = 4;
		break;
	case TIMER_PRESCALER_1024:
		clockBits = 5;
		break;
	case TIMER_EXTERNAL_FALLING:
		clockBits = 6;
		break;
	case TIMER_EXTERNAL_RISING:
		clockBits = 7;
		break;
	default:
		break; /* Error: Invalid clock source/prescaler */
	}
	TCCR1B |= (clockBits & 0x07);

	/* Configure interrupts */
	if (config->enableOverflowInt) {
		TIMSK |= (1 << TOIE1);
	}

	if (config->enableCompareMatchInt) {
		if (config->channel == TIMER_CHANNEL_A) {
			TIMSK |= (1 << OCIE1A);
		} else if (config->channel == TIMER_CHANNEL_B) {
			TIMSK |= (1 << OCIE1B);
		}
	}

	/* Enable global interrupts if any timer interrupt is enabled */
	if (config->enableOverflowInt || config->enableCompareMatchInt) {
		sei();
	}

}

static void Timer2_Init(const Timer_Config *config) {
	/* Clear current settings */
	TCCR2 = 0x00;

	/* Configure timer mode */
	switch (config->mode) {
	case TIMER_MODE_NORMAL:
		/* Normal mode (default) */
		break;
	case TIMER_MODE_CTC:
		TCCR2 |= (1 << WGM21);
		break;
	case TIMER_MODE_FAST_PWM:
		TCCR2 |= (1 << WGM21) | (1 << WGM20);
		break;
	case TIMER_MODE_PHASE_CORRECT_PWM:
		TCCR2 |= (1 << WGM20);
		break;
	default:
		break; /* Error: Invalid timer mode */
	}

	/* Configure compare output mode */
	switch (config->compareMode) {
	case TIMER_COM_NORMAL:
		/* Normal port operation (default) */
		break;
	case TIMER_COM_TOGGLE:
		TCCR2 |= (1 << COM20);
		break;
	case TIMER_COM_CLEAR:
		TCCR2 |= (1 << COM21);
		break;
	case TIMER_COM_SET:
		TCCR2 |= (1 << COM21) | (1 << COM20);
		break;
	default:
		break; /* Error: Invalid compare mode */
	}

	/* Configure output pin if needed */
	if (config->compareMode != TIMER_COM_NORMAL) {
		DDRD |= (1 << PD7); /* OC2 is on PORTD pin 7 */
	}

	/* Set initial counter value */
	TCNT2 = (uint8) (config->counterValue & 0xFF);

	/* Set compare value */
	OCR2 = (uint8) (config->compareValue & 0xFF);

	/* Configure clock source/prescaler */
	uint8 clockBits = 0;
	switch (config->clock) {
	case TIMER_NO_CLOCK:
		clockBits = 0;
		break;
	case TIMER_PRESCALER_1:
		clockBits = 1;
		break;
	case TIMER_PRESCALER_8:
		clockBits = 2;
		break;
	case TIMER_PRESCALER_32:
		clockBits = 3;
		break;
	case TIMER_PRESCALER_64:
		clockBits = 4;
		break;
	case TIMER_PRESCALER_128:
		clockBits = 5;
		break;
	case TIMER_PRESCALER_256:
		clockBits = 6;
		break;
	case TIMER_PRESCALER_1024:
		clockBits = 7;
		break;
	default:
		break; /* Error: Invalid clock source/prescaler */
	}
	TCCR2 |= (clockBits & 0x07);

	/* Configure interrupts */
	if (config->enableOverflowInt) {
		TIMSK |= (1 << TOIE2);
	}

	if (config->enableCompareMatchInt) {
		TIMSK |= (1 << OCIE2);
	}

	/* Enable global interrupts if any timer interrupt is enabled */
	if (config->enableOverflowInt || config->enableCompareMatchInt) {
		sei();
	}

}
/*********************************************************/
/* Callback functions for timer interrupts */
void Timer_SetOverflowCallback(Timer_ID timer, void (*callback)(void)) {
	switch (timer) {
	case TIMER_0:
		Timer0_OVF_Handler = callback;
		break;
	case TIMER_1:
		Timer1_OVF_Handler = callback;
		break;
	case TIMER_2:
		Timer2_OVF_Handler = callback;
		break;
	default:
		break; /* Error: Invalid timer ID */
	}
}
void Timer0_SetCompareMatchCallback( void (*callback)(void)) {
	 Timer0_COMP_Handler = callback;

}
void Timer2_SetCompareMatchCallback( void (*callback)(void)) {
	 Timer2_COMP_Handler = callback;

}
void Timer1_SetCompareMatchCallback(Timer_Channel channel, void (*callback)(void)) {

	if (channel == TIMER_CHANNEL_A) {
		Timer1_COMPA_Handler = callback;
	} else if (channel == TIMER_CHANNEL_B) {
		Timer1_COMPB_Handler = callback;
	} else {
		/* Error: Invalid channel for Timer1 */
	}
}
void Timer1_SetCaptureCallback(void (*callback)(void)) {
	Timer1_CAPT_Handler = callback;
}

/*********************************************************/
/* Interrupt Service Routines */
ISR(TIMER0_OVF_vect) {
	if (Timer0_OVF_Handler != NULL_PTR) {
		Timer0_OVF_Handler();
	}
}
ISR(TIMER0_COMP_vect) {
	if (Timer0_COMP_Handler != NULL_PTR) {
		Timer0_COMP_Handler();
	}
}
ISR(TIMER1_OVF_vect) {
	if (Timer1_OVF_Handler != NULL_PTR) {
		Timer1_OVF_Handler();
	}
}
ISR(TIMER1_COMPA_vect) {
	if (Timer1_COMPA_Handler != NULL_PTR) {
		Timer1_COMPA_Handler();
	}
}
ISR(TIMER1_COMPB_vect) {
	if (Timer1_COMPB_Handler != NULL_PTR) {
		Timer1_COMPB_Handler();
	}
}
ISR(TIMER1_CAPT_vect) {
	if (Timer1_CAPT_Handler != NULL_PTR) {
		Timer1_CAPT_Handler();
	}
}
ISR(TIMER2_OVF_vect) {
	if (Timer2_OVF_Handler != NULL_PTR) {
		Timer2_OVF_Handler();
	}
}
ISR(TIMER2_COMP_vect) {
	if (Timer2_COMP_Handler != NULL_PTR) {
		Timer2_COMP_Handler();
	}
}

