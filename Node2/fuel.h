
// Prevents multiple inclusion of this header file.
#ifndef FUEL_H
#define FUEL_H

// Includes user-defined data types such as u8.
#include "types.h"

// Indicates an invalid fuel sensor reading.
#define FUEL_ERROR    255

// Function declaration to read the fuel level.
// Returns fuel percentage (0 to 100) or FUEL_ERROR.
u8 Read_Fuel(void);

// Function declaration to check and update the low-fuel warning status.
u8 Fuel_LowWarning(u8 fuel);

// Ends the header file inclusion guard.
#endif
