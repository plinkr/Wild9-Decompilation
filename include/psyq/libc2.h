// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/c/sprintf.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBC2_H
#define WILD9_PSYQ_LIBC2_H

#include "types.h"

// Conversion state of one sprintf directive (SPRINTF.OBJ).
typedef struct {
    u32 leftJustified : 1;   /* 0x00 bit 0 */
    u32 prependPlus : 1;     /* 0x00 bit 1 */
    u32 alternativeForm : 1; /* 0x00 bit 2 */
    u32 leadingZeros : 1;    /* 0x00 bit 3 */
    u32 usePrecision : 1;    /* 0x00 bit 4 */
    u32 isHalf : 1;          /* 0x00 bit 5 */
    u32 isLong : 1;          /* 0x00 bit 6 */
    u32 isLongLong : 1;      /* 0x00 bit 7 */
    char leadingChar;        /* 0x01 */
    s32 width;               /* 0x04 */
    s32 precision;           /* 0x08 */
} PrintfInfo;

#endif
