// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// Restores the words func_80055058 saved, except unk2F0.
void func_80055090(void) {
    s32* dst = &D_8007B350.vars.unkC8;
    s32* src = D_8007D430;
    s32 keep = D_8007B350.vars.unk2F0;
    s32 i;

    for (i = 0; i < 250; i++) {
        *dst++ = *src++;
    }
    D_8007B350.vars.unk2F0 = keep;
    D_8007B350.vars.unk2F8 = 0;
    D_8007B350.vars.unk2FC = 0;
}
