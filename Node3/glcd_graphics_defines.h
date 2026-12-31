#ifndef GLCD_GRAPHICS_DEFINES_H
#define GLCD_GRAPHICS_DEFINES_H

#include "glcd_defines.h"   // Includes basic GLCD configuration definitions

/* Graphics Configuration */

// Number of vertical pixels in each GLCD page
#define GLCD_PAGE_HEIGHT    8

// Total number of pages in the GLCD
#define GLCD_TOTAL_PAGES    GLCD_PAGES


/* Pixel Configuration */

// Value representing a pixel in OFF state
#define GLCD_PIXEL_OFF      0x00

// Value representing a pixel in ON state
#define GLCD_PIXEL_ON       0xFF

// Mask used to access an individual pixel bit
#define GLCD_PIXEL_MASK     0x01U


/* Bitmap Configuration */

// Number of bits present in one bitmap byte
#define GLCD_BITMAP_BITS    8U

// Mask used to check the most significant bit first
#define GLCD_BITMAP_MASK    0x80U


/* Dirty Region Configuration */

// Indicates that no dirty column is recorded
#define GLCD_DIRTY_NONE     GLCD_WIDTH

// First column index of the GLCD
#define GLCD_FIRST_COLUMN   0

// Last column index of the GLCD
#define GLCD_LAST_COLUMN    (GLCD_WIDTH - 1)

#endif
