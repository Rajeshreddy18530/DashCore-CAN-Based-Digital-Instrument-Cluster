
#include "glcd_icons.h"   // Includes icon declarations and required definitions.

// Stores the temperature sensor icon bitmap (16 bytes).
const u8 Temp_Icon[ICON_SIZE] =
{
    0x3C,  // Top portion of the thermometer.
    0x42,  // Outer boundary of the icon.
    0x42,  // Thermometer body.
    0x42,  // Thermometer body.
    0x5A,  // Inner temperature markings.
    0x5A,  // Inner temperature markings.
    0x5A,  // Inner temperature markings.
    0x5A,  // Inner temperature markings.
    0x99,  // Lower thermometer portion.
    0xBD,  // Temperature indicator.
    0xBD,  // Temperature indicator.
    0x81,  // Lower boundary.
    0x42,  // Bottom outline.
    0x3C,  // Bottom curved portion.
    0x00,  // Empty row.
    0x00   // Empty row.
};

// Stores the fuel level indicator icon bitmap (16 bytes).
const u8 Fuel_Icon[ICON_SIZE] =
{
    0xF0,  // Top portion of the fuel container.
    0x90,  // Left and right boundaries.
    0x96,  // Fuel level indication.
    0x95,  // Fuel level indication.
    0x95,  // Fuel level indication.
    0xF5,  // Fuel container boundary.
    0x95,  // Fuel level indication.
    0x95,  // Fuel level indication.
    0x95,  // Fuel level indication.
    0x95,  // Fuel level indication.
    0x95,  // Fuel level indication.
    0x97,  // Lower fuel container portion.
    0x90,  // Bottom boundary.
    0xF0,  // Bottom portion of the container.
    0xF8,  // Extended boundary.
    0x00   // Empty row.
};

// Stores the warning symbol icon bitmap (16 bytes).
const u8 Warning_Icon[ICON_SIZE] =
{
    0x00,  // Empty row.
    0x18,  // Upper warning symbol.
    0x18,  // Upper warning symbol.
    0x24,  // Left and right diagonal portions.
    0x24,  // Left and right diagonal portions.
    0x5A,  // Inner warning symbol.
    0x5A,  // Inner warning symbol.
    0x5A,  // Inner warning symbol.
    0x81,  // Outer boundary.
    0x99,  // Lower warning symbol.
    0x81,  // Lower boundary.
    0xFF,  // Complete horizontal boundary.
    0x00,  // Empty row.
    0x00,  // Empty row.
    0x00,  // Empty row.
    0x00   // Empty row.
};

// Stores the CAN communication icon bitmap (16 bytes).
const u8 CAN_Icon[ICON_SIZE] =
{
    0x00,  // Empty row.
    0xE7,  // Upper CAN icon boundary.
    0xA5,  // Inner CAN symbol.
    0xE7,  // CAN icon boundary.
    0x24,  // Communication connection.
    0x24,  // Communication connection.
    0x3C,  // Central connection portion.
    0x18,  // Lower connection portion.
    0x18,  // Lower connection portion.
    0x18,  // Lower connection portion.
    0x3C,  // Connection boundary.
    0x24,  // Lower connection detail.
    0x3C,  // Bottom boundary.
    0x00,  // Empty row.
    0x00,  // Empty row.
    0x00   // Empty row.
};
