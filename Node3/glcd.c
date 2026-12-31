
// Includes LPC2129 microcontroller register definitions.
#include <LPC21xx.h>

// Includes user-defined data types such as u8 and u32.
#include "types.h"

// Includes bit manipulation macros such as SETBIT and CLRBIT.
#include "defines.h"

// Includes GLCD function declarations.
#include "glcd.h"

// Includes GLCD pin configurations, commands and timing definitions.
#include "glcd_defines.h"

// Includes GPIO pin function configuration function.
#include "PinFunSet.h"

// Includes software delay function declarations.
#include "delay.h"

// Includes font character bitmap function declaration.
#include "font.h"


// Function to display a single character at the specified GLCD position.
void GLCD_Char(u8 x, u8 page, u8 ch)
{
    // Loop variable used to access each column of the character bitmap.
    u8 i;

    // Pointer used to access the bitmap data of the selected character.
    const u8 *font;

    // Checks whether the character position exceeds the display width
    // or the selected page is outside the valid GLCD page range.
    if(x > (GLCD_WIDTH - GLCD_CHAR_WIDTH) ||
       page >= GLCD_PAGES)
    {
        // Stops the function if the position is invalid.
        return;
    }

    // Gets the bitmap pattern corresponding to the given character.
    font = Font_GetChar(ch);

    // Writes each column of the character bitmap to the GLCD.
    for(i = 0; i < GLCD_FONT_WIDTH; i++)
    {
        // Sets the cursor to the current character column and page.
        GLCD_SetCursor(x + i, page);

        // Writes the corresponding font bitmap byte to the display.
        GLCD_WriteData(font[i]);
    }

    // Moves the cursor to the column immediately after the font bitmap.
    GLCD_SetCursor(x + GLCD_FONT_WIDTH, page);

    // Writes an empty column to provide spacing between characters.
    GLCD_WriteData(0x00);
}


// Function to display a complete string on the GLCD.
void GLCD_String(u8 x, u8 page, const char *str)
{
    // Continues displaying characters until the null character is reached.
    while(*str != '\0')
    {
        // Checks whether the next character can fit within the display
        // and whether the selected page is valid.
        if(x > (GLCD_WIDTH - GLCD_CHAR_WIDTH) ||
           page >= GLCD_PAGES)
        {
            // Stops displaying when the available display area is exceeded.
            break;
        }

        // Displays the current character at the specified position.
        GLCD_Char(x, page, (u8)*str);

        // Moves the horizontal position to the next character location.
        x += GLCD_CHAR_WIDTH;

        // Moves the string pointer to the next character.
        str++;
    }
}


/* Controller Selection */

// Function to select the left, right or both GLCD controllers.
void GLCD_SelectChip(u8 chip)
{
    // First makes the left controller inactive.
    WRITEBIT(IO1PIN, GLCD_CS1, GLCD_CS_INACTIVE);

    // First makes the right controller inactive.
    WRITEBIT(IO1PIN, GLCD_CS2, GLCD_CS_INACTIVE);

    // Checks whether the left controller or both controllers are selected.
    if(chip == GLCD_LEFT || chip == GLCD_BOTH)
    {
        // Activates the left GLCD controller.
        WRITEBIT(IO1PIN, GLCD_CS1, GLCD_CS_ACTIVE);
    }

    // Checks whether the right controller or both controllers are selected.
    if(chip == GLCD_RIGHT || chip == GLCD_BOTH)
    {
        // Activates the right GLCD controller.
        WRITEBIT(IO1PIN, GLCD_CS2, GLCD_CS_ACTIVE);
    }
}


/* GLCD Command Writing */

