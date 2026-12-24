// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBETC INTR_DMA.OBJ. Its string literals replace the labels D_800691C8 and
// D_800691E4 (config/unit_labels.txt).
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libetc_intr_dma_1.c and libetc_intr_dma_2.c (MIT,
// (c) 2026 Bash Alarmist), derived from Sony's PsyQ libraries. The names of
// the static functions are those of psy-q-decomp src/etc/intr_dma.c.

#include "types.h"
#include "functions.h"
#include "psyq/libetc.h"

static void trapIntrDMA(void);
static Callback setIntrDMA(s32 index, Callback callback);
static void memclrIntrDMA(void* ptr, s32 count);

static volatile u32* s_DmaInterrupt = (volatile u32*)0x1F8010F4;
static Callback s_DmaCallbacks[8] = {0};
// The MADR of channel 0. Each channel has four words of registers.
static u32* s_DmaMadr = (u32*)0x1F801080;

void* startIntrDMA(void) {
    memclrIntrDMA(s_DmaCallbacks, 8);
    *s_DmaInterrupt = 0;
    InterruptCallback(3, trapIntrDMA);
    return setIntrDMA;
}

static void trapIntrDMA(void) {
    u32 mask;
    s32 i;

    while ((mask = (*s_DmaInterrupt >> 24) & 0x7f) != 0) {
        for (i = 0; (mask != 0) && (i < 7); i++, mask >>= 1) {
            if (mask & 1) {
                *s_DmaInterrupt &= (0xffffff | (1 << (i + 24)));
                if (s_DmaCallbacks[i] != 0) {
                    s_DmaCallbacks[i]();
                }
            }
        }
    }

    if (((*s_DmaInterrupt & 0xFF000000) == 0x80000000) ||
        (*s_DmaInterrupt & 0x8000)) {
        printf("DMA bus error: code=%08x\n", *s_DmaInterrupt);
        for (i = 0; i < 7; i++) {
            printf("MADR[%d]=%08x\n", i, s_DmaMadr[4 * i]);
        }
    }
}

static Callback setIntrDMA(s32 index, Callback callback) {
    Callback prev = s_DmaCallbacks[index];

    if (callback != prev) {
        if (callback != 0) {
            s_DmaCallbacks[index] = callback;
            *s_DmaInterrupt =
                (*s_DmaInterrupt & 0xFFFFFF) | 0x800000 | (1 << (index + 16));
        } else {
            s_DmaCallbacks[index] = 0;
            *s_DmaInterrupt = ((*s_DmaInterrupt & 0xFFFFFF) | 0x800000) &
                              ~(1 << (index + 16));
        }
    }
    return prev;
}

// memclr in psy-q-decomp. INTR.OBJ and INTR_VB.OBJ have their own copies.
static void memclrIntrDMA(void* ptr, s32 count) {
    s32 i;
    s32* dst = ptr;

    for (i = count - 1; i != -1; i--) {
        *dst++ = 0;
    }
}
