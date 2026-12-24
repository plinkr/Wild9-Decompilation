// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBETC INTR_VB.OBJ.
// Ported from psy-q-decomp src/etc/intr_vb.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries. trapIntrVSync and
// setIntrVSync: Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_vb_2.c (MIT, (c) 2026 Bash Alarmist).

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libetc.h"

static void trapIntrVSync(void);
static Callback setIntrVSync(s32 index, Callback callback);
static void memclrIntrVSync(void* ptr, s32 count);

static Callback s_VSyncCallbacks[8] = {0};
// The vblank count. Not static: VSYNC.OBJ reads it.
volatile s32 Vcount = 0;
static volatile u32* s_Counter1Mode = (volatile u32*)0x1F801114;

void* startIntrVSync(void) {
    *s_Counter1Mode = 0x107;
    Vcount = 0;
    memclrIntrVSync(s_VSyncCallbacks, 8);
    InterruptCallback(0, trapIntrVSync);
    return setIntrVSync;
}

static void trapIntrVSync(void) {
    s32 i;

    Vcount++;
    for (i = 0; i < 8; i++) {
        if (s_VSyncCallbacks[i] != 0) {
            s_VSyncCallbacks[i]();
        }
    }
}

static Callback setIntrVSync(s32 index, Callback callback) {
    Callback prev = s_VSyncCallbacks[index];

    if (callback != prev) {
        s_VSyncCallbacks[index] = callback;
    }
    return prev;
}

// memclr in psy-q-decomp. INTR.OBJ and INTR_DMA.OBJ have their own copies.
static void memclrIntrVSync(void* ptr, s32 count) {
    s32 i;
    s32* dst = ptr;

    for (i = count - 1; i != -1; i--) {
        *dst++ = 0;
    }
}
