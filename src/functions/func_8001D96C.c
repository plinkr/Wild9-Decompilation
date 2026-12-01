// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "globals.h"

void func_8001D96C(s32 arg0, s32 arg1) {
    if ((D_8007B350.unk2C != 0 && D_8007754C != 6) || (arg1 & 0xFF) == 0) {
        D_80077708[arg0] = arg1 & 0xFF;
    }
}
