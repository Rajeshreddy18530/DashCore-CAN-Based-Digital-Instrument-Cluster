
// Prevents multiple inclusion of this header file.
#ifndef NODE3_DEFINES_H
#define NODE3_DEFINES_H


/* CAN Message Identifiers */

// CAN ID used for receiving the overheat warning from Node 1.
#define OVERHEAT_CAN_ID       0x100UL

// CAN ID used for receiving the low-fuel warning from Node 2.
#define LOW_FUEL_CAN_ID       0x110UL

// CAN ID used for receiving temperature measurements from Node 1.
#define TEMP_CAN_ID           0x200UL

// CAN ID used for receiving fuel measurements from Node 2.
#define FUEL_CAN_ID           0x210UL

// CAN ID used for receiving Node 1 heartbeat messages.
#define NODE1_HEARTBEAT_ID    0x700UL

// CAN ID used for receiving Node 2 heartbeat messages.
#define NODE2_HEARTBEAT_ID    0x701UL

// CAN ID used for Node 3 heartbeat messages.
#define NODE3_HEARTBEAT_ID    0x702UL


/* CAN Data Length Codes */

// Number of data bytes in the overheat warning message.
#define OVERHEAT_DLC          1

// Number of data bytes in the low-fuel warning message.
#define LOW_FUEL_DLC          1

// Number of data bytes in the temperature measurement message.
#define TEMP_DLC              3

// Number of data bytes in the fuel measurement message.
#define FUEL_DLC              2

// Number of data bytes in heartbeat messages.
#define HEARTBEAT_DLC         2


/* Measurement Validity Flags */

// Bit 0 indicates that the measurement is valid.
#define MEASUREMENT_VALID     (1U << 0)

// Bit 1 indicates that the sensor has a fault.
#define SENSOR_FAULT          (1U << 1)

// Mask used to extract the two measurement validity bits.
#define VALIDITY_MASK         0x03U


/* Heartbeat Status Flags */

// Bit 0 indicates that the application is operational.
#define APP_OPERATIONAL       (1U << 0)

// Bit 1 indicates that a sensor fault is present.
#define STATUS_SENSOR_FAULT   (1U << 1)

// Bit 2 indicates that a CAN communication error is present.
#define STATUS_CAN_ERROR      (1U << 2)

// Mask used to extract the three heartbeat status bits.
#define STATUS_MASK           0x07U


/* Measurement Limits */

// Defines the minimum valid temperature as 0.
// Temperature is represented as temperature multiplied by 10.
#define TEMP_MIN              0

// Defines the maximum valid temperature as 1500 (150.0°C).
#define TEMP_MAX              1500

// Defines the maximum valid fuel percentage as 100%.
#define FUEL_MAX              100


/* Invalid Measurement Values */

// Represents an invalid temperature measurement (-32768).
#define TEMP_ERROR            (-32767 - 1)

// Represents an invalid fuel measurement (255).
#define FUEL_ERROR            0xFF


/* Warning States */

// Represents an inactive warning condition.
#define WARNING_OFF           0

// Represents an active warning condition.
#define WARNING_ON            1


/* Message Decoding Status */

// Indicates successful CAN message decoding.
#define DECODE_OK             0

// Indicates that the received CAN message contains invalid data.
#define DECODE_INVALID        1

// Indicates that the received CAN identifier is not recognized.
#define DECODE_UNKNOWN_ID     2


/* Supervision Timing Configuration */

// Defines the maximum allowed time without a heartbeat: 3000 ms.
#define HEARTBEAT_TIMEOUT       3000UL

// Defines the maximum allowed time without a measurement: 3000 ms.
#define MEASUREMENT_TIMEOUT     3000UL

// Warning frames are refreshed every second by both sensor nodes.

// Defines the maximum allowed time without a warning frame: 3000 ms.
#define WARNING_TIMEOUT         3000UL

// Defines the timeout used for monitoring heartbeat counter updates.
#define COUNTER_TIMEOUT         3000UL

// Defines the initial grace period before declaring nodes offline.
#define STARTUP_GRACE_PERIOD    3000UL


/* Heartbeat Transmission Timing */

// Defines the heartbeat transmission interval as 1000 milliseconds.
#define HEARTBEAT_PERIOD        1000UL


// Ends the header file inclusion guard.
#endif
