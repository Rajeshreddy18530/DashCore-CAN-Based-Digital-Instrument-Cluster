
// Prevents multiple inclusion of this header file.
#ifndef GLCD_DEFINES_H
#define GLCD_DEFINES_H


/* GLCD Data Bus */

// Defines the starting bit position of the GLCD data bus.
#define GLCD_DATA_SHIFT      0

// Defines the mask for the 8-bit GLCD data bus (P0.0 to P0.7).
#define GLCD_DATA_MASK       (0xFFUL)


/* Port 0 Control Pins */

// P0.11 is connected to the Register Select (RS) control pin.
#define GLCD_RS              11

// P0.15 is connected to the main Enable (EN) control pin.
#define GLCD_EN              15


/* Port 1 Control Pins */

// P1.21 is connected to the Read/Write (RW) control pin.
#define GLCD_RW              21

// P1.18 is the additional Enable control pin.
#define GLCD_EN1             18

// P1.16 is connected to the left GLCD controller chip select.
#define GLCD_CS1             16

// P1.17 is connected to the right GLCD controller chip select.
#define GLCD_CS2             17


/* Additional Enable Configuration */

// Disables the additional EN1 control signal.
#define GLCD_USE_EN1         0


/* GLCD Dimensions */

// Defines the total GLCD display width as 128 pixels.
#define GLCD_WIDTH           128

// Defines the total GLCD display height as 64 pixels.
#define GLCD_HEIGHT          64

// Defines the number of horizontal memory pages.
#define GLCD_PAGES           8

// Defines the width controlled by each GLCD controller as 64 pixels.
#define GLCD_CHIP_WIDTH      64

// Calculates the total display buffer size.
// 128 columns multiplied by 8 pages.
#define GLCD_BUFFER_SIZE     (GLCD_WIDTH * GLCD_PAGES)


/* GLCD Commands */

// Command to switch the GLCD display OFF.
#define GLCD_DISPLAY_OFF     0x3E

// Command to switch the GLCD display ON.
#define GLCD_DISPLAY_ON      0x3F

// Command used to select the display column.
#define GLCD_SET_COLUMN      0x40

// Command used to select the display page.
#define GLCD_SET_PAGE        0xB8

// Command used to set the display starting line.
#define GLCD_START_LINE      0xC0


/* Controller Selection */

// Selects the left GLCD controller.
#define GLCD_LEFT            0

// Selects the right GLCD controller.
#define GLCD_RIGHT           1

// Selects both GLCD controllers.
#define GLCD_BOTH            2


/* Chip Select Polarity */

// Logic HIGH activates the selected GLCD controller.
#define GLCD_CS_ACTIVE       1

// Logic LOW makes the GLCD controller inactive.
#define GLCD_CS_INACTIVE     (!GLCD_CS_ACTIVE)


/* GPIO Configuration */

// Selects GPIO function for the configured GLCD pins.
#define GLCD_GPIO_FUNC       0

// Defines the PINSEL2 bit used to disable the Port 1 trace function.
#define GLCD_TRACE_BIT       3


/* GLCD Timing */

// Delay required after placing command or data on the bus.
#define GLCD_SETUP_DELAY     1

// Duration of the Enable pulse.
#define GLCD_ENABLE_DELAY    1

// Delay required after the Enable pulse.
#define GLCD_HOLD_DELAY      1

// Delay between consecutive GLCD write operations.
#define GLCD_WRITE_DELAY     10

// Delay required after powering ON the GLCD.
#define GLCD_POWERON_DELAY   50


/* GLCD Font Configuration */

// Defines the number of bitmap columns used for each character.
#define GLCD_FONT_WIDTH      5

// Defines the font character height as 7 pixels.
#define GLCD_FONT_HEIGHT     7

// Defines the total character width, including one spacing column.
#define GLCD_CHAR_WIDTH      6

// Character code used to represent the degree symbol.
#define GLCD_DEGREE_CHAR     0xB0


// Ends the header file inclusion guard.
#endif
