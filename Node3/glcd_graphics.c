

#include "glcd_graphics.h"
#include "glcd_graphics_defines.h"
#include "glcd.h"
#include "font.h"
#include "glcd_defines.h"

/* Software Framebuffer */

// Stores the pixel data of the complete GLCD in RAM.
// Each page contains 128 bytes, representing 128 horizontal columns.
// Each byte controls 8 vertical pixels.
static u8 GLCD_Buffer[GLCD_TOTAL_PAGES][GLCD_WIDTH];


/* Dirty Region Tracking */

// Stores the first modified column on each page.
static u8 Dirty_Start[GLCD_TOTAL_PAGES];

// Stores the last modified column on each page.
static u8 Dirty_End[GLCD_TOTAL_PAGES];


/*
 * Marks a particular column as modified.
 * It updates the starting and ending column positions
 * so that only changed portions are sent to the GLCD.
 */
static void GLCD_MarkDirty(u8 page, u8 col)
{
    if(col < Dirty_Start[page])
        Dirty_Start[page] = col;

    if(col > Dirty_End[page])
        Dirty_End[page] = col;
}


/*
 * Marks the complete GLCD display area as dirty.
 * This forces all pages and columns to be refreshed
 * during the next GLCD_Update() call.
 */
void GLCD_Invalidate(void)
{
    u8 page;

    for(page = 0; page < GLCD_TOTAL_PAGES; page++)
    {
        Dirty_Start[page] = GLCD_FIRST_COLUMN;
        Dirty_End[page] = GLCD_LAST_COLUMN;
    }
}


/*
 * Clears the software framebuffer.
 * All pixels are set to OFF.
 * Only columns whose data actually changes are marked dirty.
 */
void GLCD_BufferClear(void)
{
    u8 page, col;

    for(page = 0; page < GLCD_TOTAL_PAGES; page++)
    {
        for(col = 0; col < GLCD_WIDTH; col++)
        {
            if(GLCD_Buffer[page][col] != GLCD_PIXEL_OFF)
            {
                GLCD_Buffer[page][col] = GLCD_PIXEL_OFF;

                GLCD_MarkDirty(page, col);
            }
        }
    }
}


/*
 * Updates the physical GLCD using the software framebuffer.
 * Only dirty columns are transmitted.
 */
void GLCD_Update(void)
{
    u8 page, col;
    u8 start, end;

    for(page = 0; page < GLCD_TOTAL_PAGES; page++)
    {
        // Skip pages that do not contain modified data.
        if(Dirty_Start[page] == GLCD_DIRTY_NONE)
            continue;

        // Get the modified column range.
        start = Dirty_Start[page];
        end = Dirty_End[page];

        // Set the GLCD cursor to the starting position.
        GLCD_SetCursor(start, page);

        // Send framebuffer data for the modified columns.
        for(col = start; col <= end; col++)
        {
            // When crossing from the left controller to the
            // right controller, set the cursor again.
            if(col == GLCD_CHIP_WIDTH &&
               col != start)
            {
                GLCD_SetCursor(col, page);
            }

            // Write the pixel data to the physical GLCD.
            GLCD_WriteData(GLCD_Buffer[page][col]);
        }

        // Mark this page as clean after updating the display.
        Dirty_Start[page] = GLCD_DIRTY_NONE;
        Dirty_End[page] = GLCD_FIRST_COLUMN;
    }
}


/*
 * Turns ON a pixel at the specified X and Y coordinates.
 * The framebuffer is updated and the column is marked dirty.
 */
void GLCD_SetPixel(u8 x, u8 y)
{
    u8 page, bit;
    u8 mask;

    // Check whether the coordinates are inside the display.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // Find the page containing the pixel.
    page = y / GLCD_PAGE_HEIGHT;

    // Find the bit position inside that page.
    bit = y % GLCD_PAGE_HEIGHT;

    // Create a mask for the required pixel.
    mask = GLCD_PIXEL_MASK << bit;

    // Set the pixel only if it is currently OFF.
    if(!(GLCD_Buffer[page][x] & mask))
    {
        GLCD_Buffer[page][x] |= mask;

        GLCD_MarkDirty(page, x);
    }
}


/*
 * Turns OFF a pixel at the specified X and Y coordinates.
 * The framebuffer is updated and the column is marked dirty.
 */
