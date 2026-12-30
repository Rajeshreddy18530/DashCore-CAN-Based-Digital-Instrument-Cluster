/* adc.h - Function declarations for ADC driver in LPC2129 */

#ifndef ADC_H
#define ADC_H
// Prevents this header file from being included multiple times.

#include "types.h"
// Includes user-defined data types such as u32.

// Defines an error value returned when ADC initialization
// or conversion fails.
// 1024 is outside the valid 10-bit ADC range (0–1023).
#define ADC_ERROR 1024UL

// Function to initialize the selected ADC channel.
// chNo: ADC channel number (CH0, CH1, CH2 or CH3).
void Init_ADC(u32 chNo);

// Function to perform one ADC conversion.
// Returns the 10-bit digital ADC value (0–1023).
// Returns ADC_ERROR if conversion fails.
u32 Read_ADC(void);

// Function to read multiple ADC samples and calculate their average.
// samples: Number of ADC readings to perform.
// Returns the average ADC value or ADC_ERROR on failure.
u32 Read_ADC_Avg(u32 samples);

#endif
// Ends header file protection.
