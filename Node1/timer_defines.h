
/* timer_defines.h - Timer0 configuration definitions for LPC2129 */

#ifndef TIMER_DEFINES_H
#define TIMER_DEFINES_H
// Prevents this header file from being included multiple times.

#include "clock.h"
// Includes CPU clock (CCLK) and peripheral clock (PCLK) definitions.


/* Timer0 Power Control */

#define PC_TIMER0_BIT       1
// Bit position 1 in PCONP is used to enable Timer0 peripheral power.


/* Timer Control Register */

#define TIMER_ENABLE_BIT    0
// Bit 0 of T0TCR enables Timer0 counting.

#define TIMER_RESET_BIT     1
// Bit 1 of T0TCR resets the Timer0 counter and prescaler.


/* Timer Tick Configuration */

#define TIMER_TICK_FREQ     1000UL
// Defines the required Timer0 tick frequency as 1000 Hz.
// 1000 ticks per second means one tick every 1 millisecond.

#define TIMER_PRESCALE      ((PCLK/TIMER_TICK_FREQ)-1UL)
// Calculates the prescaler value required for a 1 ms timer tick.
// PCLK = 15 MHz.
// TIMER_PRESCALE = (15000000 / 1000) - 1.
// TIMER_PRESCALE = 14999.


/* Clear Timer Interrupt Flags */

#define TIMER_IR_CLEAR      0xFFUL
// Defines the value used to clear all Timer0 interrupt flags
// in the Timer Interrupt Register (T0IR).


#endif
// Ends header file protection.
