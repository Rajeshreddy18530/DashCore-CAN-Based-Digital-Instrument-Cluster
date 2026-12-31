/* Include Node 3 declarations, CAN frame definitions, and shared variables. */
#include "node3.h"
/* Include Node 3 CAN identifiers, limits, flags, and timeout definitions. */
#include "node3_defines.h"
/* Include the timer interface used for supervision timestamps. */
#include "timer.h"

/* Temperature Information */

/* Store the latest decoded temperature; TEMP_ERROR means no valid reading. */
s16 temperature = TEMP_ERROR;
/* Store the validity status received with the temperature message. */
u8 tempValidity = 0;

/* Fuel Information */

/* Store the latest fuel percentage; FUEL_ERROR indicates invalid data. */
u8 fuelPercentage = FUEL_ERROR;
/* Store the validity status received with the fuel message. */
u8 fuelValidity = 0;

/* Warning Information */

/* Public overheat warning state used by the dashboard and alert logic. */
u8 overheatWarning = WARNING_OFF;
/* Public low-fuel warning state used by the dashboard and alert logic. */
u8 lowFuelWarning = WARNING_OFF;

/* Raw CAN warnings are private; public warnings are supervised. */
/* Keep the latest raw overheat warning received from Node 1. */
static u8 rawOverheatWarning;
/* Keep the latest raw low-fuel warning received from Node 2. */
static u8 rawLowFuelWarning;
/* Record when the most recent overheat warning frame arrived. */
static u32 lastOverheatTime;
/* Record when the most recent low-fuel warning frame arrived. */
static u32 lastLowFuelTime;
/* Indicate whether an overheat warning frame has been received. */
static u8 overheatReceived;
/* Indicate whether a low-fuel warning frame has been received. */
static u8 lowFuelReceived;

/* Missing or expired warning streams (independent of measurements). */
/* Set when the overheat warning stream is missing or expired. */
u8 overheatStale;
/* Set when the low-fuel warning stream is missing or expired. */
u8 lowFuelStale;
/* Indicate that temperature data and its warning stream are both usable. */
u8 overheatWarningReady;
/* Indicate that fuel data and its warning stream are both usable. */
u8 lowFuelWarningReady;

/* Node 1 Heartbeat Information */

/* Store the latest status flags reported by Node 1. */
u8 node1Status = 0;
/* Store the latest rolling heartbeat counter from Node 1. */
u8 node1Counter = 0;

/* Node 2 Heartbeat Information */

/* Store the latest status flags reported by Node 2. */
u8 node2Status = 0;
/* Store the latest rolling heartbeat counter from Node 2. */
u8 node2Counter = 0;

/* Supervision Timestamps */

/* Save the time at which Node 3 supervision is initialized. */
u32 startupTime;

/* Save the reception time of the latest Node 1 heartbeat. */
u32 lastNode1HeartbeatTime;
/* Save the reception time of the latest Node 2 heartbeat. */
u32 lastNode2HeartbeatTime;

/* Save the reception time of the latest temperature measurement. */
u32 lastTempTime;
/* Save the reception time of the latest fuel measurement. */
u32 lastFuelTime;

/* Save the time when Node 1 heartbeat counter last changed. */
u32 lastNode1CounterTime;
/* Save the time when Node 2 heartbeat counter last changed. */
u32 lastNode2CounterTime;

/* Message Reception Flags */

/* Flag indicating that at least one Node 1 heartbeat was received. */
u8 node1HeartbeatReceived;
/* Flag indicating that at least one Node 2 heartbeat was received. */
u8 node2HeartbeatReceived;

/* Flag indicating that a temperature message was received. */
u8 tempReceived;
/* Flag indicating that a fuel message was received. */
u8 fuelReceived;

/* Node Offline Flags */

/* Flag indicating that Node 1 heartbeat has timed out. */
u8 node1Offline;
/* Flag indicating that Node 2 heartbeat has timed out. */
u8 node2Offline;

/* Measurement Stale Flags */

/* Flag indicating that temperature data is missing or too old. */
u8 tempStale;
/* Flag indicating that fuel data is missing or too old. */
u8 fuelStale;

