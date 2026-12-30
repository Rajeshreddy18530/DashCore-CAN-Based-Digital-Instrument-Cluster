
/* PinFunSet.c - Pin Function Selection for LPC2129 */

#include <LPC21xx.h>       // Includes LPC2129 hardware register definitions
#include "PinFunSet.h"     // Includes PinFunSet() function declaration


// Function to configure the functionality of a microcontroller pin.
// portNo  : GPIO port number.
// pinNo   : Pin number to be configured.
// pinFunc : Function number (0 to 3).
void PinFunSet(u32 portNo, u32 pinNo, u32 pinFunc)
{
    // Check whether the requested pin function is valid.
    // LPC2129 pin functions are selected using 2-bit values (0 to 3).
    if(pinFunc > 3)
        return;             // Exit if the function number is invalid.


    // Configure a pin belonging to Port 0.
    if(portNo == 0)
    {
        // Check whether the pin belongs to P0.0 through P0.15.
        if(pinNo <= 15)
        {
            // Configure the selected pin using PINSEL0.
            PINSEL0 = ((PINSEL0 & ~(3UL << (pinNo*2))) |
                       (pinFunc << (pinNo*2)));

            // Each pin uses 2 bits in PINSEL0.
            // First clear the selected 2 bits.
            // Then insert the required pin function.
        }

        // Check whether the pin belongs to P0.16 through P0.31.
        else if(pinNo >= 16 && pinNo <= 31)
        {
            // Configure the selected pin using PINSEL1.
            PINSEL1 = ((PINSEL1 & ~(3UL << ((pinNo-16)*2))) |
                       (pinFunc << ((pinNo-16)*2)));

            // PINSEL1 controls the functions of P0.16 to P0.31.
            // Subtract 16 to calculate the bit position.
        }
    }


    // Configure a pin belonging to Port 1.
    else if(portNo == 1)
    {
        // Check whether the pin belongs to P1.16 through P1.31.
        if(pinNo >= 16 && pinNo <= 31)
        {
            // Configure the selected pin using PINSEL2.
            PINSEL2 = ((PINSEL2 & ~(3UL << ((pinNo-16)*2))) |
                       (pinFunc << ((pinNo-16)*2)));

            // Clear the selected 2-bit field.
            // Insert the required pin function.
        }
    }
}
