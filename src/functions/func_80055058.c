// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Saves the 250 words of D_8007B350 from unkC8 on into D_8007D430.
void func_80055058(void) {
    s32* src = &D_8007B350.vars.unkC8;
    s32* dst = D_8007D430;
    s32 i;

    for (i = 0; i < 250; i++) {
        *dst++ = *src++;
    }
}
