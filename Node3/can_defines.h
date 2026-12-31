#ifndef CAN_DEFINES_H
#define CAN_DEFINES_H

#include "clock.h"

/* CAN1 Pin Configuration */

#define CAN_PORT           0
#define RD1_PIN            25
#define RD1_PIN_FUNC       1

/* CAN1 Power Control */

#define PC_CAN1_BIT        13

/* CAN Bit Timing Configuration */

#define CAN_BAUDRATE       125000UL

#define CAN_TSEG1          8UL
#define CAN_TSEG2          3UL
#define CAN_SJW            1UL

#define CAN_TQ             (1UL + CAN_TSEG1 + CAN_TSEG2)

#define CAN_BRP            ((PCLK / \
                           (CAN_BAUDRATE * CAN_TQ)) - 1UL)

#define CAN_BTR_VAL        (CAN_BRP | \
                           ((CAN_SJW - 1UL) << 14) | \
                           ((CAN_TSEG1 - 1UL) << 16) | \
                           ((CAN_TSEG2 - 1UL) << 20))

/* CAN Operating Modes */

#define CAN_RESET_MODE     (1UL << 0)
#define CAN_NORMAL_MODE    0UL

/* Acceptance Filter Configuration */

#define CAN_AF_OFF         1UL
#define CAN_AF_BYPASS      2UL

/* CAN Status Register Bits */

#define CAN_RBS            (1UL << 0)
#define CAN_DOS            (1UL << 1)

#define CAN_TBS1           (1UL << 2)
#define CAN_TCS1           (1UL << 3)

#define CAN_ERROR_STATUS   (1UL << 6)
#define CAN_BUS_OFF        (1UL << 7)

/* CAN Command Register Bits */

#define CAN_TR             (1UL << 0)
#define CAN_AT             (1UL << 1)
#define CAN_RRB            (1UL << 2)
#define CAN_CDO            (1UL << 3)
#define CAN_STB1           (1UL << 5)

/* CAN Frame Information */

#define CAN_DLC_BITS       16
#define CAN_DLC_MASK       0xFUL

#define CAN_RTR            (1UL << 30)
#define CAN_FF             (1UL << 31)

/* CAN Frame Limits */

#define CAN_MAX_ID         0x7FFUL
#define CAN_MAX_DLC        8

/* CAN Transmission Timeout */

#define CAN_TIMEOUT        20UL

/* Timeout is in milliseconds; Timer0 must be running. */
#define CAN_POLL_LIMIT       100000UL
#define CAN_RXERR_SHIFT     16U
#define CAN_TXERR_SHIFT     24U
#define CAN_ERR_COUNT_MASK  0xFFUL
#define CAN_RECOVERY_DELAY  100UL
#define CAN_RECOVERY_NORMAL 0U
#define CAN_RECOVERY_WAIT   1U
#define CAN_RECOVERY_SYNC   2U

#endif