void GLCD_ClearPixel(u8 x, u8 y)
{
    u8 page, bit;
    u8 mask;

    // Check whether the coordinates are inside the display.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // Find the page containing the pixel.
    page = y / GLCD_PAGE_HEIGHT;

    // Find the bit position inside that page.
    bit = y % GLCD_PAGE_HEIGHT;

    // Create a mask for the required pixel.
    mask = GLCD_PIXEL_MASK << bit;

    // Clear the pixel only if it is currently ON.
    if(GLCD_Buffer[page][x] & mask)
    {
        GLCD_Buffer[page][x] &= ~mask;

        GLCD_MarkDirty(page, x);
    }
}


/*
 * Draws a horizontal line.
 * The line starts at (x, y) and extends towards the right.
 */
void GLCD_DrawHLine(u8 x, u8 y, u8 length)
{
    u8 i;

    // Check starting coordinates.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // Restrict the line length to the display boundary.
    if(length > (GLCD_WIDTH - x))
        length = GLCD_WIDTH - x;

    // Set each pixel along the horizontal line.
    for(i = 0; i < length; i++)
    {
        GLCD_SetPixel(x + i, y);
    }
}


/*
 * Draws a vertical line.
 * The line starts at (x, y) and extends downwards.
 */
void GLCD_DrawVLine(u8 x, u8 y, u8 length)
{
    u8 i;

    // Check starting coordinates.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // Restrict the line length to the display boundary.
    if(length > (GLCD_HEIGHT - y))
        length = GLCD_HEIGHT - y;

    // Set each pixel along the vertical line.
    for(i = 0; i < length; i++)
    {
        GLCD_SetPixel(x, y + i);
    }
}


/*
 * Draws the outline of a rectangle.
 * Width and height define the rectangle dimensions.
 */
void GLCD_DrawRect(u8 x, u8 y,
                   u8 width, u8 height)
{
    // Check starting coordinates.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // A rectangle cannot be drawn with zero width or height.
    if(width == 0 || height == 0)
        return;

    // Restrict rectangle dimensions to the display boundary.
    if(width > (GLCD_WIDTH - x))
        width = GLCD_WIDTH - x;

    if(height > (GLCD_HEIGHT - y))
        height = GLCD_HEIGHT - y;

    // Draw top horizontal boundary.
    GLCD_DrawHLine(x, y, width);

    // Draw bottom horizontal boundary.
    GLCD_DrawHLine(x, y + height - 1, width);

    // Draw left vertical boundary.
    GLCD_DrawVLine(x, y, height);

    // Draw right vertical boundary.
    GLCD_DrawVLine(x + width - 1, y, height);
}


/*
 * Draws a filled rectangle.
 * Every pixel inside the specified rectangle is turned ON.
 */
void GLCD_FillRect(u8 x, u8 y,
                   u8 width, u8 height)
{
    u8 i;

    // Check starting coordinates.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // A filled rectangle needs non-zero dimensions.
    if(width == 0 || height == 0)
        return;

    // Restrict rectangle dimensions to the display boundary.
    if(width > (GLCD_WIDTH - x))
        width = GLCD_WIDTH - x;

    if(height > (GLCD_HEIGHT - y))
        height = GLCD_HEIGHT - y;

    // Draw horizontal lines for every row.
    for(i = 0; i < height; i++)
    {
        GLCD_DrawHLine(x, y + i, width);
    }
}


/*
 * Draws a bitmap image on the GLCD.
 * Bitmap data is read one bit at a time.
 */
void GLCD_DrawBitmap(u8 x, u8 y,
                     u8 width, u8 height,
                     const u8 *bitmap)
{
    u8 row, col;
    u8 drawWidth, drawHeight;
    u8 bytesPerRow;
    u8 mask;
    u16 index;

    // Check starting coordinates.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // Check for invalid bitmap dimensions or NULL pointer.
    if(width == 0 || height == 0 || bitmap == 0)
        return;

    // Calculate how many bytes are needed for each bitmap row.
    bytesPerRow = (width + GLCD_BITMAP_BITS - 1)
                   / GLCD_BITMAP_BITS;

    drawWidth = width;
    drawHeight = height;

    // Restrict bitmap width to the display boundary.
    if(drawWidth > (GLCD_WIDTH - x))
        drawWidth = GLCD_WIDTH - x;

    // Restrict bitmap height to the display boundary.
    if(drawHeight > (GLCD_HEIGHT - y))
        drawHeight = GLCD_HEIGHT - y;

    // Process each bitmap row.
    for(row = 0; row < drawHeight; row++)
    {
        // Process each bitmap column.
        for(col = 0; col < drawWidth; col++)
        {
            // Calculate the bitmap byte index.
            index = (u16)row * bytesPerRow
                    + col / GLCD_BITMAP_BITS;

            // Select the required bit from the bitmap byte.
            mask = GLCD_BITMAP_MASK
                   >> (col % GLCD_BITMAP_BITS);

            // Turn ON or OFF the corresponding GLCD pixel.
            if(bitmap[index] & mask)
                GLCD_SetPixel(x + col, y + row);
            else
                GLCD_ClearPixel(x + col, y + row);
        }
    }
}


