
/* can_defines.h - CAN controller configuration and bit definitions */

// Prevents multiple inclusion of this header file.
#ifndef CAN_DEFINES_H
#define CAN_DEFINES_H

// Includes processor clock definitions required for CAN bit timing.
#include "clock.h"

/* CAN1 Pin Configuration */

// Selects GPIO port 0 for CAN1 pin configuration.
#define CAN_PORT            0

// Selects P0.25 as the CAN1 receive data pin (RD1).
#define RD1_PIN             25

// Selects alternate function 1 for the CAN1 receive pin.
#define RD1_PIN_FUNC        1


/* CAN Power Control */

// Selects bit 13 in the PCONP register to enable CAN1 peripheral power.
#define PC_CAN1_BIT         13


/* CAN Bit Timing Configuration */

// Defines the required CAN communication baud rate as 125 kbps.
#define CAN_BAUDRATE        125000UL

// Defines the number of time quanta used for the TSEG1 portion.
#define CAN_TSEG1           8UL

// Defines the number of time quanta used for the TSEG2 portion.
#define CAN_TSEG2           3UL

// Defines the Synchronization Jump Width.
#define CAN_SJW             1UL

/* CAN_BAUD = (PCLK /((BRP+1)*TQ)) */

// Calculates the total number of time quanta per CAN bit.
#define CAN_TQ              (1UL+CAN_TSEG1+CAN_TSEG2)

// Calculates the Baud Rate Prescaler value using the peripheral clock.
#define CAN_BRP             ((PCLK/(CAN_BAUDRATE*CAN_TQ))-1UL)

// Combines BRP, SJW, TSEG1 and TSEG2 values
// to generate the CAN Bit Timing Register configuration.
#define CAN_BTR_VAL         (CAN_BRP | \
                            ((CAN_SJW-1UL)<<14) | \
                            ((CAN_TSEG1-1UL)<<16) | \
                            ((CAN_TSEG2-1UL)<<20)) //0x00270009


/* CAN Mode Register */

// Sets bit 0 to put the CAN controller into reset mode.
#define CAN_RESET_MODE      (1UL<<0)

// Zero selects normal CAN operating mode.
#define CAN_NORMAL_MODE     0UL


/* Acceptance Filter */

// Disables the CAN acceptance filter.
#define CAN_AF_OFF          1UL


/* CAN Status Register - Transmit Buffer 1 */

// Represents the Transmit Buffer 1 Status bit.
// Indicates that the transmit buffer is available.
#define CAN_TBS1            (1UL<<2)

// Represents the Transmit Complete Status bit for buffer 1.
#define CAN_TCS1            (1UL<<3)


/* CAN Global Status Register */

// Represents the CAN error status bit.
#define CAN_ERROR_STATUS    (1UL<<6)

// Represents the CAN bus-off status bit.
#define CAN_BUS_OFF         (1UL<<7)


/* CAN Command Register */

// Requests transmission of a CAN message.
#define CAN_TR              (1UL<<0)

// Aborts a pending CAN transmission.
#define CAN_AT              (1UL<<1)

// Selects Transmit Buffer 1 for the CAN command.
#define CAN_STB1            (1UL<<5)


/* CAN Transmit Frame Information */

// Defines the starting bit position of the DLC field in the CAN TFI register.
#define CAN_DLC_BITS        16

// Defines the maximum standard CAN identifier value (11 bits).
#define CAN_MAX_ID          0x7FFUL

// Defines the maximum number of data bytes in a Classical CAN frame.
#define CAN_MAX_DLC         8


/* Software Timeout */

// Defines the maximum software timeout value used by CAN transmission.
#define CAN_TIMEOUT         20UL

// Defines the maximum polling-loop count.
// Timer0 must be running because the timeout logic also uses Timer0.
#define CAN_POLL_LIMIT       100000UL

// Defines the bit position used to extract the receive error counter.
#define CAN_RXERR_SHIFT     16U

// Defines the bit position used to extract the transmit error counter.
#define CAN_TXERR_SHIFT     24U

// Defines a mask to extract an 8-bit error counter.
#define CAN_ERR_COUNT_MASK  0xFFUL

// Defines the delay before attempting CAN bus recovery, in milliseconds.
#define CAN_RECOVERY_DELAY  100UL

// CAN recovery state: normal operation.
#define CAN_RECOVERY_NORMAL 0U

// CAN recovery state: waiting for the recovery delay.
#define CAN_RECOVERY_WAIT   1U

// CAN recovery state: checking whether normal communication has resumed.
#define CAN_RECOVERY_SYNC   2U

// Ends the header file inclusion guard.
#endif
