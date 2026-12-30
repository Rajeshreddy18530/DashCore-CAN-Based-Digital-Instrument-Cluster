
/* node1_defines.h - Node 1 CAN message and timing configurations */

// Prevents multiple inclusion of this header file.
#ifndef NODE1_DEFINES_H
#define NODE1_DEFINES_H


/* CAN Message Identifiers */

// CAN identifier used to transmit the overheat warning status.
#define OVERHEAT_CAN_ID       0x100UL

// CAN identifier used to transmit temperature measurement data.
#define TEMP_CAN_ID           0x200UL

// CAN identifier used to transmit Node 1 heartbeat information.
#define HEARTBEAT_CAN_ID      0x700UL


/* CAN Data Length */

// Number of data bytes in the overheat warning message.
#define OVERHEAT_DLC          1

// Number of data bytes in the temperature message.
#define TEMP_DLC              3

// Number of data bytes in the heartbeat message.
#define HEARTBEAT_DLC         2


/* Overheat Warning Status */

// Indicates that the overheat warning is OFF.
#define OVERHEAT_CLEAR        0

// Indicates that the overheat warning is ON.
#define OVERHEAT_ACTIVE       1


/* Temperature Validity Flags */

// Bit 0 indicates that the temperature measurement is valid.
#define MEASUREMENT_VALID     (1U<<0)

// Bit 1 indicates that the temperature sensor has a fault.
#define SENSOR_FAULT          (1U<<1)


/* Heartbeat Status Bits */

// Bit 0 indicates that the application is operational.
#define APP_OPERATIONAL       (1U<<0)

// Bit 1 indicates that a temperature sensor fault is present.
#define STATUS_SENSOR_FAULT   (1U<<1)

// Bit 2 indicates that a CAN communication error is present.
#define STATUS_CAN_ERROR      (1U<<2)


/* Periodic Timing in Milliseconds */

// Defines the temperature sensor sampling interval as 1000 ms.
#define TEMP_SAMPLE_PERIOD    1000UL

// Defines the temperature CAN transmission period as 1000 ms.
#define TEMP_TX_PERIOD        1000UL

// Defines the overheat warning transmission period as 1000 ms.
#define OVERHEAT_TX_PERIOD    1000UL

// Defines the heartbeat transmission period as 1000 ms.
#define HEARTBEAT_PERIOD      1000UL


// Ends the header file inclusion guard.
#endif
