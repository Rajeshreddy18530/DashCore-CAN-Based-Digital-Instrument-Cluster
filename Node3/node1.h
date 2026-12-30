/* node1.h - Function declarations for Node 1 (Temperature Monitoring) */

#ifndef NODE1_H
#define NODE1_H
// Prevents this header file from being included multiple times.

#include "types.h"
// Includes user-defined data types such as u8 and s16.

/* Function Declarations */

// Function to transmit temperature data through CAN.
// temperature: Temperature value multiplied by 10.
// sensorFault: Indicates whether the temperature sensor has a fault.
// Returns u8 status indicating the transmission result.
u8 Send_Temperature(s16 temperature, u8 sensorFault);

// Function to transmit the overheat warning status through CAN.
// overheatWarning: 1 indicates overheat; 0 indicates normal condition.
// Returns u8 status indicating the transmission result.
u8 Send_Overheat(u8 overheatWarning);

// Function to transmit Node 1 heartbeat/status information through CAN.
// sensorFault: Indicates whether the temperature sensor has a fault.
// canError: Indicates whether a CAN communication error has occurred.
// Returns u8 status indicating the transmission result.
u8 Send_Heartbeat(u8 sensorFault, u8 canError);

#endif
// Ends the header file protection.
