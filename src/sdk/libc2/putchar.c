// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBC2 PUTCHAR.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libc2_putchar.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "psyq/ctype.h"

static s32 s_Column = 0;
static s32 s_BufferCount = 0;
static u8 s_Buffer[32];

// Sony built the object with -O3, which inlined both functions in putchar; the
// `inline` stands for it.
inline void _putchar(s8 c) {
    switch (c) {
    case '\n':
        _putchar('\r');
        s_Column = 0;
        break;
    case '\t':
        do {
            _putchar(' ');
        } while (s_Column & 7);
        return;
    default:
        //! @bug '\r' does not reset the column, so a tab after it stops short.
        if ((_ctype_ + 1)[(u8)c] & (_P | _U | _L | _N | _B)) {
            s_Column++;
        }
        break;
    }
    if (s_BufferCount >= 32) {
        write(1, s_Buffer, s_BufferCount);
        s_BufferCount = 0;
    }
    s_Buffer[s_BufferCount++] = c;
}

inline void _putchar_flash(void) {
    if (s_BufferCount > 0) {
        write(1, s_Buffer, s_BufferCount);
        s_BufferCount = 0;
    }
}

void putchar(s8 c) {
    _putchar(c);
    _putchar_flash();
}
