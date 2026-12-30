
// Includes fuel function declarations and FUEL_ERROR definition.
#include "fuel.h"

// Includes fuel calibration values, filtering parameters and warning thresholds.
#include "fuel_defines.h"

// Includes ADC reading function declarations.
#include "adc.h"


// Function to read the fuel sensor and calculate fuel percentage.
u8 Read_Fuel(void)
{
    // Loop counter, stores individual ADC readings and their total.
    u32 i, adcVal, sum = 0;

    // Stores the current ADC reading with signed long integer precision.
    signed long int currentADC;

    // Stores the calculated fuel percentage.
    signed long int fuel;

    // Static variable stores the filtered ADC value between function calls.
    static signed long int filteredADC = 0;

    // Indicates whether the digital filter has been initialized.
    // Initially, the filter is not initialized.
    static u8 filterInitialized = 0;


    /* Validate Calibration */

    // Checks whether empty and full calibration values are identical.
    // If both values are equal, fuel percentage cannot be calculated.
    if(FUEL_EMPTY_ADC == FUEL_FULL_ADC)
        return FUEL_ERROR;


    /* Read and Validate ADC Samples */

    // Reads multiple ADC samples to obtain a stable measurement.
    for(i = 0; i < FUEL_SAMPLES; i++)
    {
        // Reads the current ADC value from the fuel sensor.
        adcVal = Read_ADC();

        // Checks whether the ADC value is outside the acceptable range.
        if(adcVal < FUEL_ADC_MIN ||
           adcVal > FUEL_ADC_MAX)
        {
            // Resets the filter initialization status after a sensor fault.
            filterInitialized = 0;

            // Returns an error indicating an invalid fuel sensor reading.
            return FUEL_ERROR;
        }

        // Adds the current ADC reading to the total sum.
        sum += adcVal;
    }


    /* Calculate Average with Fractional Precision */

    // Calculates the average ADC value and multiplies it by the
    // filter scale to preserve fractional precision.
    currentADC = (signed long int)
                 ((sum * FUEL_FILTER_SCALE) /
                  FUEL_SAMPLES);


    /* Initialize Digital Filter */

    // Checks whether the digital filter has not been initialized.
    if(filterInitialized == 0)
    {
        // Uses the first valid ADC measurement as the initial filtered value.
        filteredADC = currentADC;

        // Marks the digital filter as initialized.
        filterInitialized = 1;
    }


    /* Apply Digital Low Pass Filter */

    // Executes when the filter has already been initialized.
    else
    {
        // Updates the filtered ADC value gradually.
        // This reduces sudden changes and noise in the sensor reading.
        filteredADC +=
            (currentADC - filteredADC) /
            FUEL_FILTER_DIV;
    }


    /* Convert ADC Value into Fuel Percentage */

    // Converts the filtered ADC reading into fuel percentage.
    // FUEL_EMPTY_ADC represents 0% and FUEL_FULL_ADC represents 100%.
    // FUEL_FILTER_SCALE is used to maintain fractional precision.
    fuel = ((filteredADC -
             FUEL_EMPTY_ADC * FUEL_FILTER_SCALE) *
             FUEL_MAX_PERCENT) /
           ((FUEL_FULL_ADC - FUEL_EMPTY_ADC) *
             FUEL_FILTER_SCALE);


    /* Limit Fuel Percentage */

    // Checks whether the calculated fuel percentage is below the minimum.
    if(fuel < FUEL_MIN_PERCENT)

        // Limits the fuel percentage to the minimum value.
        fuel = FUEL_MIN_PERCENT;

    // Checks whether the calculated fuel percentage exceeds the maximum.
    else if(fuel > FUEL_MAX_PERCENT)

        // Limits the fuel percentage to the maximum value.
        fuel = FUEL_MAX_PERCENT;

    // Converts the calculated percentage into an unsigned 8-bit value
    // and returns it.
    return (u8)fuel;
}


// Function to check and update the low-fuel warning status.
u8 Fuel_LowWarning(u8 fuel)
{
    // Static variable remembers the previous low-fuel warning state.
    // Initially, the warning is OFF.
    static u8 lowFuelWarning = 0;


    /* Retain Previous Warning During Sensor Fault */

    // Checks whether the fuel value is outside the valid percentage range.
    if(fuel > FUEL_MAX_PERCENT)

        // Returns the previous warning status without changing it.
        return lowFuelWarning;


    /* Apply Low Fuel Hysteresis */

    // Checks whether the fuel percentage is below the warning ON threshold.
    if(fuel < LOW_FUEL_ON)

        // Activates the low-fuel warning.
        lowFuelWarning = 1;

    // Checks whether the fuel percentage is above the warning OFF threshold.
    else if(fuel > LOW_FUEL_OFF)

        // Deactivates the low-fuel warning.
        lowFuelWarning = 0;

    // Returns the current low-fuel warning status.
    return lowFuelWarning;
}
