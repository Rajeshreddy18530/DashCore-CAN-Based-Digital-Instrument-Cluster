/* node1.c - Source file for Node 1 CAN communication */

// Includes function declarations for Node 1.
#include "node1.h"

// Includes CAN message IDs, DLC values and status definitions.
#include "node1_defines.h"

// Includes CAN frame structure and CAN transmission functions.
#include "can.h"

// Includes LM35 sensor error definitions and functions.
#include "lm35.h"


/* Send Temperature CAN Message */

// Function to send temperature and sensor fault information through CAN.
u8 Send_Temperature(s16 temperature, u8 sensorFault)
{
    // Creates a CAN frame and initializes all its members to zero.
    CAN_Frame frame = {0};

    // Variable to temporarily store temperature as a 16-bit value.
    u16 tempData;

    // Assigns the temperature CAN message ID.
    frame.id = TEMP_CAN_ID;

    // Sets the number of data bytes in the CAN message.
    frame.dlc = TEMP_DLC;

    /* Convert Signed Temperature to Raw 16-bit Data */

    // Converts signed temperature into its 16-bit representation.
    tempData = (u16)temperature;

    /* Pack Temperature in Little-Endian Format */

    // Stores the lower 8 bits of temperature in the first byte.
    frame.data[0] = (u8)(tempData & 0xFFU);

    // Stores the upper 8 bits of temperature in the second byte.
    frame.data[1] = (u8)(tempData >> 8);

    /* Set Temperature Validity Flags */

    // Checks whether the sensor has failed or temperature is invalid.
    if(sensorFault || temperature == LM35_ERROR)

        // Sets the sensor fault flag in the third data byte.
        frame.data[2] = SENSOR_FAULT;

    else
        // Indicates that the temperature measurement is valid.
        frame.data[2] = MEASUREMENT_VALID;

    // Transmits the prepared CAN frame and returns transmission status.
    return CAN_Tx(frame);
}


/* Send Overheat Warning CAN Message */

// Function to send the overheat warning status through CAN.
u8 Send_Overheat(u8 overheatWarning)
{
    // Creates a CAN frame and initializes all its members to zero.
    CAN_Frame frame = {0};

    // Assigns the overheat warning CAN message ID.
    frame.id = OVERHEAT_CAN_ID;

    // Sets the number of data bytes in the CAN message.
    frame.dlc = OVERHEAT_DLC;

    // Checks whether the overheat warning is active.
    if(overheatWarning)

        // Stores the active overheat warning value in the first byte.
        frame.data[0] = OVERHEAT_ACTIVE;

    else
        // Stores the clear overheat warning value in the first byte.
        frame.data[0] = OVERHEAT_CLEAR;

    // Transmits the CAN frame and returns transmission status.
    return CAN_Tx(frame);
}


/* Send Node1 Heartbeat CAN Message */

// Function to send Node 1 operational and error status through CAN.
u8 Send_Heartbeat(u8 sensorFault, u8 canError)
{
    // Creates a CAN frame and initializes all its members to zero.
    CAN_Frame frame = {0};

    // Static variable maintains its value between function calls.
    // It is used to identify successive heartbeat messages.
    static u8 rollingCounter = 0;

    // Assigns the heartbeat CAN message ID.
    frame.id = HEARTBEAT_CAN_ID;

    // Sets the number of data bytes in the heartbeat message.
    frame.dlc = HEARTBEAT_DLC;

    /* Application Operational Status */

    // Sets the initial application status as operational.
    frame.data[0] = APP_OPERATIONAL;

    /* Update Sensor Fault Status */

    // Checks whether the temperature sensor has a fault.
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

    // Transmits the heartbeat CAN frame and returns transmission status.
    return CAN_Tx(frame);
}