// Function to send a command to the GLCD controller.
void GLCD_WriteCmd(u8 cmd)
{
    // Sets RS LOW to select command/register instruction mode.
    CLRBIT(IO0PIN, GLCD_RS);

    // Sets RW LOW to select write operation.
    CLRBIT(IO1PIN, GLCD_RW);

    // Clears the GLCD data bus before writing the new command.
    IO0CLR = GLCD_DATA_MASK;

    // Places the command value on the GLCD data bus.
    IO0SET = (u32)cmd;

    // Waits for the required data setup time.
    delay_us(GLCD_SETUP_DELAY);

    // Sets the main Enable signal HIGH to begin the write operation.
    SETBIT(IO0PIN, GLCD_EN);

    // Checks whether the additional EN1 control signal is enabled.
#if GLCD_USE_EN1

    // Activates the additional Enable signal.
    SETBIT(IO1PIN, GLCD_EN1);
#endif

    // Maintains the Enable signal for the required duration.
    delay_us(GLCD_ENABLE_DELAY);

    // Sets the main Enable signal LOW to complete the write operation.
    CLRBIT(IO0PIN, GLCD_EN);

    // Checks whether the additional EN1 control signal is enabled.
#if GLCD_USE_EN1

    // Deactivates the additional Enable signal.
    CLRBIT(IO1PIN, GLCD_EN1);
#endif

    // Waits for the required hold time after the Enable pulse.
    delay_us(GLCD_HOLD_DELAY);

    // Waits for the required delay before the next write operation.
    delay_us(GLCD_WRITE_DELAY);
}


/* GLCD Data Writing */

// Function to send display data to the GLCD controller.
void GLCD_WriteData(u8 data)
{
    // Sets RS HIGH to select display data/register mode.
    SETBIT(IO0PIN, GLCD_RS);

    // Sets RW LOW to select write operation.
    CLRBIT(IO1PIN, GLCD_RW);

    // Clears the GLCD data bus before writing new data.
    IO0CLR = GLCD_DATA_MASK;

    // Places the display data byte on the GLCD data bus.
    IO0SET = (u32)data;

    // Waits for the required data setup time.
    delay_us(GLCD_SETUP_DELAY);

    // Activates the main Enable signal.
    SETBIT(IO0PIN, GLCD_EN);

    // Checks whether the additional EN1 control signal is enabled.
#if GLCD_USE_EN1

    // Activates the additional Enable signal.
    SETBIT(IO1PIN, GLCD_EN1);
#endif

    // Maintains the Enable signal for the required duration.
    delay_us(GLCD_ENABLE_DELAY);

    // Deactivates the main Enable signal.
    CLRBIT(IO0PIN, GLCD_EN);

    // Checks whether the additional EN1 control signal is enabled.
#if GLCD_USE_EN1

    // Deactivates the additional Enable signal.
    CLRBIT(IO1PIN, GLCD_EN1);
#endif

    // Waits for the required hold time.
    delay_us(GLCD_HOLD_DELAY);

    // Waits before the next GLCD write operation.
    delay_us(GLCD_WRITE_DELAY);
}


/* GLCD Cursor Position */

// Function to position the cursor at the specified column and page.
void GLCD_SetCursor(u8 x, u8 page)
{
    // Checks whether the requested column or page is outside the display.
    if(x >= GLCD_WIDTH || page >= GLCD_PAGES)

        // Stops execution if the position is invalid.
        return;

    // Checks whether the requested column belongs to the left controller.
    if(x < GLCD_CHIP_WIDTH)
    {
        // Selects the left GLCD controller.
        GLCD_SelectChip(GLCD_LEFT);
    }
    else
    {
        // Selects the right GLCD controller.
        GLCD_SelectChip(GLCD_RIGHT);

        // Converts the global column number into the right controller's
        // local column number by subtracting its starting column.
        x = x - GLCD_CHIP_WIDTH;
    }

    // Sends the page selection command to the selected controller.
    GLCD_WriteCmd(GLCD_SET_PAGE | page);

    // Sends the column selection command to the selected controller.
    GLCD_WriteCmd(GLCD_SET_COLUMN | x);
}


/* GLCD Clear Display */

