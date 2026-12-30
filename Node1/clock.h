/* clock.h - Clock configuration for LPC2129 microcontroller */

// Defines the external crystal oscillator frequency
#define FOSC 12000000UL       // 12 MHz external crystal frequency

// Defines the CPU clock frequency
#define CCLK (FOSC*5)         // CPU clock = 12 MHz × 5 = 60 MHz

// Defines the peripheral clock frequency
#define PCLK (CCLK/4)         // Peripheral clock = 60 MHz / 4 = 15 MHz

// Defines the CAN communication baud rate
#define CAN_BAUD 125000UL     // CAN baud rate = 125 kbps