/* Heartbeat Counter Fault Flags */

/* Flag indicating that Node 1 heartbeat counter stopped changing. */
u8 node1CounterStuck;
/* Flag indicating that Node 2 heartbeat counter stopped changing. */
u8 node2CounterStuck;

/* Measurement Availability Flags */

/* Flag indicating that temperature data passed all validity checks. */
u8 tempAvailable;
/* Flag indicating that fuel data passed all validity checks. */
u8 fuelAvailable;

/* Sensor Fault Flags */

/* Flag indicating a confirmed temperature sensor fault. */
u8 tempSensorFault;
/* Flag indicating a confirmed fuel sensor fault. */
u8 fuelSensorFault;

/* Communication Fault Flag */

/* Overall communication fault reported by Node 3. */
u8 commFault;

/* Startup Grace Flag */

/* Suppress offline/stale timeout decisions during startup grace period. */
u8 startupGrace;

/* Initialize timestamps and clear all supervision and fault flags. */
void Init_Supervision(void)
{
    /* Capture the current timer value as the supervision start time. */
    startupTime = Read_Timer0();

    lastNode1HeartbeatTime = startupTime;
    lastNode2HeartbeatTime = startupTime;

    lastTempTime = startupTime;
    lastFuelTime = startupTime;

    lastNode1CounterTime = startupTime;
    lastNode2CounterTime = startupTime;

    /* Mark Node 1 heartbeat as not yet received. */
    node1HeartbeatReceived = 0;
    /* Mark Node 2 heartbeat as not yet received. */
    node2HeartbeatReceived = 0;

    /* Mark temperature data as not yet received. */
    tempReceived = 0;
    /* Mark fuel data as not yet received. */
    fuelReceived = 0;

    /* Clear the previous Node 1 offline result before checking its timeout. */
    node1Offline = 0;
    /* Clear the previous Node 2 offline result before checking its timeout. */
    node2Offline = 0;

    /* Clear the previous temperature stale result before checking freshness. */
    tempStale = 0;
    /* Clear the previous fuel stale result before checking freshness. */
    fuelStale = 0;

    /* Clear the previous Node 1 counter fault before checking it again. */
    node1CounterStuck = 0;
    /* Clear the previous Node 2 counter fault before checking it again. */
    node2CounterStuck = 0;

    /* Assume temperature is unavailable until every check passes. */
    tempAvailable = 0;
    /* Assume fuel is unavailable until every check passes. */
    fuelAvailable = 0;

    /* Recalculate temperature sensor fault using current node status. */
    tempSensorFault = 0;
    /* Recalculate fuel sensor fault using current node status. */
    fuelSensorFault = 0;

    /* Clear the overall communication fault before evaluating all sources. */
    commFault = 0;

    /* Enable the startup grace period while remote nodes begin transmitting. */
    startupGrace = 1;
    overheatWarningReady = 0;
    lowFuelWarningReady = 0;
    overheatStale = 0;
    lowFuelStale = 0;
    overheatReceived = 0;
    lowFuelReceived = 0;
    /* Default to no overheat warning until a valid supervised warning is present. */
    overheatWarning = WARNING_OFF;
    /* Default to no low-fuel warning until a valid supervised warning is present. */
    lowFuelWarning = WARNING_OFF;
}


