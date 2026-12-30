
/* can.h - Header file for CAN communication */

/* Prevents this header file from being included multiple times. */
#ifndef CAN_H
#define CAN_H

/* Includes user-defined data types such as u8 and u32. */
#include "types.h"


/* CAN Function Return Status */

/* Indicates that CAN operation completed successfully. */
#define CAN_OK              0

/* Indicates a general CAN communication error. */
#define CAN_ERROR           1

/* Indicates that CAN transmission timed out. */
#define CAN_TX_TIMEOUT      2

/* Indicates that the CAN controller encountered a bus-off condition. */
#define CAN_BUSOFF_ERROR    3


/* Standard CAN Data Frame */

/* Defines the structure used to store a CAN data frame. */
typedef struct CAN_Frame
{
    /* Stores the CAN message identifier. */
    u32 id;

    /* Stores the number of data bytes in the CAN frame (0 to 8). */
    u8 dlc;

    /* Stores the CAN message data bytes. */
    u8 data[8];

} CAN_Frame;


/* Function Declarations */

/* Initializes the CAN controller and its configuration. */
void Init_CAN(void);

/* Transmits the given CAN frame and returns the transmission status. */
u8 CAN_Tx(CAN_Frame frame);

/* Checks the current CAN controller error status. */
u8 CAN_Error_Status(void);


/* Debugger-visible diagnostic snapshots and cumulative counts. */

/* Stores the latest CAN Global Status Register value. */
extern volatile u32 canGlobalStatus;

/* Stores the total number of detected bus-off events. */
extern volatile u32 canBusOffCount;

/* Stores the total number of successful CAN recovery events. */
extern volatile u32 canRecoveryCount;

/* Stores the cumulative number of CAN transmission timeouts. */
extern volatile u32 canTxTimeoutCount;

/* Stores the CAN transmit error counter snapshot. */
extern volatile u8 canTxErrorCount;

/* Stores the CAN receive error counter snapshot. */
extern volatile u8 canRxErrorCount;

/* Indicates whether the CAN controller is currently bus-off. */
extern volatile u8 canBusOff;

/* Indicates whether the CAN controller is in an error state. */
extern volatile u8 canErrorState;

/* Stores the current CAN recovery state. */
extern volatile u8 canRecoveryState;


/* Poll once per main-loop iteration; never blocks. */

/* Checks CAN status and manages bus-off recovery.
   It is intended to be called repeatedly from the main loop. */
void CAN_Service(void);


/* Ends the header file inclusion guard. */
#endif
