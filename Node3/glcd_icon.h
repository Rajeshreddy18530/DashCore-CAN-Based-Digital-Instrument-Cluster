#ifndef GLCD_ICONS_H
#define GLCD_ICONS_H

#include "types.h"

/* Define the width of each icon in pixels. */
#define ICON_WIDTH      8

/* Define the height of each icon in pixels. */
#define ICON_HEIGHT     16

/* Define the total number of bytes required to store one icon. */
#define ICON_SIZE       16

/* Icon data for displaying the temperature symbol. */
extern const u8 Temp_Icon[ICON_SIZE];

/* Icon data for displaying the fuel symbol. */
extern const u8 Fuel_Icon[ICON_SIZE];

/* Icon data for displaying the warning symbol. */
extern const u8 Warning_Icon[ICON_SIZE];

/* Icon data for displaying the CAN communication symbol. */
extern const u8 CAN_Icon[ICON_SIZE];

#endif
