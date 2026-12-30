
// Prevents multiple inclusion of this header file.
#ifndef NODE2_H
#define NODE2_H

// Includes user-defined data types such as u8.
#include "types.h"

// Function declaration to send fuel percentage and sensor fault status.
// fuel: Fuel level percentage (0 to 100).
// sensorFault: Indicates whether the fuel sensor has a fault.
// Returns CAN transmission status.
u8 Send_Fuel(u8 fuel, u8 sensorFault);

// Function declaration to send low-fuel warning status.
// lowFuelWarning: Indicates whether the low-fuel warning is active.
// Returns CAN transmission status.
u8 Send_LowFuel(u8 lowFuelWarning);

// Function declaration to send Node 2 heartbeat information.
// sensorFault: Indicates fuel sensor fault status.
// canError: Indicates CAN communication error status.
// Returns CAN transmission status.
u8 Send_Heartbeat(u8 sensorFault, u8 canError);

// Ends the header file inclusion guard.
#endif
