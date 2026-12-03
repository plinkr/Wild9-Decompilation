// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

// The ROM has the bodies of func_8001D96C and func_8001D9B8 inlined here.
void func_8001D8DC(s32 arg0, s32 arg1, s32 arg2) {
    if ((D_8007B350.vars.unk2C != 0 && D_8007754C != 6) || (arg1 & 0xFF) == 0) {
        D_80077708[arg0] = arg1 & 0xFF;
    }
    if ((D_8007B350.vars.unk2C != 0 && D_8007754C != 6) || (arg2 & 0xFF) == 0) {
        D_800776F8[arg0][1] = arg2;
    }
}
