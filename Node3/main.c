#include "main.h"

/* CAN Information */

CAN_Frame rxFrame;

volatile u8 rxStatus;
volatile u8 decodeStatus;
volatile u8 heartbeatTxStatus;
volatile u8 canError;

/* Application Timing */

volatile u32 currentTime;

u32 lastDashboardTime;
u32 lastHeartbeatTime;


/* Main Function */

int main(void)
{
    Init_System();

    while(1)
    {
        /* Service recovery before attempting reception. */
        CAN_Service();
        Process_CAN();

        currentTime = Read_Timer0();

        Process_Supervision();

        /* Apply supervised warnings after CAN reception and timeout checks. */
        Update_Alert(currentTime);

        Process_Heartbeat();

        Update_Dashboard();
    }
}


/* System Initialization */

void Init_System(void)
{
    /* Peripheral Initialization */

    Init_Timer0();

    Init_Alert();

    Init_GLCD();

    Init_Dashboard();

    Init_CAN();

    Init_Supervision();

    /* Initialize CAN Status */

    rxStatus = CAN_NO_MSG;

    decodeStatus = DECODE_OK;

    heartbeatTxStatus = CAN_OK;

    canError = 0;

    /* Initialize Application Timing */

    currentTime = Read_Timer0();

    lastDashboardTime = currentTime;

    lastHeartbeatTime = currentTime;


}


/* CAN Message Processing */

void Process_CAN(void)
{
    u8 i;

    for(i = 0; i < CAN_RX_BATCH_LIMIT; i++)
    {
        rxStatus = CAN_Rx(&rxFrame);

        if(rxStatus == CAN_NO_MSG)
            break;

        if(rxStatus == CAN_OK)
        {
            decodeStatus = Decode_CAN_Message(rxFrame);
        }
        else if(rxStatus == CAN_RX_OVERRUN ||
                rxStatus == CAN_ERROR ||
                rxStatus == CAN_BUSOFF_ERROR)
        {
            canError = 1;

            if(rxStatus != CAN_RX_OVERRUN)
                break;
        }
    }
}


/* Communication and Measurement Supervision */

void Process_Supervision(void)
{
    if(CAN_Error_Status())
    {
        canError = 1;
    }

    Update_Supervision(currentTime);

    if(canError)
    {
        commFault = 1;
    }
}


/* Node 3 Heartbeat Processing */

void Process_Heartbeat(void)
{
    if((currentTime - lastHeartbeatTime) >=
        HEARTBEAT_PERIOD)
    {
        lastHeartbeatTime = currentTime;

        heartbeatTxStatus =
            Send_Heartbeat(canError);

        if(heartbeatTxStatus != CAN_OK)
        {
            canError = 1;
        }
        else
        {
            canError = CAN_Error_Status();
        }
    }
}


/* Dashboard Update */

void Update_Dashboard(void)
{
    if((currentTime - lastDashboardTime) >=
        DASHBOARD_PERIOD)
    {
        lastDashboardTime = currentTime;

        Dashboard_Update(currentTime);
    }
}