/* Validate and decode a received CAN frame according to its identifier. */
u8 Decode_CAN_Message(CAN_Frame frame)
{
    s16 temp;
    u8 flags;
    u32 currentTime;

    /* Read the current timer value for message supervision timestamps. */
    currentTime = Read_Timer0();

    /* Temperature Measurement */

    if(frame.id == TEMP_CAN_ID)
    {
        /* Reject temperature frames with an unexpected data length. */
        if(frame.dlc != TEMP_DLC)
            return DECODE_INVALID;

        /* Read the temperature validity/status byte. */
        flags = frame.data[2];

        /* Reject unsupported bits in the validity field. */
        if(flags & ~VALIDITY_MASK)
            return DECODE_INVALID;

        /* Combine the two data bytes into a signed temperature value. */
        temp = (s16)(((u16)frame.data[1] << 8) |
                           frame.data[0]);

        if(flags == MEASUREMENT_VALID)
        {
            /* Reject temperature values outside the configured valid range. */
            if(temp < TEMP_MIN ||
               temp > TEMP_MAX)
            {
                return DECODE_INVALID;
            }

            /* Store the valid temperature measurement. */
            temperature = temp;
        }
        else if(flags == SENSOR_FAULT)
        {
            /* Mark the temperature reading as a sensor fault. */
            temperature = TEMP_ERROR;
        }
        else
        {
            return DECODE_INVALID;
        }

        /* Save the validity state for later supervision checks. */
        tempValidity = flags;

        /* Refresh the temperature message timestamp. */
        lastTempTime = currentTime;
        /* Record that a temperature message has arrived. */
        tempReceived = 1;
    }

    /* Fuel Measurement */

    else if(frame.id == FUEL_CAN_ID)
    {
        /* Reject fuel frames with an unexpected data length. */
        if(frame.dlc != FUEL_DLC)
            return DECODE_INVALID;

        /* Read the fuel validity/status byte. */
        flags = frame.data[1];

        /* Reject unsupported bits in the validity field. */
        if(flags & ~VALIDITY_MASK)
            return DECODE_INVALID;

        if(flags == MEASUREMENT_VALID)
        {
            /* Reject fuel percentages above the allowed maximum. */
            if(frame.data[0] > FUEL_MAX)
                return DECODE_INVALID;

            /* Store the valid fuel percentage. */
            fuelPercentage = frame.data[0];
        }
        else if(flags == SENSOR_FAULT)
        {
            /* Mark the fuel reading as a sensor fault. */
            fuelPercentage = FUEL_ERROR;
        }
        else
        {
            return DECODE_INVALID;
        }

        /* Save the fuel validity state for supervision checks. */
        fuelValidity = flags;

        /* Refresh the fuel message timestamp. */
        lastFuelTime = currentTime;
        /* Record that a fuel message has arrived. */
        fuelReceived = 1;
    }

    /* Overheat Warning */

    else if(frame.id == OVERHEAT_CAN_ID)
    {
        /* Reject overheat warning frames with an unexpected length. */
        if(frame.dlc != OVERHEAT_DLC)
            return DECODE_INVALID;

        /* Accept only defined warning states. */
        if(frame.data[0] > WARNING_ON)
            return DECODE_INVALID;

        /* Store the raw overheat warning state from Node 1. */
        rawOverheatWarning = frame.data[0];
        /* Refresh the overheat warning timestamp. */
        lastOverheatTime = currentTime;
        /* Record that an overheat warning frame has arrived. */
        overheatReceived = 1;
    }

    /* Low Fuel Warning */

    else if(frame.id == LOW_FUEL_CAN_ID)
    {
        /* Reject low-fuel warning frames with an unexpected length. */
        if(frame.dlc != LOW_FUEL_DLC)
            return DECODE_INVALID;

        /* Accept only defined warning states. */
        if(frame.data[0] > WARNING_ON)
            return DECODE_INVALID;

        /* Store the raw low-fuel warning state from Node 2. */
        rawLowFuelWarning = frame.data[0];
        /* Refresh the low-fuel warning timestamp. */
        lastLowFuelTime = currentTime;
        /* Record that a low-fuel warning frame has arrived. */
        lowFuelReceived = 1;
    }

    /* Node 1 Heartbeat */

    else if(frame.id == NODE1_HEARTBEAT_ID)
    {
        /* Reject heartbeat frames with an unexpected data length. */
        if(frame.dlc != HEARTBEAT_DLC)
            return DECODE_INVALID;

        /* Reject unsupported status bits in the heartbeat frame. */
        if(frame.data[0] & ~STATUS_MASK)
            return DECODE_INVALID;

        if(!node1HeartbeatReceived ||
           node1Offline ||
           node1Counter != frame.data[1])
        {
            lastNode1CounterTime = currentTime;
        }

        /* Update Node 1 application and error status flags. */
        node1Status = frame.data[0];
        /* Save Node 1 rolling counter for stuck-counter detection. */
        node1Counter = frame.data[1];

        /* Refresh the Node 1 heartbeat timeout timestamp. */
        lastNode1HeartbeatTime = currentTime;

        /* Mark Node 1 as having sent at least one heartbeat. */
        node1HeartbeatReceived = 1;
    }

    /* Node 2 Heartbeat */

    else if(frame.id == NODE2_HEARTBEAT_ID)
    {
        /* Reject heartbeat frames with an unexpected data length. */
        if(frame.dlc != HEARTBEAT_DLC)
            return DECODE_INVALID;

        /* Reject unsupported status bits in the heartbeat frame. */
        if(frame.data[0] & ~STATUS_MASK)
            return DECODE_INVALID;

        if(!node2HeartbeatReceived ||
           node2Offline ||
           node2Counter != frame.data[1])
        {
            lastNode2CounterTime = currentTime;
        }

        /* Update Node 2 application and error status flags. */
        node2Status = frame.data[0];
        /* Save Node 2 rolling counter for stuck-counter detection. */
        node2Counter = frame.data[1];

        /* Refresh the Node 2 heartbeat timeout timestamp. */
        lastNode2HeartbeatTime = currentTime;

        /* Mark Node 2 as having sent at least one heartbeat. */
        node2HeartbeatReceived = 1;
    }

    /* Unknown CAN Identifier */

    else
    {
        return DECODE_UNKNOWN_ID;
    }

    return DECODE_OK;
}

