// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"
#include "pad_tables.h"

void func_8001DE60(s32 arg0) {
    if (arg0 == 0) {
        PadInitDirect((u8*)&D_8007C230[0], (u8*)&D_8007C230[1]);
        PadStartCom();
        D_800776F0[0] = D_8007C230[0].unk1;
        D_800776F0[1] = D_8007C230[1].unk1;
    }
    D_800776E8[0] = 0;
    D_800776E8[1] = 0;
    D_800776F8[0][0] = 0;
    D_800776F8[0][1] = 0;
    D_800776F8[1][0] = 0;
    D_800776F8[1][1] = 0;
    D_80077700[0] = 0;
    D_80077700[1] = 0;
    D_80077708[0] = 0;
    D_80077708[1] = 0;
}
