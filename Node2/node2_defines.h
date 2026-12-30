
// Prevents multiple inclusion of this header file.
#ifndef NODE2_DEFINES_H
#define NODE2_DEFINES_H


/* Node2 CAN Message Identifiers */

// CAN identifier used to transmit the low-fuel warning.
#define LOW_FUEL_CAN_ID       0x110UL

// CAN identifier used to transmit fuel-level information.
#define FUEL_CAN_ID           0x210UL

// CAN identifier used to transmit Node 2 heartbeat information.
#define HEARTBEAT_CAN_ID      0x701UL


/* CAN Data Length Codes */

// Number of data bytes in the low-fuel warning message.
#define LOW_FUEL_DLC          1

// Number of data bytes in the fuel-level message.
#define FUEL_DLC              2

// Number of data bytes in the heartbeat message.
#define HEARTBEAT_DLC         2


/* Measurement Validity Flags */

// Bit 0 indicates that the fuel measurement is valid.
#define MEASUREMENT_VALID     (1<<0)

// Bit 1 indicates that the fuel sensor has a fault.
#define SENSOR_FAULT          (1<<1)


/* Heartbeat Status Flags */

// Bit 0 indicates that the Node 2 application is operational.
#define APP_OPERATIONAL       (1<<0)

// Bit 1 indicates that a fuel sensor fault is present.
#define STATUS_SENSOR_FAULT   (1<<1)

// Bit 2 indicates that a CAN communication error is present.
#define STATUS_CAN_ERROR      (1<<2)


/* Node2 Timing Requirements (ms) */

// Defines the fuel sensor sampling interval as 500 milliseconds.
#define FUEL_SAMPLE_PERIOD    500UL

// Defines the fuel CAN transmission period as 500 milliseconds.
#define FUEL_TX_PERIOD        500UL

// Defines the low-fuel warning transmission period as 1000 milliseconds.
#define LOW_FUEL_TX_PERIOD    1000UL

// Defines the heartbeat transmission period as 1000 milliseconds.
#define HEARTBEAT_PERIOD      1000UL


// Ends the header file inclusion guard.
#endif
