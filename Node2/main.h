
// Prevents multiple inclusion of this header file.
#ifndef MAIN_H
#define MAIN_H

// Includes user-defined data types such as u8, u16 and u32.
#include "types.h"

// Includes ADC function declarations such as Init_ADC() and Read_ADC().
#include "adc.h"

// Includes ADC channel numbers, configuration and other ADC definitions.
#include "adc_defines.h"

// Includes fuel sensor function declarations and FUEL_ERROR definition.
#include "fuel.h"

// Includes CAN frame structure, status codes and CAN function declarations.
#include "can.h"

// Includes Timer0 initialization and timer function declarations.
#include "timer.h"

// Includes Node 2 CAN message transmission function declarations.
#include "node2.h"

// Includes Node 2 CAN identifiers, message lengths and timing definitions.
#include "node2_defines.h"

// Ends the header file inclusion guard.
#endif
