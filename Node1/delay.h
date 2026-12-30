
/* delay.h - Function declarations for software delay operations */

#ifndef DELAY_H
#define DELAY_H
// Prevents this header file from being included multiple times.

#include "types.h"
// Includes user-defined data types such as u32.

// Function to generate a delay in microseconds.
// tdly specifies the required delay in microseconds.
void delay_us(u32 tdly);

// Function to generate a delay in milliseconds.
// tdly specifies the required delay in milliseconds.
void delay_ms(u32 tdly);

// Function to generate a delay in seconds.
// tdly specifies the required delay in seconds.
void delay_s(u32 tdly);

#endif
// Ends header file protection.
