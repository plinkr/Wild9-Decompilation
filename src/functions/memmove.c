// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/c/memmove.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h" // IWYU pragma: keep

void* memmove(u8* dest, u8* src, s32 count) {
    if (dest >= src) {
        while (count-- > 0) {
            dest[count] = src[count];
        }
    } else {
        while (count-- > 0) {
            *dest++ = *src++;
        }
    }
    return dest;
}