// Function to clear the complete GLCD display.
void GLCD_Clear(void)
{
    // Variables used to select each page and column.
    u8 page, column;

    // Selects both GLCD controllers so that the complete display is cleared.
    GLCD_SelectChip(GLCD_BOTH);

    // Iterates through all GLCD pages.
    for(page = 0; page < GLCD_PAGES; page++)
    {
        // Selects the current page.
        GLCD_WriteCmd(GLCD_SET_PAGE | page);

        // Sets the starting column to zero.
        GLCD_WriteCmd(GLCD_SET_COLUMN);

        // Iterates through every column of one GLCD controller.
        for(column = 0;
            column < GLCD_CHIP_WIDTH;
            column++)
        {
            // Writes zero to clear the current display column.
            GLCD_WriteData(0x00);
        }
    }

    // Returns the cursor to the starting display position.
    GLCD_SetCursor(0, 0);
}


/* GLCD Initialization */

// Function to configure and initialize the GLCD.
void Init_GLCD(void)
{
    // Loop variable used for GPIO pin configuration.
    u32 i;


    /* Port 0 Pin Function Configuration */

    // Configures P0.0 to P0.7 for GPIO operation.
    for(i = 0; i < 8; i++)
    {
        // Selects GPIO function for the corresponding Port 0 pin.
        PinFunSet(0, i, GLCD_GPIO_FUNC);
    }

    // Configures the RS control pin for GPIO operation.
    PinFunSet(0, GLCD_RS, GLCD_GPIO_FUNC);

    // Configures the main Enable control pin for GPIO operation.
    PinFunSet(0, GLCD_EN, GLCD_GPIO_FUNC);


    /* Disable Port 1 Trace Function */

    // Disables the configured Port 1 trace function.
    // This allows the corresponding pins to be used as GPIO.
    CLRBIT(PINSEL2, GLCD_TRACE_BIT);


    /* Initial Output Levels */

    // Initially drives the data bus, RS and Enable pins LOW.
    IO0CLR = GLCD_DATA_MASK |
             (1UL << GLCD_RS) |
             (1UL << GLCD_EN);

    // Initially drives the RW control pin LOW.
    IO1CLR = (1UL << GLCD_RW);

    // Makes the left GLCD controller inactive initially.
    WRITEBIT(IO1PIN, GLCD_CS1, GLCD_CS_INACTIVE);

    // Makes the right GLCD controller inactive initially.
    WRITEBIT(IO1PIN, GLCD_CS2, GLCD_CS_INACTIVE);


    /* GPIO Direction Configuration */

    // Configures all GLCD data bus pins as outputs.
    IO0DIR |= GLCD_DATA_MASK;

    // Configures the RS control pin as an output.
    SETBIT(IO0DIR, GLCD_RS);

    // Configures the main Enable control pin as an output.
    SETBIT(IO0DIR, GLCD_EN);

    // Configures the RW control pin as an output.
    SETBIT(IO1DIR, GLCD_RW);

    // Configures the left chip select pin as an output.
    SETBIT(IO1DIR, GLCD_CS1);

    // Configures the right chip select pin as an output.
    SETBIT(IO1DIR, GLCD_CS2);


    // Checks whether the additional EN1 signal is enabled.
#if GLCD_USE_EN1

    // Initially drives the additional Enable pin LOW.
    CLRBIT(IO1PIN, GLCD_EN1);

    // Configures the additional Enable pin as an output.
    SETBIT(IO1DIR, GLCD_EN1);
#endif

    // Waits for the GLCD power-on initialization time.
    delay_ms(GLCD_POWERON_DELAY);


    /* Initialize Both Controllers */

    // Selects both GLCD controllers.
    GLCD_SelectChip(GLCD_BOTH);

    // Sends the display OFF command to both controllers.
    GLCD_WriteCmd(GLCD_DISPLAY_OFF);

    // Sets the display starting line.
    GLCD_WriteCmd(GLCD_START_LINE);

    // Clears the complete display memory.
    GLCD_Clear();

    // Selects both controllers again.
    GLCD_SelectChip(GLCD_BOTH);

    // Sends the display ON command to both controllers.
    GLCD_WriteCmd(GLCD_DISPLAY_ON);

    // Places the cursor at the first column and first page.
    GLCD_SetCursor(0, 0);
}
