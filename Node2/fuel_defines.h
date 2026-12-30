// Prevents multiple inclusion of this header file.
#ifndef FUEL_DEFINES_H
#define FUEL_DEFINES_H

// Includes ADC configuration and definitions.
#include "adc_defines.h"


/* Fuel Sensor Calibration */

// ADC reading corresponding to the empty fuel level.
#define FUEL_EMPTY_ADC       100L

// ADC reading corresponding to the full fuel level.
#define FUEL_FULL_ADC        644L


/* ADC Sampling */

// Uses the number of ADC samples defined in adc_defines.h.
#define FUEL_SAMPLES         ADC_SAMPLES


/* Sensor Fault Detection */

// Minimum acceptable ADC reading for the fuel sensor.
#define FUEL_ADC_MIN         80UL

// Maximum acceptable ADC reading for the fuel sensor.
#define FUEL_ADC_MAX         920UL


/* Fuel Percentage Limits */

// Defines the minimum fuel percentage as 0%.
#define FUEL_MIN_PERCENT     0

// Defines the maximum fuel percentage as 100%.
#define FUEL_MAX_PERCENT     100


/* Digital Low Pass Filter */

// Scaling factor used in the digital low-pass filter calculation.
#define FUEL_FILTER_SCALE    256L

// Divisor used to control the filter response.
#define FUEL_FILTER_DIV      4L


/* Low Fuel Warning Thresholds */

// Activates the low-fuel warning when fuel percentage is below 15%.
#define LOW_FUEL_ON          15

// Deactivates the low-fuel warning when fuel percentage is above 18%.
#define LOW_FUEL_OFF         18


// Ends the header file inclusion guard.
#endif