/*
 * Clears a rectangular region of the framebuffer.
 * All pixels inside the specified area are turned OFF.
 */
void GLCD_ClearRegion(u8 x, u8 y,
                      u8 width, u8 height)
{
    u8 row, col;

    // Check starting coordinates.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // Check for zero dimensions.
    if(width == 0 || height == 0)
        return;

    // Restrict region dimensions to the display boundary.
    if(width > (GLCD_WIDTH - x))
        width = GLCD_WIDTH - x;

    if(height > (GLCD_HEIGHT - y))
        height = GLCD_HEIGHT - y;

    // Clear every pixel inside the region.
    for(row = 0; row < height; row++)
    {
        for(col = 0; col < width; col++)
        {
            GLCD_ClearPixel(x + col, y + row);
        }
    }
}


/*
 * Inverts all pixels inside a rectangular region.
 * ON pixels become OFF and OFF pixels become ON.
 */
void GLCD_InvertRegion(u8 x, u8 y,
                       u8 width, u8 height)
{
    u8 row, col;
    u8 page, bit;

    // Check starting coordinates.
    if(x >= GLCD_WIDTH || y >= GLCD_HEIGHT)
        return;

    // Check for zero dimensions.
    if(width == 0 || height == 0)
        return;

    // Restrict region dimensions to the display boundary.
    if(width > (GLCD_WIDTH - x))
        width = GLCD_WIDTH - x;

    if(height > (GLCD_HEIGHT - y))
        height = GLCD_HEIGHT - y;

    // Process every row in the selected region.
    for(row = 0; row < height; row++)
    {
        // Find the page and bit position for this row.
        page = (y + row) / GLCD_PAGE_HEIGHT;
        bit = (y + row) % GLCD_PAGE_HEIGHT;

        // Process every column in the selected region.
        for(col = 0; col < width; col++)
        {
            // XOR toggles the selected pixel.
            GLCD_Buffer[page][x + col] ^=
                        (GLCD_PIXEL_MASK << bit);

            // Mark the modified column as dirty.
            GLCD_MarkDirty(page, x + col);
        }
    }
}


/*
 * Writes one character into the software framebuffer.
 * Font_GetChar() provides the bitmap pattern of the character.
 */
void GLCD_BufferChar(u8 x, u8 y, u8 ch)
{
    u8 col, row;
    u8 pattern;
    const u8 *font;

    // Check whether the complete character fits on the display.
    if(x > (GLCD_WIDTH - GLCD_CHAR_WIDTH) ||
       y > (GLCD_HEIGHT - GLCD_PAGE_HEIGHT))
    {
        return;
    }

    // Get the font bitmap for the requested character.
    font = Font_GetChar(ch);

    // Process all character columns, including spacing.
    for(col = 0; col < GLCD_CHAR_WIDTH; col++)
    {
        // Read font data for the actual character columns.
        if(col < GLCD_FONT_WIDTH)
            pattern = font[col];
        else
            // Keep the extra spacing column blank.
            pattern = GLCD_PIXEL_OFF;

        // Process the 8 vertical pixel positions.
        for(row = 0; row < GLCD_PAGE_HEIGHT; row++)
        {
            // Set or clear the corresponding pixel.
            if(pattern & (GLCD_PIXEL_MASK << row))
                GLCD_SetPixel(x + col, y + row);
            else
                GLCD_ClearPixel(x + col, y + row);
        }
    }
}


/*
 * Writes a complete string into the software framebuffer.
 * Characters are displayed one after another from left to right.
 */
void GLCD_BufferString(u8 x, u8 y,
                       const char *str)
{
    // Check whether the string pointer is valid.
    if(str == 0)
        return;

    // Continue until the null character is reached.
    while(*str != '\0')
    {
        // Stop if the next complete character cannot fit.
        if(x > (GLCD_WIDTH - GLCD_CHAR_WIDTH) ||
           y > (GLCD_HEIGHT - GLCD_PAGE_HEIGHT))
        {
            break;
        }

        // Draw the current character.
        GLCD_BufferChar(x, y, (u8)*str);

        // Move cursor position for the next character.
        x += GLCD_CHAR_WIDTH;

        // Move to the next character in the string.
        str++;
    }
}
