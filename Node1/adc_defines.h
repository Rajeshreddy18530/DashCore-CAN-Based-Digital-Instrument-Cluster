/* adc_defines.h - ADC configuration definitions for LPC2129 */

#ifndef ADC_DEFINES_H
#define ADC_DEFINES_H
// Prevents multiple inclusion of this header file.

#include "clock.h"
// Includes FOSC, CCLK and PCLK clock definitions.

/* ADC Pin Configuration */

#define ADC_PORT            0
// Specifies Port 0 for ADC pin configuration.

#define ADC_PIN_FUNC        1
// Selects the alternate pin function used for ADC operation.

#define AIN0_PIN_0_27       27
// ADC channel 0 is available at pin P0.27.

#define AIN1_PIN_0_28       28
// ADC channel 1 is available at pin P0.28.

#define AIN2_PIN_0_29       29
// ADC channel 2 is available at pin P0.29.

#define AIN3_PIN_0_30       30
// ADC channel 3 is available at pin P0.30.


/* ADC Channel Selection */

#define CH0                 0
// Defines ADC channel 0.

#define CH1                 1
// Defines ADC channel 1.

#define CH2                 2
// Defines ADC channel 2.

#define CH3                 3
// Defines ADC channel 3.


/* ADC Clock Configuration */

#define ADCCLK              3000000UL
// Defines the ADC operating clock as 3 MHz.

#define CLKDIV              ((PCLK/ADCCLK)-1)
// Calculates the ADC clock divider.
// PCLK = 15 MHz and ADCCLK = 3 MHz.
// CLKDIV = (15 MHz / 3 MHz) - 1 = 4.


/* Defines for ADCR SFR */

// ADCR stands for ADC Control Register.

#define CLKDIV_BITS         8
// Starting bit position of the clock divider field in ADCR.

#define PDN_BIT             21
// Bit position used to power ON the ADC module.

#define ADC_CONV_START_BIT  24
// Starting bit position of the ADC conversion START field.

#define ADC_CHANNEL_MASK    0xFFUL
// Mask used to check the ADC channel selection bits.

#define ADC_START_MASK      (7UL << ADC_CONV_START_BIT)
// Creates a mask for the three START control bits in ADCR.


/* Defines for ADDR SFR */

// ADDR stands for ADC Data Register.

#define DIGITAL_DATA_BITS   6
// Starting bit position of the 10-bit digital conversion result.

#define DONE_BIT            31
// Bit 31 indicates whether ADC conversion is completed.


/* ADC Measurement Configuration */

#define ADC_MAX_VALUE       1023UL
// Maximum 10-bit ADC digital value (2^10 - 1).

#define ADC_SAMPLES         10UL
// Specifies that 10 ADC samples are used for averaging.

#define ADC_TIMEOUT         100000UL
// Maximum software polling count allowed while waiting for conversion.


#endif
// Ends header file protection.
