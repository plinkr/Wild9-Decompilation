// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void func_80055138(void) {
    s32* p = &D_8007B350.vars.unk4B0;
    s32 i;

    for (i = 49; i >= 0; i--) {
        *p++ = 0;
    }
}
