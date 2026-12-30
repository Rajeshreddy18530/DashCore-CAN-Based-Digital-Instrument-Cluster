
/* lm35.h - Function declarations for LM35 temperature sensor */

#ifndef LM35_H
#define LM35_H
// Prevents this header file from being included multiple times.

#include "types.h"
// Includes user-defined data types such as s16 and u8.

// Defines an error value returned when LM35 reading fails.
// -32767 - 1 = -32768, which is the minimum value of a signed 16-bit integer.
#define LM35_ERROR          (-32767-1)

/* Function Declarations */

// Function to read temperature from the LM35 sensor.
// Returns temperature in degrees Celsius multiplied by 10.
// Returns LM35_ERROR if ADC reading fails or sensor data is invalid.
s16 Read_LM35(void);

// Function to check whether the measured temperature exceeds
// the overheat warning threshold.
// temp: Temperature value multiplied by 10.
// Returns 1 for overheat and 0 otherwise.
u8 LM35_Overheat(s16 temp);

#endif
// Ends the header file protection.
