#ifndef GLCD_H
#define GLCD_H

#include "types.h"

/* Initialize the Graphical LCD (GLCD). */
void Init_GLCD(void);

/* Select the required GLCD chip (left or right). */
void GLCD_SelectChip(u8 chip);

/* Send a command instruction to the GLCD. */
void GLCD_WriteCmd(u8 cmd);

/* Send display data to the GLCD. */
void GLCD_WriteData(u8 data);

/* Set the display cursor to the specified X position and page. */
void GLCD_SetCursor(u8 x, u8 page);

/* Clear the complete GLCD display. */
void GLCD_Clear(void);

/* Display a single character at the specified X position and page. */
void GLCD_Char(u8 x, u8 page, u8 ch);

/* Display a string at the specified X position and page. */
void GLCD_String(u8 x, u8 page, const char *str);

#endif
