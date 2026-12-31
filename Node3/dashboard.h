#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "types.h"

/* Dashboard Initialization */

void Init_Dashboard(void);

/* Dashboard Cache Control */

void Dashboard_Invalidate(void);

/* Graphical Bar Graph */

void Dashboard_BarGraph(u8 y,
                        u8 filledColumns,
                        u8 markerX,
                        u8 available);

/* Measurement Display */

void Dashboard_Temperature(s16 temp,
                           u8 available);

void Dashboard_Fuel(u8 fuel,
                    u8 available);

/* Communication Status */

void Dashboard_CANStatus(u8 commFault);

/* Warning Display */

void Dashboard_Warning(u8 commFault,
                       u8 overheatWarning,
                       u8 lowFuelWarning,
                       u32 currentTime);

/* Complete Dashboard Update */

void Dashboard_Update(u32 currentTime);

#endif
