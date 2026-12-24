// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBETC VSYNC.OBJ. Its string literal replaces the label D_80069148
// (config/unit_labels.txt).
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_vsync_1.c and libetc_vsync_2.c (MIT,
// (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries.
// The declaration of the version record and the name of the static function:
// Ported from psy-q-decomp src/etc/vsync.c (MIT, (c) 2024 the psy-q-decomp
// contributors).

#include "types.h"
#include "functions.h"
#include "globals.h"

static void v_wait(s32 count, s32 max);

// The version record of the library ("Ps", library 6, 4.2), which nothing
// reads: __ps_libinfo__ in psy-q-decomp.
static s32 D_800741D8[2] = {0x21067350, 0x004238AD};

static volatile s32* s_GpuStatus = (volatile s32*)0x1F801814;
// Root counter 1 counts hblanks.
static volatile s32* s_Counter1Count = (volatile s32*)0x1F801110;
// The hblank and vblank counts when VSync last returned.
static volatile s32 s_PrevHcount = 0;
static volatile s32 s_PrevVcount = 0;

s32 VSync(s32 mode) {
    volatile s32 h;
    s32 stat = *s_GpuStatus;
    s32 ret;
    s32 v;
    s32 timeout;
    s32 n;

    do {
        h = *s_Counter1Count;
    } while (h != *s_Counter1Count);
    ret = (h - s_PrevHcount) & 0xFFFF;
    if (mode < 0) {
        return Vcount;
    }
    if (mode == 1) {
        return ret;
    }
    // With a literal 1 in the next line VSync is two instructions shorter.
    n = 1;
    v = mode > 0 ? s_PrevVcount - n + mode : s_PrevVcount;
    timeout = mode > 0 ? mode - 1 : 0;
    v_wait(v, timeout);
    stat = *s_GpuStatus;
    v_wait(Vcount + 1, 1);
    if ((stat & 0x400000) && ((stat ^ *s_GpuStatus) >= 0)) {
        do {
        } while (!((stat ^ *s_GpuStatus) & 0x80000000));
    }
    s_PrevVcount = Vcount;
    do {
        s_PrevHcount = *s_Counter1Count;
    } while (s_PrevHcount != *s_Counter1Count);
    return ret;
}

static void v_wait(s32 count, s32 max) {
    volatile s32 timeout = max << 15;

    while (Vcount < count) {
        if (--timeout == -1) {
            puts("VSync: timeout\n");
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}
