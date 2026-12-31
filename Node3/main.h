#ifndef MAIN_H
#define MAIN_H

/* Include basic data type definitions. */
#include "types.h"

/* CAN communication driver and configuration. */
#include "can.h"
#include "can_defines.h"

/* Timer driver for application timing. */
#include "timer.h"

/* Node 3 application functions and configuration. */
#include "node3.h"
#include "node3_defines.h"

/* GLCD hardware driver. */
#include "glcd.h"

/* Dashboard display functions and configuration. */
#include "dashboard.h"
#include "dashboard_defines.h"

/* LED alert functions and configuration. */
#include "alert.h"
#include "alert_defines.h"

/* GLCD graphics functions and icon data. */
#include "glcd_graphics.h"
#include "glcd_icons.h"


/* Maximum number of CAN frames processed in one reception batch. */
#define CAN_RX_BATCH_LIMIT 8U


/* Application Function Prototypes */

/* Initialize all hardware peripherals and application modules. */
void Init_System(void);

/* Receive and process CAN messages from other nodes. */
void Process_CAN(void);

/* Monitor node communication and check system health. */
void Process_Supervision(void);

/* Manage periodic heartbeat message transmission. */
void Process_Heartbeat(void);

/* Refresh the dashboard with the latest received data and status. */
void Update_Dashboard(void);

#endif
