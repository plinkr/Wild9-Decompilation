// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// !FAKE: hand written word copy. The ROM stores with swl and swr at the same
// offset (no compiler or assembler expansion of an unaligned store does
// that), in $v0, with nothing scheduled between the load and the stores.
#define COPY_WORD(d, s)                                                        \
    __asm__ volatile("lw $2, 0(%1)\n\tswl $2, 0(%0)\n\tswr $2, 0(%0)"          \
                     :                                                         \
                     : "r"(d), "r"(s)                                          \
                     : "$2", "memory")

// memmove: copies size bytes from src to dst, a word at a time once src is
// word aligned.
//! @bug The forward alignment loop does not subtract its bytes from size, so
//! up to 3 bytes too many are copied.
void func_8001FA28(void* dst, void* src, s32 size) {
    u8* d = dst;
    u8* s = src;

    if (d < s) {
        if (size >= 8) {
            while ((u32)s & 3) {
                *d++ = *s++;
            }
            while (size >= 4) {
                COPY_WORD(d, s);
                s += 4;
                d += 4;
                size -= 4;
            }
        }
        while (--size != -1) {
            *d++ = *s++;
        }
    } else {
        d += size - 1;
        s += size - 1;
        if (size >= 8) {
            while ((u32)(s + 1) & 3) {
                *d-- = *s--;
                size--;
            }
            s -= 3;
            d -= 3;
            while (size >= 4) {
                COPY_WORD(d, s);
                s -= 4;
                d -= 4;
                size -= 4;
            }
            s += 3;
            d += 3;
        }
        while (--size != -1) {
            *d-- = *s--;
        }
    }
}
