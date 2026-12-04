// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"

void func_8005839C(void* ptr, s32 count) {
    s32 i;
    s32* dst = ptr;

    for (i = count - 1; i != -1; i--) {
        *dst++ = 0;
    }
}
