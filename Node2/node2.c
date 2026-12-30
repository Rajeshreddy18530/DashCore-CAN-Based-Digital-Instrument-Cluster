
// Includes Node 2 function declarations.
#include "node2.h"

// Includes Node 2 CAN identifiers, DLC values and status definitions.
#include "node2_defines.h"

// Includes fuel sensor error definitions.
#include "fuel.h"

// Includes CAN frame structure and CAN transmission functions.
#include "can.h"


/* Send Node2 Fuel Measurement CAN Message */

// Function to send fuel percentage and sensor fault information through CAN.
u8 Send_Fuel(u8 fuel, u8 sensorFault)
{
    // Creates a CAN frame and initializes all members to zero.
    CAN_Frame frame = {0};

    // Assigns the fuel measurement CAN message identifier.
    frame.id = FUEL_CAN_ID;

    // Sets the number of data bytes in the fuel message.
    frame.dlc = FUEL_DLC;


    /* Pack Fuel Measurement and Validity */

    // Checks whether the sensor has a fault or fuel percentage is invalid.
    if(sensorFault || fuel > 100)
    {
        // Stores the fuel error value in the first data byte.
        frame.data[0] = FUEL_ERROR;

        // Sets the sensor fault flag in the second data byte.
        frame.data[1] = SENSOR_FAULT;
    }
    else
    {
        // Stores the valid fuel percentage in the first data byte.
        frame.data[0] = fuel;

        // Sets the measurement valid flag in the second data byte.
        frame.data[1] = MEASUREMENT_VALID;
    }

    // Transmits the fuel measurement CAN frame.
    // Returns the CAN transmission status.
    return CAN_Tx(frame);
}


/* Send Node2 Low Fuel Warning CAN Message */

// Function to send low-fuel warning status through CAN.
u8 Send_LowFuel(u8 lowFuelWarning)
{
    // Creates a CAN frame and initializes all members to zero.
    CAN_Frame frame = {0};

    // Assigns the low-fuel warning CAN message identifier.
    frame.id = LOW_FUEL_CAN_ID;

    // Sets the number of data bytes in the low-fuel message.
    frame.dlc = LOW_FUEL_DLC;

    // Checks whether the low-fuel warning is active.
    if(lowFuelWarning)

        // Stores 1 to indicate that the low-fuel warning is ON.
        frame.data[0] = 1;

    else

        // Stores 0 to indicate that the low-fuel warning is OFF.
        frame.data[0] = 0;

    // Transmits the low-fuel warning CAN frame.
    // Returns the CAN transmission status.
    return CAN_Tx(frame);
}


/* Send Node2 Heartbeat CAN Message */

// Function to send Node 2 operational and error status through CAN.
u8 Send_Heartbeat(u8 sensorFault, u8 canError)
{
    // Creates a CAN frame and initializes all members to zero.
    CAN_Frame frame = {0};

    // Static variable retains its value between function calls.
    // It is used to identify successive heartbeat messages.
    static u8 rollingCounter = 0;

    // Assigns the heartbeat CAN message identifier.
    frame.id = HEARTBEAT_CAN_ID;

    // Sets the number of data bytes in the heartbeat message.
    frame.dlc = HEARTBEAT_DLC;


    /* Application Operational Status */

    // Sets the application operational status bit.
    frame.data[0] = APP_OPERATIONAL;


    /* Update Sensor Fault Status */

    // Checks whether the fuel sensor has a fault.
    if(sensorFault)

        // Sets the sensor fault status bit.
        frame.data[0] |= STATUS_SENSOR_FAULT;


    /* Update CAN Error Status */

    // Checks the supplied CAN error flag and current CAN controller status.
    if(canError || CAN_Error_Status())

        // Sets the CAN error status bit.
        frame.data[0] |= STATUS_CAN_ERROR;


    /* Pack Heartbeat Rolling Counter */

    // Stores the current rolling counter in the second data byte.
    frame.data[1] = rollingCounter;

    // Increments the rolling counter for the next heartbeat message.
    rollingCounter++;

    // Transmits the heartbeat CAN frame.
    // Returns the CAN transmission status.
    return CAN_Tx(frame);
}
