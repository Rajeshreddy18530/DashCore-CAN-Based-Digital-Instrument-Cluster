
/* timer.c - Timer0 driver implementation for LPC2129 */

#include <LPC21xx.h>       // Includes LPC2129 hardware register definitions
#include "timer.h"          // Includes Timer0 function declarations
#include "timer_defines.h"  // Includes timer configuration constants


/* Timer0 Initialization */

// Function to initialize Timer0
void Init_Timer0(void)
{
    /* Enable Timer0 Peripheral */

    PCONP |= (1UL<<PC_TIMER0_BIT);
    // Sets the Timer0 power control bit to enable Timer0 peripheral.
    // Other peripheral power settings remain unchanged.


    /* Reset Timer Counter and Prescale Counter */

    T0TCR = (1UL<<TIMER_RESET_BIT);
    // Sets the reset bit to reset Timer Counter (TC) and Prescale Counter (PC).


    /* Configure 1 ms Timer Tick */

    T0PR = TIMER_PRESCALE;
    // Loads the prescaler value.
    // Timer Counter increments after the configured prescaler cycles.


    /* Disable Match Control */

    T0MCR = 0;
    // Disables all Timer0 match interrupt, reset and stop operations.


    /* Disable Capture Control */

    T0CCR = 0;
    // Disables all Timer0 capture functions.


    /* Disable External Match Actions */

    T0EMR = 0;
    // Disables external match output actions.


    /* Clear Pending Interrupt Flags */

    T0IR = TIMER_IR_CLEAR;
    // Clears pending Timer0 interrupt flags.


    /* Release Reset and Start Timer */

    T0TCR = (1UL<<TIMER_ENABLE_BIT);
    // Clears the reset condition and enables Timer0 counting.
}


/* Read Current Timer Count in Milliseconds */

// Function to read the current Timer0 count
u32 Read_Timer0(void)
{
    return T0TC;
    // Returns the current Timer Counter value.
    // The value represents milliseconds when the timer is configured
    // with a 1 ms counter increment.
}


/* Check Whether Required Interval Has Elapsed */

// Function to check whether the specified time interval has passed
u8 Timer0_Elapsed(u32 startTime, u32 interval)
{
    // Calculate elapsed time by subtracting the starting time
    // from the current Timer0 count.
    if((Read_Timer0()-startTime) >= interval)
        return 1;           // Return 1 if the required interval has elapsed.

    return 0;               // Return 0 if the interval has not elapsed.
}
