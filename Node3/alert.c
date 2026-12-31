
// Includes LPC2129 register definitions.
#include <LPC21xx.h>

// Includes user-defined data types such as u8 and u32.
#include "types.h"

// Includes the GPIO pin configuration function.
#include "PinFunSet.h"

// Includes LED pin numbers, masks and alert configuration definitions.
#include "alert_defines.h"

// Includes alert initialization and LED update function declarations.
#include "alert.h"

// Includes Node 3 variables such as warning and fault status flags.
#include "node3.h"


// Function to initialize all alert LEDs.
void Init_Alert(void)
{
    // Loop variable used to configure each LED pin.
    u32 i;

    /* Select GPIO function for all eight consecutive LED pins. */

    // Configures all LED pins from OVERHEAT_LED to ALIVE_LED
    // to operate as GPIO pins.
    for(i = OVERHEAT_LED; i <= ALIVE_LED; i++)
        PinFunSet(ALERT_PORT, i, ALERT_PIN_FUNC);


    /* Active LOW: preload HIGH before enabling outputs. */

    // Sets all LED output pins HIGH before configuring them as outputs.
    // Since LEDs are active LOW, HIGH keeps them OFF.
    IO0SET = ALERT_MASK;

    // Configures all LED pins selected by ALERT_MASK as output pins.
    IO0DIR |= ALERT_MASK;
}


// Function to update alert LEDs according to the current system status.
void Update_Alert(u32 currentTime)
{
    // Initially, all alert LEDs are considered inactive.
    // Each active warning or fault sets its corresponding bit.
    u32 active = 0;


    /* Build an independent bit mask from supervised warning flags.
       Multiple LEDs may be active simultaneously. */

    // Checks whether an overheat warning is active.
    if(overheatWarning)

        // Sets the corresponding overheat LED bit in the active mask.
        active |= (1UL << OVERHEAT_LED);


    // Checks whether a low-fuel warning is active.
    if(lowFuelWarning)

        // Sets the corresponding low-fuel LED bit.
        active |= (1UL << LOW_FUEL_LED);


    /* Offline flags represent heartbeat loss, not sensor failure. */

    // Checks whether Node 1 is offline.
    if(node1Offline)

        // Sets the Node 1 offline LED bit.
        active |= (1UL << NODE1_OFFLINE_LED);


    // Checks whether Node 2 is offline.
    if(node2Offline)

        // Sets the Node 2 offline LED bit.
        active |= (1UL << NODE2_OFFLINE_LED);


    /* Sensor faults are qualified by node supervision. */

    // Checks whether the temperature sensor has a fault.
    if(tempSensorFault)

        // Sets the temperature sensor fault LED bit.
        active |= (1UL << TEMP_SENSOR_LED);


    // Checks whether the fuel sensor has a fault.
    if(fuelSensorFault)

        // Sets the fuel sensor fault LED bit.
        active |= (1UL << FUEL_SENSOR_LED);


    // Checks whether a communication fault is present.
    if(commFault)

        // Sets the communication fault LED bit.
        active |= (1UL << COMM_FAULT_LED);


    /* Non-blocking alive indication: 500 ms ON, 500 ms OFF. */

    // Checks the current time to determine the alive LED state.
    // The LED is active during even-numbered half-periods.
    if((currentTime / ALIVE_HALF_PERIOD) % 2 == 0)

        // Sets the alive LED bit in the active mask.
        active |= (1UL << ALIVE_LED);


    /* Set inactive outputs HIGH and active outputs LOW.
       Do not modify GPIO pins outside the LED mask. */

    // Sets inactive LED pins HIGH, switching those LEDs OFF.
    IO0SET = ALERT_MASK & ~active;

    // Sets active LED pins LOW, switching those LEDs ON.
    IO0CLR = active;
}
