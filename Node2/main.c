
// Includes the main application header file.
// It provides declarations for ADC, CAN, Timer and Node 2 functions.
#include "main.h"


/* Fuel Measurement Variables */

// Stores the measured fuel percentage.
// volatile is used because the value may change during program execution.
volatile u8 fuelPercentage;

// Indicates whether the fuel sensor has an error.
// 1 = Fault, 0 = Normal.
volatile u8 sensorFault;

// Stores the current low-fuel warning status.
// 1 = Warning ON, 0 = Warning OFF.
volatile u8 lowFuelWarning;

// Stores the previous low-fuel warning status.
// Used to detect changes in the warning condition.
u8 previousLowFuelWarning;


/* CAN Transmission Status Variables */

// Stores the transmission status of the fuel measurement message.
volatile u8 fuelTxStatus;

// Stores the transmission status of the low-fuel warning message.
volatile u8 lowFuelTxStatus;

// Stores the transmission status of the heartbeat message.
volatile u8 heartbeatTxStatus;

// Indicates whether a CAN communication error has occurred.
// 1 = Error, 0 = No error.
volatile u8 canError;


/* Application Timing Variables */

// Stores the current Timer0 counter value.
volatile u32 currentTime;

// Stores the time of the previous fuel sampling operation.
u32 lastFuelTime;

// Stores the time of the previous low-fuel message transmission.
u32 lastLowFuelTime;

// Stores the time of the previous heartbeat transmission.
u32 lastHeartbeatTime;


/* Main Application */

// Main function: execution starts here.
int main(void)
{
    /* Initialize Peripherals */

    // Initializes ADC channel 1 to read the fuel sensor.
    Init_ADC(CH1);

    // Initializes Timer0 for application timing.
    Init_Timer0();

    // Initializes the CAN controller for communication.
    Init_CAN();


    /* Initialize Application Variables */

    // Initializes the fuel percentage with the error value.
    // This indicates that a valid measurement has not yet been obtained.
    fuelPercentage = FUEL_ERROR;

    // Initially assumes that the fuel sensor has a fault.
    sensorFault = 1;

    // Initially switches OFF the low-fuel warning.
    lowFuelWarning = 0;

    // Initializes the previous warning status as OFF.
    previousLowFuelWarning = 0;

    // Initializes fuel transmission status as successful.
    fuelTxStatus = CAN_OK;

    // Initializes low-fuel transmission status as successful.
    lowFuelTxStatus = CAN_OK;

    // Initializes heartbeat transmission status as successful.
    heartbeatTxStatus = CAN_OK;

    // Initially indicates that there is no CAN error.
    canError = 0;


    /* Initialize Timing References */

    // Reads the current Timer0 counter value.
    currentTime = Read_Timer0();

    // Stores the initial time for fuel sampling.
    lastFuelTime = currentTime;

    // Stores the initial time for low-fuel transmission.
    lastLowFuelTime = currentTime;

    // Stores the initial time for heartbeat transmission.
    lastHeartbeatTime = currentTime;


    // Continuously executes the application.
    while(1)
    {
        /* Service CAN recovery even between periodic transmissions. */

        // Checks CAN controller status and manages bus-off recovery.
        // This function is called repeatedly without waiting for a timer event.
        CAN_Service();


        /* Read Current System Time */

        // Reads the current Timer0 counter value.
        currentTime = Read_Timer0();


        /* Fuel Sampling and Transmission */

        // Checks whether the configured fuel sampling period has elapsed.
        if((currentTime - lastFuelTime)
                            >= FUEL_SAMPLE_PERIOD)
        {
            // Updates the last fuel sampling time.
            lastFuelTime = currentTime;


            /* Read Fuel Percentage */

            // Reads the fuel sensor and calculates fuel percentage.
            fuelPercentage = Read_Fuel();


            /* Validate Fuel Measurement */

            // Checks whether the reading is invalid or exceeds 100%.
            if(fuelPercentage == FUEL_ERROR ||
               fuelPercentage > 100)
            {
                // Indicates a fuel sensor fault.
                sensorFault = 1;
            }
            else
            {
                // Indicates that the fuel sensor reading is valid.
                sensorFault = 0;


                /* Update Low Fuel Warning */

                // Checks the fuel percentage and updates low-fuel warning.
                // Uses the configured hysteresis thresholds.
                lowFuelWarning =
                    Fuel_LowWarning(fuelPercentage);
            }


            /* Transmit Fuel Measurement */

            // Sends fuel percentage and sensor fault information through CAN.
            fuelTxStatus =
                Send_Fuel(fuelPercentage,
                          sensorFault);

            // Checks whether fuel message transmission failed.
            if(fuelTxStatus != CAN_OK)

                // Records the CAN communication error.
                canError = 1;
        }


        /* Low Fuel Warning Transmission */

        // Sends a warning message when its status changes
        // or when the configured periodic transmission interval expires.
        if((lowFuelWarning != previousLowFuelWarning)
           ||
           ((currentTime - lastLowFuelTime)
                            >= LOW_FUEL_TX_PERIOD))
        {
            // Updates the previous low-fuel transmission time.
            lastLowFuelTime = currentTime;


            // Sends the current low-fuel warning status through CAN.
            lowFuelTxStatus =
                Send_LowFuel(lowFuelWarning);


            // Updates the previous warning status.
            previousLowFuelWarning =
                lowFuelWarning;


            // Checks whether low-fuel message transmission failed.
            if(lowFuelTxStatus != CAN_OK)

                // Records the CAN communication error.
                canError = 1;
        }


        /* Monitor CAN Controller Error Status */

        // Checks whether the CAN controller reports an error.
        if(CAN_Error_Status())

            // Sets the CAN error flag.
            canError = 1;


        /* Heartbeat Transmission */

        // Checks whether the heartbeat transmission interval has elapsed.
        if((currentTime - lastHeartbeatTime)
                            >= HEARTBEAT_PERIOD)
        {
            // Updates the previous heartbeat transmission time.
            lastHeartbeatTime = currentTime;


            // Sends Node 2 sensor status and CAN error information.
            heartbeatTxStatus =
                Send_Heartbeat(sensorFault,
                               canError);


            /* Record Heartbeat Transmission Status */

            // Checks whether heartbeat transmission failed.
            if(heartbeatTxStatus != CAN_OK)

                // Records the CAN communication error.
                canError = 1;

            else

                // Updates the CAN error flag using the current controller status.
                canError = CAN_Error_Status();
        }
    }
}
