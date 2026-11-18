// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"

void func_80064584(u32* dst, u32* src, u32 count, s32 unused) {
    u32 i;

    for (i = 0; i < count; i++) {
        *dst++ = *src++;
    }
}
