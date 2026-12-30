

/* main.c */

/* DashCore - CAN Based Digital Instrument Cluster */
/* Node 1 - Temperature Monitoring Node */

#include "main.h"     // Includes all required header files and declarations


/* Temperature and Warning Status */

// Stores the temperature reading from the LM35 sensor.
// Initially assigned LM35_ERROR because no valid reading is available.
volatile s16 temperature = LM35_ERROR;

// Indicates whether the temperature sensor has a fault.
// Initially 1 means sensor reading is not yet validated.
volatile u8 sensorFault = 1;

// Stores the overheat warning status.
// 0 means normal temperature and 1 means overheat.
volatile u8 overheatWarning = 0;

// Indicates whether a CAN communication error has occurred.
volatile u8 canError = 0;


/* CAN Transmission Status */

// Stores the transmission status of the temperature CAN message.
volatile u8 tempTxStatus = CAN_OK;

// Stores the transmission status of the overheat warning message.
volatile u8 overheatTxStatus = CAN_OK;

// Stores the transmission status of the heartbeat message.
volatile u8 heartbeatTxStatus = CAN_OK;


/* Timer Variables */

// Stores the current Timer0 count in milliseconds.
volatile u32 currentTime;

// Stores the previous timestamp used for periodic task scheduling.
volatile u32 previousTime;


/* Main Application */

// Main function: execution starts here.
int main(void)
{
    /* Peripheral Initialization */

    // Initialize ADC channel 1 for LM35 temperature measurement.
    Init_ADC(CH1);

    // Initialize Timer0 to maintain time in milliseconds.
    Init_Timer0();

    // Initialize CAN controller for communication with other nodes.
    Init_CAN();


    /* Initialize Periodic Timestamp */

    // Read the current Timer0 count and store it as the starting time.
    previousTime = Read_Timer0();


    // Infinite loop: continuously executes Node 1 operations.
    while(1)
    {
        /* Service CAN recovery even between periodic transmissions. */

        // Checks and services CAN communication recovery.
        CAN_Service();

        // Read the current Timer0 count.
        currentTime = Read_Timer0();


        /* Execute Node 1 Tasks Every 1000 ms */

        // Check whether the temperature sampling period has elapsed.
        if((currentTime - previousTime) >=
            TEMP_SAMPLE_PERIOD)
        {
            /* Maintain Periodic Schedule */

            // Update the previous timestamp by one sampling period.
            // This maintains a regular periodic execution schedule.
            previousTime += TEMP_SAMPLE_PERIOD;


            /* Skip Missed Periods if Overrun Occurs */

            // Check whether another complete sampling period
            // has elapsed while the previous task was executing.
            if((currentTime - previousTime) >=
                TEMP_SAMPLE_PERIOD)
            {
                // Reset the timestamp to current time
                // to avoid repeatedly executing missed tasks.
                previousTime = currentTime;
            }


            /* Read and Average LM35 Temperature */

            // Read the LM35 sensor through ADC.
            // Multiple ADC samples are averaged inside Read_LM35().
            temperature = Read_LM35();


            /* Validate Temperature Measurement */

            // Check whether the LM35 reading returned an error.
            if(temperature == LM35_ERROR)

                // Set sensor fault flag if the reading is invalid.
                sensorFault = 1;

            else

                // Clear sensor fault flag if the reading is valid.
                sensorFault = 0;


            /* Update Overheat Warning with Hysteresis */

            // Check temperature against overheat ON/OFF thresholds.
            // Returns the updated overheat warning status.
            overheatWarning =
                LM35_Overheat(temperature);


            /* Transmit Temperature Message */

            // Send temperature data and sensor validity information
            // to the other CAN nodes.
            tempTxStatus =
                Send_Temperature(temperature,
                                 sensorFault);


            /* Transmit Overheat Warning Message */

            // Send the overheat warning status through CAN.
            overheatTxStatus =
                Send_Overheat(overheatWarning);


            /* Evaluate CAN Error Status */

            // Check whether any CAN transmission has failed
            // or the CAN controller has reported an error.
            if(tempTxStatus != CAN_OK ||
               overheatTxStatus != CAN_OK ||
               heartbeatTxStatus != CAN_OK ||
               CAN_Error_Status())
            {
                // Set CAN error flag if any communication error occurs.
                canError = 1;
            }
            else
            {
                // Clear CAN error flag when communication is normal.
                canError = 0;
            }


            /* Transmit Node 1 Heartbeat Message */

            // Send Node 1 operational status, sensor fault
            // and CAN error information through CAN.
            heartbeatTxStatus =
                Send_Heartbeat(sensorFault,
                               canError);


            /* Record Heartbeat Transmission Failure */

            // Check whether heartbeat transmission was successful.
            if(heartbeatTxStatus != CAN_OK)

                // Set CAN error flag if heartbeat transmission fails.
                canError = 1;
        }
    }
}
