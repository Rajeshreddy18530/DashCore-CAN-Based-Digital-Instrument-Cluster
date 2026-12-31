#ifndef GLCD_GRAPHICS_H
#define GLCD_GRAPHICS_H

#include "types.h"

/* Framebuffer Management */

/* Clear all pixels in the GLCD framebuffer. */
void GLCD_BufferClear(void);

/* Invalidate the display cache to force a complete refresh. */
void GLCD_Invalidate(void);

/* Update the physical GLCD with the modified framebuffer contents. */
void GLCD_Update(void);


/* Pixel Operations */

/* Turn ON a pixel at the specified X and Y coordinates. */
void GLCD_SetPixel(u8 x, u8 y);

/* Turn OFF a pixel at the specified X and Y coordinates. */
void GLCD_ClearPixel(u8 x, u8 y);


/* Line Drawing Functions */

/* Draw a horizontal line from the given position and length. */
void GLCD_DrawHLine(u8 x, u8 y, u8 length);

/* Draw a vertical line from the given position and length. */
void GLCD_DrawVLine(u8 x, u8 y, u8 length);


/* Rectangle Drawing Functions */

/* Draw the boundary of a rectangle using the given dimensions. */
void GLCD_DrawRect(u8 x, u8 y,
                   u8 width, u8 height);

/* Draw a filled rectangle using the given dimensions. */
void GLCD_FillRect(u8 x, u8 y,
                   u8 width, u8 height);


/* Bitmap Drawing Function */

/* Draw a bitmap image at the specified position and dimensions.
   bitmap points to the image data stored in memory. */
void GLCD_DrawBitmap(u8 x, u8 y,
                     u8 width, u8 height,
                     const u8 *bitmap);


/* Region Operations */

/* Clear a rectangular region of the framebuffer. */
void GLCD_ClearRegion(u8 x, u8 y,
                      u8 width, u8 height);

/* Invert all pixels within the specified rectangular region. */
void GLCD_InvertRegion(u8 x, u8 y,
                       u8 width, u8 height);


/* Text Display Functions */

/* Display a single character at the specified position. */
void GLCD_BufferChar(u8 x, u8 y, u8 ch);

/* Display a complete string starting at the specified position. */
void GLCD_BufferString(u8 x, u8 y,
                       const char *str);

#endif
