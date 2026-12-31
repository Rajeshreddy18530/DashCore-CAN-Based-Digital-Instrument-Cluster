
// Prevents multiple inclusion of this header file.
#ifndef NODE3_H
#define NODE3_H

// Includes user-defined data types such as u8, s16 and u32.
#include "types.h"

// Includes CAN frame structure and CAN communication definitions.
#include "can.h"


/* Temperature Information */

// Stores the received temperature value from Node 1.
extern s16 temperature;

// Stores the validity status of the received temperature measurement.
extern u8 tempValidity;


/* Fuel Information */

// Stores the received fuel percentage from Node 2.
extern u8 fuelPercentage;

// Stores the validity status of the received fuel measurement.
extern u8 fuelValidity;


/* Supervised Warning Information: shared by GLCD and LED driver. */

// Stores the supervised overheat warning status.
extern u8 overheatWarning;

// Stores the supervised low-fuel warning status.
extern u8 lowFuelWarning;


/* Warning stream supervision flags for debugger and diagnostics. */

// Indicates whether the overheat warning message has become stale.
extern u8 overheatStale;

// Indicates whether the low-fuel warning message has become stale.
extern u8 lowFuelStale;

// Indicates whether a valid overheat warning message has been received.
extern u8 overheatWarningReady;

// Indicates whether a valid low-fuel warning message has been received.
extern u8 lowFuelWarningReady;


/* Node 1 Heartbeat Information */

// Stores the received operational status of Node 1.
extern u8 node1Status;

// Stores the rolling counter received from Node 1.
extern u8 node1Counter;


/* Node 2 Heartbeat Information */

// Stores the received operational status of Node 2.
extern u8 node2Status;

// Stores the rolling counter received from Node 2.
extern u8 node2Counter;


/* Supervision Timestamps */

// Stores the system startup time.
extern u32 startupTime;

// Stores the time when the last Node 1 heartbeat was received.
extern u32 lastNode1HeartbeatTime;

// Stores the time when the last Node 2 heartbeat was received.
extern u32 lastNode2HeartbeatTime;

// Stores the time when the last temperature measurement was received.
extern u32 lastTempTime;

// Stores the time when the last fuel measurement was received.
extern u32 lastFuelTime;

// Stores the time when the Node 1 heartbeat counter last changed.
extern u32 lastNode1CounterTime;

// Stores the time when the Node 2 heartbeat counter last changed.
extern u32 lastNode2CounterTime;


/* Message Reception Flags */

// Indicates whether a Node 1 heartbeat message has been received.
extern u8 node1HeartbeatReceived;

// Indicates whether a Node 2 heartbeat message has been received.
extern u8 node2HeartbeatReceived;

// Indicates whether a temperature measurement message has been received.
extern u8 tempReceived;

// Indicates whether a fuel measurement message has been received.
extern u8 fuelReceived;


/* Node Offline Flags */

// Indicates whether Node 1 is considered offline.
extern u8 node1Offline;

// Indicates whether Node 2 is considered offline.
extern u8 node2Offline;


/* Measurement Stale Flags */

// Indicates whether the temperature measurement is outdated.
extern u8 tempStale;

// Indicates whether the fuel measurement is outdated.
extern u8 fuelStale;


/* Heartbeat Counter Fault Flags */

// Indicates whether the Node 1 heartbeat counter has stopped changing.
extern u8 node1CounterStuck;

// Indicates whether the Node 2 heartbeat counter has stopped changing.
extern u8 node2CounterStuck;


/* Measurement Availability Flags */

// Indicates whether a usable temperature measurement is available.
extern u8 tempAvailable;

// Indicates whether a usable fuel measurement is available.
extern u8 fuelAvailable;


/* Sensor Fault Flags */

// Indicates whether the temperature sensor has a fault.
extern u8 tempSensorFault;

// Indicates whether the fuel sensor has a fault.
extern u8 fuelSensorFault;


/* Communication Fault Flag */

// Indicates whether a communication fault has been detected.
extern u8 commFault;


/* Startup Grace Flag */

// Indicates whether the startup grace period is active.
extern u8 startupGrace;


/* Function Prototype */

// Function declaration to decode a received CAN frame.
// Returns the message decoding status.
u8 Decode_CAN_Message(CAN_Frame frame);


/* Supervision Function Prototypes */

// Initializes Node 1 and Node 2 supervision variables.
void Init_Supervision(void);

// Updates heartbeat, measurement and communication supervision.
// currentTime contains the current system time in milliseconds.
void Update_Supervision(u32 currentTime);


/* Heartbeat Transmission */

// Function declaration to send Node 3 heartbeat information.
// canError indicates the current CAN communication error status.
u8 Send_Heartbeat(u8 canError);


// Ends the header file inclusion guard.
#endif
