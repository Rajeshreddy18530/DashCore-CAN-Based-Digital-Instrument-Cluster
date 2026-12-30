
/* lm35.c - Source file for LM35 temperature sensor */

/* Includes LM35 function declarations and error definition. */
#include "lm35.h"

/* Includes LM35 configuration and temperature threshold definitions. */
#include "lm35_defines.h"

/* Includes ADC initialization and ADC reading function declarations. */
#include "adc.h"

/* Stores the previous overheat status.
   Initially, the overheat warning is OFF. */
static u8 overheat = 0;


/* Read LM35 Temperature */

/* Reads the LM35 sensor and returns temperature multiplied by 10. */
s16 Read_LM35(void)
{
    /* Variable for loop counting and ADC reading.
       sum stores the total of all ADC samples. */
    u32 i, adcVal, sum = 0;

    /* Stores the calculated temperature multiplied by 10. */
    s16 temp;

    /* Read multiple ADC samples */

    /* Reads the ADC multiple times to calculate an average value. */
    for(i = 0; i < LM35_SAMPLES; i++)
    {
        /* Reads the current ADC value. */
        adcVal = Read_ADC();

        /* Detect ADC error and saturation */

        /* Checks for zero ADC reading or maximum ADC saturation.
           Either condition is treated as an invalid sensor reading. */
        if(adcVal == 0 || adcVal >= ADC_MAX_VALUE)
            return LM35_ERROR;

        /* Adds the current ADC reading to the total sum. */
        sum += adcVal;
    }

    /* Average and convert to Temperature x 10 */

    /* Calculates the average ADC value and converts it into
       temperature multiplied by 10 using the LM35 voltage reference.

       The added half-denominator term provides rounding
       instead of simply truncating the result. */
    temp = (s16)((sum * LM35_VREF_MV +
                 (LM35_SAMPLES * ADC_MAX_VALUE)/2) /
                 (LM35_SAMPLES * ADC_MAX_VALUE));

    /* Validate temperature */

    /* Checks whether the calculated temperature is within
       the configured minimum and maximum limits. */
    if(temp < LM35_MIN_TEMP || temp > LM35_MAX_TEMP)
        return LM35_ERROR;

    /* Returns the valid temperature value multiplied by 10. */
    return temp;
}


/* Overheat Warning with Hysteresis */

/* Checks the temperature and updates the overheat warning status. */
u8 LM35_Overheat(s16 temp)
{
    /* If the sensor reading is invalid, maintain the previous
       overheat status without changing it. */
    if(temp == LM35_ERROR)
        return overheat;

    /* If temperature is above the ON threshold,
       activate the overheat warning. */
    if(temp > LM35_OVERHEAT_ON)
        overheat = 1;

    /* If temperature is below the OFF threshold,
       deactivate the overheat warning. */
    else if(temp < LM35_OVERHEAT_OFF)
        overheat = 0;

    /* Returns the current overheat warning status. */
    return overheat;
}
