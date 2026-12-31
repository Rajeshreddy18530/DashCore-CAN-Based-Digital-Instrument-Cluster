
// Prevents multiple inclusion of this header file.
#ifndef FONT_H
#define FONT_H

// Includes user-defined data types such as u8.
#include "types.h"

// Function declaration to get the bitmap data of a character.
// ch: Character whose font bitmap is required.
// Returns a pointer to constant 8-bit font data.
const u8 *Font_GetChar(u8 ch);

// Ends the header file inclusion guard.
#endif
