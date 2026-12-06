// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBAPI COUNTER.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libapi_counter_1.c and libapi_counter_2.c (MIT,
// (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "psyq/libapi.h"

// D_800741B8[1] is the interrupt mask register and D_800741C0 each counter's
// bit in it.
static volatile s32* D_800741B8 = (volatile s32*)0x1F801070;
static volatile Counter* D_800741BC = (volatile Counter*)0x1F801100;
static s32 D_800741C0[4] = {0x10, 0x20, 0x40, 0x1};

s32 SetRCnt(s32 spec, u16 target, s32 flags) {
    s32 n = spec & 0xFFFF;
    s32 mode = 0x48;

    if (n > 2) {
        return 0;
    }
    D_800741BC[n].mode = 0;
    D_800741BC[n].target = target;
    if ((u32)n < 2) {
        if (flags & RCntMdGATE) {
            mode = 0x49;
        }
        if ((flags & RCntMdSC) == 0) {
            mode |= 0x100;
        }
    } else if (n == 2) {
        if ((flags & RCntMdSC) == 0) {
            mode = 0x248;
        }
    }
    if (flags & RCntMdINTR) {
        mode |= 0x10;
    }
    D_800741BC[n].mode = mode;
    return 1;
}

s32 GetRCnt(u32 spec) {
    s32 i = spec & 0xFFFF;

    if (i >= 3) {
        return 0;
    }
    return D_800741BC[i].rootCounter;
}

s32 StartRCnt(u32 spec) {
    s32 i = spec & 0xFFFF;

    D_800741B8[1] |= D_800741C0[i];
    return i < 3;
}

s32 StopRCnt(u32 spec) {
    s32 i = spec & 0xFFFF;

    D_800741B8[1] &= ~D_800741C0[i];
    return 1;
}

s32 ResetRCnt(u32 spec) {
    s32 i = spec & 0xFFFF;

    if (i >= 3) {
        return 0;
    }
    D_800741BC[i].rootCounter = 0;
    return 1;
}