/* Check node heartbeats, measurement freshness, sensor status, and CAN health. */
void Update_Supervision(u32 currentTime)
{
    /* Remember availability before recalculating this iteration. */
    /* Preserve previous temperature availability to detect a transition to invalid. */
    u8 previousTempAvailable = tempAvailable;
    /* Preserve previous fuel availability to detect a transition to invalid. */
    u8 previousFuelAvailable = fuelAvailable;

    /* Startup Grace Period */

    if(startupGrace)
    {
        if((currentTime - startupTime) >
           STARTUP_GRACE_PERIOD)
        {
            startupGrace = 0;
        }
    }

    /* Node 1 Heartbeat Supervision */

    /* Clear the previous Node 1 offline result before checking its timeout. */
    node1Offline = 0;

    if(!startupGrace)
    {
        if(!node1HeartbeatReceived ||
           ((currentTime -
             lastNode1HeartbeatTime) >
             HEARTBEAT_TIMEOUT))
        {
            node1Offline = 1;
        }
    }

    /* Node 2 Heartbeat Supervision */

    /* Clear the previous Node 2 offline result before checking its timeout. */
    node2Offline = 0;

    if(!startupGrace)
    {
        if(!node2HeartbeatReceived ||
           ((currentTime -
             lastNode2HeartbeatTime) >
             HEARTBEAT_TIMEOUT))
        {
            node2Offline = 1;
        }
    }

    /* Temperature Measurement Supervision */

    /* Clear the previous temperature stale result before checking freshness. */
    tempStale = 0;

    if(!startupGrace)
    {
        if(!tempReceived ||
           ((currentTime - lastTempTime) >
             MEASUREMENT_TIMEOUT))
        {
            tempStale = 1;
        }
    }

    /* Fuel Measurement Supervision */

    /* Clear the previous fuel stale result before checking freshness. */
    fuelStale = 0;

    if(!startupGrace)
    {
        if(!fuelReceived ||
           ((currentTime - lastFuelTime) >
             MEASUREMENT_TIMEOUT))
        {
            fuelStale = 1;
        }
    }

    /* Node 1 Counter Supervision */

    /* Clear the previous Node 1 counter fault before checking it again. */
    node1CounterStuck = 0;

    if(node1HeartbeatReceived &&
       !node1Offline)
    {
        if((currentTime -
            lastNode1CounterTime) >
            COUNTER_TIMEOUT)
        {
            /* Node 1 heartbeat arrived, but its rolling counter did not advance. */
            node1CounterStuck = 1;
        }
    }

    /* Node 2 Counter Supervision */

    /* Clear the previous Node 2 counter fault before checking it again. */
    node2CounterStuck = 0;

    if(node2HeartbeatReceived &&
       !node2Offline)
    {
        if((currentTime -
            lastNode2CounterTime) >
            COUNTER_TIMEOUT)
        {
            /* Node 2 heartbeat arrived, but its rolling counter did not advance. */
            node2CounterStuck = 1;
        }
    }

    /* Invalidate Measurements From Offline Nodes */

    /* Discard cached temperature reception status if Node 1 is offline. */
    if(node1Offline)
    if(node1Offline)
        tempReceived = 0;

    /* Discard cached fuel reception status if Node 2 is offline. */
    if(node2Offline)
    if(node2Offline)
        fuelReceived = 0;

    /* Report sensor faults only from a communicating, operational node.
       An offline node cannot provide trustworthy sensor diagnostics. */

    /* Recalculate temperature sensor fault using current node status. */
    tempSensorFault = 0;
    /* Recalculate fuel sensor fault using current node status. */
    fuelSensorFault = 0;

    if(node1HeartbeatReceived && !node1Offline &&
       !node1CounterStuck && !tempStale &&
       (node1Status & APP_OPERATIONAL) &&
       !(node1Status & STATUS_CAN_ERROR) &&
       ((tempReceived && tempValidity == SENSOR_FAULT) ||
        (node1Status & STATUS_SENSOR_FAULT)))
        tempSensorFault = 1;

    if(node2HeartbeatReceived && !node2Offline &&
       !node2CounterStuck && !fuelStale &&
       (node2Status & APP_OPERATIONAL) &&
       !(node2Status & STATUS_CAN_ERROR) &&
       ((fuelReceived && fuelValidity == SENSOR_FAULT) ||
        (node2Status & STATUS_SENSOR_FAULT)))
        fuelSensorFault = 1;

    /* Temperature Availability */

    /* Assume temperature is unavailable until every check passes. */
    tempAvailable = 0;

    if(tempReceived &&
       node1HeartbeatReceived &&
       !node1Offline &&
       !tempStale &&
       !node1CounterStuck &&
       !tempSensorFault &&
       (tempValidity == MEASUREMENT_VALID) &&
       (node1Status & APP_OPERATIONAL) &&
       !(node1Status & STATUS_CAN_ERROR))
    {
        /* Temperature data is fresh, valid, and from a healthy Node 1. */
        tempAvailable = 1;
    }

    /* Fuel Availability */

    /* Assume fuel is unavailable until every check passes. */
    fuelAvailable = 0;

    if(fuelReceived &&
       node2HeartbeatReceived &&
       !node2Offline &&
       !fuelStale &&
       !node2CounterStuck &&
       !fuelSensorFault &&
       (fuelValidity == MEASUREMENT_VALID) &&
       (node2Status & APP_OPERATIONAL) &&
       !(node2Status & STATUS_CAN_ERROR))
    {
        /* Fuel data is fresh, valid, and from a healthy Node 2. */
        fuelAvailable = 1;
    }

    /* Invalidate cached warnings on loss of a previously usable source,
       or an explicit source fault. During startup, allow warning frames
       to arrive before the first heartbeat or measurement. */
    if(node1Offline || tempStale || node1CounterStuck || tempSensorFault ||
       (previousTempAvailable && !tempAvailable) ||
       (node1HeartbeatReceived && (!(node1Status & APP_OPERATIONAL) ||
                                  (node1Status & STATUS_CAN_ERROR))))
        /* Clear an expired overheat warning frame. */
        overheatReceived = 0;

    if(node2Offline || fuelStale || node2CounterStuck || fuelSensorFault ||
       (previousFuelAvailable && !fuelAvailable) ||
       (node2HeartbeatReceived && (!(node2Status & APP_OPERATIONAL) ||
                                  (node2Status & STATUS_CAN_ERROR))))
        /* Clear an expired low-fuel warning frame. */
        lowFuelReceived = 0;

    /* Expired frames must never become active again after timer wrap. */
    if(overheatReceived && (currentTime - lastOverheatTime) > WARNING_TIMEOUT)
        /* Clear an expired overheat warning frame. */
        overheatReceived = 0;
    if(lowFuelReceived && (currentTime - lastLowFuelTime) > WARNING_TIMEOUT)
        /* Clear an expired low-fuel warning frame. */
        lowFuelReceived = 0;

    /* A usable measurement requires a fresh warning stream too.
       A sensor fault alone is not classified as a communication fault.
       Missing warning data does not hide a valid numerical measurement. */
    /* Warning is ready only when measurement and warning frame are both valid. */
    overheatWarningReady = tempAvailable && overheatReceived;
    /* Warning is ready only when measurement and warning frame are both valid. */
    lowFuelWarningReady = fuelAvailable && lowFuelReceived;
    overheatStale = (!startupGrace && tempAvailable && !overheatReceived);
    lowFuelStale = (!startupGrace && fuelAvailable && !lowFuelReceived);

    /* Shared, supervised flags consumed by both the GLCD and LEDs. */
    /* Default to no overheat warning until a valid supervised warning is present. */
    overheatWarning = WARNING_OFF;
    /* Default to no low-fuel warning until a valid supervised warning is present. */
    lowFuelWarning = WARNING_OFF;

    if(tempAvailable && overheatReceived)
        /* Publish the supervised overheat warning to the dashboard. */
        overheatWarning = rawOverheatWarning;
    if(fuelAvailable && lowFuelReceived)
        /* Publish the supervised low-fuel warning to the dashboard. */
        lowFuelWarning = rawLowFuelWarning;

    /* Overall Communication Fault */

    /* Clear the overall communication fault before evaluating all sources. */
    commFault = 0;

    if(node1Offline ||
       node2Offline ||
       tempStale ||
       fuelStale ||
       node1CounterStuck ||
       node2CounterStuck ||
       overheatStale ||
       lowFuelStale ||
       CAN_Error_Status())
    {
            /* At least one monitored communication condition has failed. */
        commFault = 1;
    }

    /* Remote Node Status Supervision */

    if(node1HeartbeatReceived &&
       !node1Offline)
    {
        if(!(node1Status & APP_OPERATIONAL) ||
           (node1Status & STATUS_CAN_ERROR))
        {
            commFault = 1;
        }
    }

    if(node2HeartbeatReceived &&
       !node2Offline)
    {
        if(!(node2Status & APP_OPERATIONAL) ||
           (node2Status & STATUS_CAN_ERROR))
        {
            commFault = 1;
        }
    }
}

