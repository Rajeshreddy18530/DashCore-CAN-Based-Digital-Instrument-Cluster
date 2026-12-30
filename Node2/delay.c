
/* delay.c - Software delay functions for LPC2129 microcontroller */

#include "clock.h"    // Includes CPU clock frequency (CCLK) definition
#include "delay.h"    // Includes delay function declarations

#define LOOP_CYCLES  10UL
// Assumes approximately 10 CPU clock cycles for each loop iteration.

// Calculates the approximate number of loop iterations for 1 microsecond.
#define US_COUNT (CCLK/(1000000UL * LOOP_CYCLES))

// Calculates the approximate number of loop iterations for 1 millisecond.
#define MS_COUNT (CCLK/(1000UL * LOOP_CYCLES))

// Calculates the approximate number of loop iterations for 1 second.
#define S_COUNT  (CCLK/LOOP_CYCLES)


// Function to generate a delay in microseconds.
void delay_us(u32 tdly)
{
    volatile u32 count;
    // Declares a volatile counter to prevent compiler optimization
    // from removing the delay loop.

    count = tdly * US_COUNT;
    // Calculates the total loop iterations required for the given delay.

    while(count--);
    // Decrements the counter until it becomes zero.
    // This generates an approximate time delay.
}


// Function to generate a delay in milliseconds.
void delay_ms(u32 tdly)
{
    volatile u32 count;
    // Declares a volatile counter for the delay loop.

    count = tdly * MS_COUNT;
    // Calculates the number of loop iterations for the requested milliseconds.

    while(count--);
    // Executes the delay loop until the counter reaches zero.
}


// Function to generate a delay in seconds.
void delay_s(u32 tdly)
{
    volatile u32 count;
    // Declares a counter for generating the one-second delay.

    while(tdly--)
    {
        // Repeats the delay operation for the requested number of seconds.

        count = S_COUNT;
        // Loads the counter with the iterations required for approximately one second.

        while(count--);
        // Executes the loop until the counter reaches zero.
    }
}
