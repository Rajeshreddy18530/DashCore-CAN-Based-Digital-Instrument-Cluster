
// Prevents multiple inclusion of this header file.
#ifndef ALERT_H
#define ALERT_H

// Includes user-defined data types such as u8 and u32.
#include "types.h"

// Function declaration to initialize all active-LOW LED output pins.
// Configures the GPIO pins and initially switches the LEDs OFF.
void Init_Alert(void);

// Function declaration to update the alert LEDs.
// currentTime: Current system time in milliseconds.
// Updates LEDs according to supervised warning and fault conditions.
void Update_Alert(u32 currentTime);

// Ends the header file inclusion guard.
#endif
