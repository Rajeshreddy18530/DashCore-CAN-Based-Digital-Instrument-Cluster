
// Prevents multiple inclusion of this header file.
#ifndef ALERT_DEFINES_H
#define ALERT_DEFINES_H

// Selects GPIO port 0 for connecting the alert LEDs.
#define ALERT_PORT 0

// Selects GPIO function mode for the LED pins.
#define ALERT_PIN_FUNC 0

/* P0.16-P0.23 must be free from GLCD and other peripherals. */

// P0.16: LED indicating an engine overheat warning.
#define OVERHEAT_LED           16

// P0.17: LED indicating a low-fuel warning.
#define LOW_FUEL_LED           17

// P0.18: LED indicating that Node 1 is offline.
#define NODE1_OFFLINE_LED      18

// P0.19: LED indicating that Node 2 is offline.
#define NODE2_OFFLINE_LED      19

// P0.20: LED indicating a temperature sensor fault.
#define TEMP_SENSOR_LED        20

// P0.21: LED indicating a fuel sensor fault.
#define FUEL_SENSOR_LED        21

// P0.22: LED indicating a CAN communication fault.
#define COMM_FAULT_LED         22

// P0.23: LED indicating that Node 3 is alive and running.
#define ALIVE_LED              23


/* Mask covers only the eight LED GPIO pins. */

// Bit mask selecting GPIO pins P0.16 through P0.23.
#define ALERT_MASK 0x00FF0000UL

// Defines logic LOW as the LED ON state because LEDs are active LOW.
#define LED_ON 0

// Defines logic HIGH as the LED OFF state because LEDs are active LOW.
#define LED_OFF 1

/* Half of the one-second alive blink cycle, in milliseconds. */

// Defines the alive LED half-cycle duration as 500 milliseconds.
// The LED alternates ON and OFF every 500 milliseconds.
#define ALIVE_HALF_PERIOD 500UL


// Ends the header file inclusion guard.
#endif
