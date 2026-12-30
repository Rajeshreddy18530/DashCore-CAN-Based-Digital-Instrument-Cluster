
/* lm35_defines.h - Configuration definitions for LM35 temperature sensor */

#ifndef LM35_DEFINES_H
#define LM35_DEFINES_H
// Prevents this header file from being included multiple times.
#include "adc_defines.h"
// Includes ADC-related definitions such as ADC_SAMPLES.

// LM35 Configuration

#define LM35_VREF_MV        3300UL
// Defines the ADC reference voltage as 3300 millivolts (3.3 V).

#define LM35_SAMPLES        ADC_SAMPLES
// Defines the number of ADC samples used for temperature measurement.
// Uses the sample count already defined in adc_defines.h.

// Temperature Limits (Temperature x 10)

#define LM35_MIN_TEMP       0
// Defines the minimum valid temperature as 0°C (0 × 10).

#define LM35_MAX_TEMP       1500
// Defines the maximum valid temperature as 150°C (150 × 10).

// Overheat Warning Thresholds

#define LM35_OVERHEAT_ON    800
// Activates the overheat warning when temperature exceeds 80.0°C.

#define LM35_OVERHEAT_OFF   780
// Clears the overheat warning when temperature falls below 78.0°C.
// Provides 2°C hysteresis to prevent repeated ON/OFF switching.

#endif
// Ends the header file protection.