/* Node 3 Heartbeat Transmission */

/* Transmit Node 3 heartbeat with operational state and rolling counter. */
u8 Send_Heartbeat(u8 canError)
{
    /* Create a zero-initialized CAN frame for the heartbeat message. */
    CAN_Frame frame = {0};

    /* Retain the counter between calls so receivers can detect updates. */
    static u8 rollingCounter = 0;

    /* Configure Heartbeat Frame */

    /* Set the CAN identifier assigned to Node 3 heartbeat messages. */
    frame.id = NODE3_HEARTBEAT_ID;

    /* Set the number of data bytes in the heartbeat frame. */
    frame.dlc = HEARTBEAT_DLC;

    /* Application Operational Status */

    /* Report that the Node 3 application is operational. */
    frame.data[0] = APP_OPERATIONAL;

    /* CAN Error Status */

    if(canError)
    {
        /* Add the CAN error flag when the local CAN controller reports an error. */
        frame.data[0] |= STATUS_CAN_ERROR;
    }

    /* Rolling Counter */

    /* Include the current rolling counter in the heartbeat payload. */
    frame.data[1] = rollingCounter;

    /* Advance the counter for the next heartbeat transmission. */
    rollingCounter++;

    /* Transmit Heartbeat */

    /* Send the heartbeat frame and return the CAN transmit status. */
    return CAN_Tx(frame);
}
