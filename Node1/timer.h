/* timer.h - Function declarations for Timer0 driver in LPC2129 */

#ifndef TIMER_H
#define TIMER_H
// Prevents this header file from being included multiple times.

#include "types.h"
// Includes user-defined data types such as u32 and u8.

/* Function Declarations */

// Function to initialize Timer0.
// Enables Timer0, configures its prescaler and starts counting.
void Init_Timer0(void);

// Function to read the current Timer0 counter value.
// Returns the current timer count in milliseconds.
u32 Read_Timer0(void);

// Function to check whether the specified time interval has elapsed.
// startTime: Previously recorded timer count.
// interval: Required time interval in milliseconds.
// Returns 1 if the interval has elapsed, otherwise returns 0.
u8 Timer0_Elapsed(u32 startTime, u32 interval);

#endif
// Ends header file protection.
