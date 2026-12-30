
/* adc.c - ADC driver implementation for LPC2129 microcontroller */

#include <LPC21xx.h>       // Includes LPC2129 register definitions
#include "adc.h"            // Includes ADC function declarations
#include "adc_defines.h"    // Includes ADC register bit positions and constants
#include "PinFunSet.h"      // Includes pin function selection function

// Array containing the pin function selections for ADC channels 0 to 3
static const u32 adcChSel[4] =
{
    AIN0_PIN_0_27,          // ADC channel 0 is available on P0.27
    AIN1_PIN_0_28,          // ADC channel 1 is available on P0.28
    AIN2_PIN_0_29,          // ADC channel 2 is available on P0.29
    AIN3_PIN_0_30           // ADC channel 3 is available on P0.30
};


/* ADC Initialization */

// Function to initialize the required ADC channel
void Init_ADC(u32 chNo)
{
    // Check whether the requested channel number is valid
    if(chNo > CH3)
        return;             // Exit if the channel number is greater than 3

    // Configure the selected pin to work as an ADC input
    PinFunSet(ADC_PORT,
              adcChSel[chNo],   // Select the pin corresponding to the ADC channel
              ADC_PIN_FUNC);    // Configure the pin for ADC functionality

    // Configure ADC channel, clock divider and power-up bit
    ADCR = (1UL << chNo) |                 // Select the required ADC channel
           (CLKDIV << CLKDIV_BITS) |      // Configure the ADC clock divider
           (1UL << PDN_BIT);              // Power ON the ADC module
}


/* Read single ADC sample */

// Function to read one digital value from the ADC
u32 Read_ADC(void)
{
    u32 adcResult;                  // Variable to store the ADC register value
    u32 timeout = ADC_TIMEOUT;      // Initialize the timeout counter

    // Check whether any ADC channel is selected and ADC is powered ON
    if(!(ADCR & ADC_CHANNEL_MASK) ||
       !(ADCR & (1UL << PDN_BIT)))
        return ADC_ERROR;            // Return error if ADC is not initialized

    // Clear the previous START field before starting a new conversion
    ADCR &= ~ADC_START_MASK;

    // Read the previous ADC result register value
    adcResult = ADDR;

    // Set the START bit to begin ADC conversion
    ADCR |= (1UL << ADC_CONV_START_BIT);

    // Wait until ADC conversion is completed or timeout occurs
    while(timeout)
    {
        // Continuously read the ADC result register
        adcResult = ADDR;

        // Check whether the DONE bit is set
        if(adcResult & (1UL << DONE_BIT))
            break;                  // Exit loop when conversion is completed

        timeout--;                  // Decrease timeout counter
    }

    // Clear the START field after conversion
    ADCR &= ~ADC_START_MASK;

    // Check whether conversion failed due to timeout
    if(timeout == 0)
        return ADC_ERROR;           // Return error if conversion is not completed

    // Extract the 10-bit digital ADC result and return it
    return ((adcResult >> DIGITAL_DATA_BITS)
             & ADC_MAX_VALUE);
}


/* Read and average multiple samples */

// Function to read multiple ADC samples and calculate their average
u32 Read_ADC_Avg(u32 samples)
{
    u32 i, adcVal;                  // i is loop counter and adcVal stores one ADC reading
    u32 sum = 0;                    // Initialize variable to store total ADC readings

    // Check whether sample count is valid
    if(samples == 0 || samples > 65535UL)
        return ADC_ERROR;           // Return error for invalid sample count

    // Repeat ADC reading according to the requested sample count
    for(i = 0; i < samples; i++)
    {
        // Read one ADC sample
        adcVal = Read_ADC();

        // Check whether ADC conversion was successful
        if(adcVal == ADC_ERROR)
            return ADC_ERROR;       // Stop and return error if reading fails

        // Add the current ADC reading to the total sum
        sum += adcVal;
    }

    // Calculate and return the average ADC value
    return (sum / samples);
}
