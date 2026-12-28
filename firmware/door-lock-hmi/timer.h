/*
 * File: timer.h
 * Author: Claude
 * Description: General timer driver for ATmega32 microcontroller
 */

#ifndef TIMER_H_
#define TIMER_H_

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include "std_types.h"
#include "common_macros.h"


#define TIMER0_CLK_MASK ((1 << CS02) | (1 << CS01) | (1 << CS00))
#define TIMER1_CLK_MASK ((1 << CS12) | (1 << CS11) | (1 << CS10))
#define TIMER2_CLK_MASK ((1 << CS22) | (1 << CS21) | (1 << CS20))





/* Timer IDs */
typedef enum {
    TIMER_0,    /* 8-bit timer */
    TIMER_1,    /* 16-bit timer */
    TIMER_2     /* 8-bit timer */
} Timer_ID;

/* Timer Modes */
typedef enum {
    TIMER_MODE_NORMAL,                 /* Normal mode */
    TIMER_MODE_CTC,                    /* Clear Timer on Compare Match */
    TIMER_MODE_FAST_PWM,               /* Fast PWM mode */
    TIMER_MODE_PHASE_CORRECT_PWM       /* Phase Correct PWM mode */
} Timer_Mode;

/* Timer Clock Sources/Prescalers */
typedef enum {
    TIMER_NO_CLOCK,                    /* No clock source (Timer stopped) */
    TIMER_PRESCALER_1,                 /* clk/1 (No prescaling) */
    TIMER_PRESCALER_8,                 /* clk/8 */
    TIMER_PRESCALER_32,                /* clk/32 (Timer2 only) */
    TIMER_PRESCALER_64,                /* clk/64 */
    TIMER_PRESCALER_128,               /* clk/128 (Timer2 only) */
    TIMER_PRESCALER_256,               /* clk/256 */
    TIMER_PRESCALER_1024,              /* clk/1024 */
    TIMER_EXTERNAL_FALLING,            /* External clock on T0/T1 pin, falling edge */
    TIMER_EXTERNAL_RISING              /* External clock on T0/T1 pin, rising edge */
} Timer_Clock;

/* Compare Output Modes */
typedef enum {
    TIMER_COM_NORMAL,                  /* Normal port operation, OCx disconnected */
    TIMER_COM_TOGGLE,                  /* Toggle OCx on Compare Match */
    TIMER_COM_CLEAR,                   /* Clear OCx on Compare Match */
    TIMER_COM_SET                      /* Set OCx on Compare Match */
} Timer_CompareMode;

/* Timer Channel (for Timer1 which has two channels A and B) */
typedef enum {
    TIMER_CHANNEL_A,
    TIMER_CHANNEL_B,
	NO_CHANNEL
} Timer_Channel;

/* Timer Configuration Structure */
typedef struct {
    Timer_ID id;                       /* Timer ID (TIMER_0, TIMER_1, or TIMER_2) */
    Timer_Mode mode;                   /* Timer mode */
    Timer_Clock clock;                 /* Timer clock source/prescaler */
    Timer_CompareMode compareMode;     /* Compare output mode */
    Timer_Channel channel;             /* Channel (only relevant for Timer1) */
    uint16 compareValue;             /* Compare match value */
    uint16 counterValue;             /* Initial counter value */
    uint8 enableOverflowInt;         /* Enable overflow interrupt */
    uint8 enableCompareMatchInt;     /* Enable compare match interrupt */
} Timer_Config;

/* Function Prototypes */

/*
 * Initialize timer with the given configuration
 * Returns 0 on success, non-zero on error
 */
void Timer_Init(const Timer_Config* config);

/*
 * Start the timer
 * Returns 0 on success, non-zero on error
 */
void Timer_Start(Timer_ID timer);

/*
 * Stop the timer
 * Returns 0 on success, non-zero on error
 */
void Timer_Stop(Timer_ID timer);

/*
 * Get the current counter value
 * Returns the counter value
 */
uint16 Timer_GetCounterValue(Timer_ID timer);

/*
 * Set the counter value
 * Returns 0 on success, non-zero on error
 */
void Timer_SetCounterValue(Timer_ID timer, uint16 value);

/*
 * Set the compare value
 * Returns 0 on success, non-zero on error
 */
void Timer_SetCompareValue(Timer_ID timer, Timer_Channel channel, uint16 value);

/*
 * Enable overflow interrupt
 * Returns 0 on success, non-zero on error
 */
void Timer_EnableOverflowInterrupt(Timer_ID timer);

/*
 * Disable overflow interrupt
 * Returns 0 on success, non-zero on error
 */
void Timer_DisableOverflowInterrupt(Timer_ID timer);

/*
 * Enable compare match interrupt
 * Returns 0 on success, non-zero on error
 */
void Timer_EnableCompareMatchInterrupt(Timer_ID timer, Timer_Channel channel);

/*
 * Disable compare match interrupt
 * Returns 0 on success, non-zero on error
 */
void Timer_DisableCompareMatchInterrupt(Timer_ID timer, Timer_Channel channel);

void Timer_SetOverflowCallback(Timer_ID timer, void (*callback)(void));
void Timer0_SetCompareMatchCallback(void (*callback)(void));
void Timer2_SetCompareMatchCallback(void (*callback)(void));
void Timer1_SetCompareMatchCallback(Timer_Channel channel, void (*callback)(void));
void Timer1_SetCaptureCallback(void (*callback)(void));



#endif /* TIMER_H_ */
