/* can.c */
#include <LPC21xx.h>
#include "can.h"
#include "can_defines.h"
#include "PinFunSet.h"
#include "timer.h"

volatile u32 canGlobalStatus;
volatile u32 canBusOffCount;
volatile u32 canRecoveryCount;
volatile u32 canTxTimeoutCount;
volatile u8 canTxErrorCount;
volatile u8 canRxErrorCount;
volatile u8 canBusOff;
volatile u8 canErrorState;
volatile u8 canRecoveryState;
static u32 recoveryStart;



/* CAN1 Initialization */

void Init_CAN(void)
{
    /* Enable CAN1 Peripheral */

    PCONP |= (1UL<<PC_CAN1_BIT);

    /* Configure CAN1 Receive Pin */

    PinFunSet(CAN_PORT, RD1_PIN, RD1_PIN_FUNC);

    /* Enter Reset Mode */

    C1MOD = CAN_RESET_MODE;

    /* Disable CAN Interrupts */

    C1IER = 0;

    /* Disable Acceptance Filter Reception */

    AFMR = CAN_AF_OFF;

    /* Configure 125 kbps Baud Rate */

    C1BTR = CAN_BTR_VAL;

    /* Enter Normal Operating Mode */

    C1MOD = CAN_NORMAL_MODE;
}


/* CAN1 Standard Data Frame Transmission */

u8 CAN_Tx(CAN_Frame frame)
{
    u32 i, timeout, startTime;
    u32 dataA = 0, dataB = 0;

    /* Validate CAN Frame */

    if(frame.id > CAN_MAX_ID ||
       frame.dlc > CAN_MAX_DLC)
    {
        return CAN_ERROR;
    }

    /* Check Bus-Off Condition */

    if(canRecoveryState != CAN_RECOVERY_NORMAL ||
       (C1GSR & CAN_BUS_OFF) || (C1MOD & CAN_RESET_MODE))
        return CAN_BUSOFF_ERROR;

    /* Wait for Transmit Buffer 1 */

    startTime = Read_Timer0();
    timeout = CAN_POLL_LIMIT;

    while(!(C1SR & CAN_TBS1))
    {
        if(C1GSR & CAN_BUS_OFF)
            return CAN_BUSOFF_ERROR;

        if(timeout == 0 ||
           Timer0_Elapsed(startTime, CAN_TIMEOUT))
        {
            canTxTimeoutCount++;
            return CAN_TX_TIMEOUT;
        }

        timeout--;
    }

    /* Pack CAN Data Bytes */

    for(i = 0; i < frame.dlc; i++)
    {
        if(i < 4)
            dataA |= ((u32)frame.data[i]<<(i*8));
        else
            dataB |= ((u32)frame.data[i]<<((i-4)*8));
    }

    /* Configure Standard Data Frame */

    C1TFI1 = ((u32)frame.dlc<<CAN_DLC_BITS);

    /* Load Identifier */

    C1TID1 = frame.id;

    /* Load Data Registers */

    C1TDA1 = dataA;
    C1TDB1 = dataB;

    /* Request Transmission from Buffer 1 */

    C1CMR = CAN_TR | CAN_STB1;

    /* Wait for Transmission Completion */

    startTime = Read_Timer0();
    timeout = CAN_POLL_LIMIT;

    while(!(C1SR & CAN_TBS1))
    {
        if(C1GSR & CAN_BUS_OFF)
        {
            C1CMR = CAN_AT | CAN_STB1;
            return CAN_BUSOFF_ERROR;
        }

        if(timeout == 0 ||
           Timer0_Elapsed(startTime, CAN_TIMEOUT))
        {
            C1CMR = CAN_AT | CAN_STB1;
            canTxTimeoutCount++;
            return CAN_TX_TIMEOUT;
        }

        timeout--;
    }

    /* Confirm Successful Transmission */

    if(C1SR & CAN_TCS1)
        return CAN_OK;

    return CAN_ERROR;
}


/* CAN1 Error Status */

u8 CAN_Error_Status(void)
{
    if(canRecoveryState != CAN_RECOVERY_NORMAL ||
       (C1MOD & CAN_RESET_MODE) ||
       (C1GSR & (CAN_BUS_OFF | CAN_ERROR_STATUS)))
        return 1;

    return 0;
}

/* Poll hardware status and manage bus-off recovery.
   LPC2129 automatically enters reset mode on bus-off.
   Do not write C1GSR: preserve the hardware's 128 bus-free
   sequence requirement. See LPC2129 user manual, Error Handling. */
void CAN_Service(void)
{
    u32 status = C1GSR;
    u32 now = Read_Timer0();
    u8 busOff = (status & CAN_BUS_OFF) ? 1 : 0;

    canGlobalStatus = status;
    canTxErrorCount = (u8)((status >> CAN_TXERR_SHIFT) & CAN_ERR_COUNT_MASK);
    canRxErrorCount = (u8)((status >> CAN_RXERR_SHIFT) & CAN_ERR_COUNT_MASK);
    canErrorState = (status & CAN_ERROR_STATUS) ? 1 : 0;
    if(busOff && !canBusOff)
        canBusOffCount++;
    canBusOff = busOff;

    /* Hold off briefly before allowing the controller to rejoin. */
    if(canRecoveryState == CAN_RECOVERY_NORMAL)
    {
        if(busOff)
        {
            recoveryStart = now;
            canRecoveryState = CAN_RECOVERY_WAIT;
        }
    }
    else if(canRecoveryState == CAN_RECOVERY_WAIT)
    {
        if((now - recoveryStart) >= CAN_RECOVERY_DELAY)
        {
            /* Release reset; hardware performs bus-free countdown. */
            C1MOD = CAN_NORMAL_MODE;
            canRecoveryState = CAN_RECOVERY_SYNC;
        }
    }
    else if(canRecoveryState == CAN_RECOVERY_SYNC)
    {
        /* Never force completion while the physical bus is faulty. */
        if(!busOff && !(C1MOD & CAN_RESET_MODE))
        {
            canRecoveryCount++;
            canRecoveryState = CAN_RECOVERY_NORMAL;
        }
    }
}
