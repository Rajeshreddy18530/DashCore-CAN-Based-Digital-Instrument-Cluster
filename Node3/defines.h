
/* defines.h - Bit manipulation macros for LPC2129 */

/* Header file protection */
#ifndef DEFINES_H
#define DEFINES_H

/* Bit Manipulation Macros */

// Sets the specified bit position to 1.
#define SETBIT(WORD,BP) \
        ((WORD) |= (1UL << (BP)))

// Clears the specified bit position by making it 0.
#define CLRBIT(WORD,BP) \
        ((WORD) &= ~(1UL << (BP)))

// Toggles the specified bit.
// If the bit is 0, it becomes 1.
// If the bit is 1, it becomes 0.
#define CPLBIT(WORD,BP) \
        ((WORD) ^= (1UL << (BP)))

// Reads the value of the specified bit.
// Returns either 0 or 1.
#define READBIT(WORD,BP) \
        (((WORD) >> (BP)) & 1UL)

// Writes either 0 or 1 into the specified bit.
// First clears the selected bit and then inserts the new bit value.
#define WRITEBIT(WORD,BP,BIT) \
        ((WORD) = (((WORD) & ~(1UL << (BP))) | \
        (((BIT) & 1UL) << (BP))))

/* Multiple Bit Manipulation Macros */

// Writes a 4-bit value into the specified nibble position.
// Clears the existing 4 bits before inserting the new value.
#define WRITENIBBLE(WORD,SBP,NIBBLE) \
        ((WORD) = (((WORD) & ~(0xFUL << (SBP))) | \
        (((NIBBLE) & 0xFUL) << (SBP))))

// Writes an 8-bit value into the specified byte position.
// Clears the existing 8 bits before inserting the new value.
#define WRITEBYTE(WORD,SBP,BYTE) \
        ((WORD) = (((WORD) & ~(0xFFUL << (SBP))) | \
        (((BYTE) & 0xFFUL) << (SBP))))

// Writes a 16-bit value into the specified half-word position.
// Clears the existing 16 bits before inserting the new value.
#define WRITEHWORD(WORD,SBP,HWORD) \
        ((WORD) = (((WORD) & ~(0xFFFFUL << (SBP))) | \
        (((HWORD) & 0xFFFFUL) << (SBP))))

/* End of header file protection */
#endif
