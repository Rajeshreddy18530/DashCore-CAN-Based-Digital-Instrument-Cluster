/* PinFunSet.h - Function declaration for pin configuration in LPC2129 */

#ifndef PINFUNSET_H
#define PINFUNSET_H
// Prevents this header file from being included multiple times.

#include "types.h"
// Includes user-defined data types such as u32.

// Function to configure the functionality of a microcontroller pin.
// portNo  : Specifies the GPIO port number.
// pinNo   : Specifies the pin number.
// pinFunc : Specifies the required pin function (0 to 3).
void PinFunSet(u32 portNo, u32 pinNo, u32 pinFunc);

#endif
// Ends header file protection.
