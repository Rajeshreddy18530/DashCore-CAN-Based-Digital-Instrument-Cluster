
/* main.h - Main header file for Node 1 Temperature Monitoring */

/* Header file protection */
#ifndef MAIN_H
#define MAIN_H

#include "types.h"
// Includes user-defined data types such as u8, u16, u32 and s16.

#include "clock.h"
// Includes oscillator, CPU and peripheral clock definitions.

#include "adc.h"
// Includes ADC function declarations such as Init_ADC() and Read_ADC().

#include "adc_defines.h"
// Includes ADC channel numbers, clock settings and register bit definitions.

#include "lm35.h"
// Includes LM35 temperature reading and overheat function declarations.

#include "can.h"
// Includes CAN frame structure and CAN communication function declarations.

#include "delay.h"
// Includes software delay function declarations.

#include "timer.h"
// Includes Timer0 initialization and timer-related function declarations.

#include "node1.h"
// Includes Node 1 CAN transmission function declarations.

#include "node1_defines.h"
// Includes Node 1 configuration constants and temperature sampling period.

#endif
// Ends header file protection.
