// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD EVENT.OBJ.
// Ported from psy-q-decomp src/cd/event.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

static void def_cbsync(u8 intr, u8* result);
static void def_cbready(u8 intr, u8* result);
static void def_cbread(u8 intr, u8* result);

s32 CdInit(void) {
    s32 i = 4;

    while (CdReset(CdlModeDA) != 1) {
        if (--i == -1) {
            printf("CdInit: Init failed\n");
            return 0;
        }
    }
    CdSyncCallback(def_cbsync);
    CdReadyCallback(def_cbready);
    CdReadCallback(def_cbread);
    CdReadMode(0);
    return 1;
}

static void def_cbsync(u8 intr, u8* result) { DeliverEvent(HwCdRom, EvSpCOMP); }

static void def_cbready(u8 intr, u8* result) { DeliverEvent(HwCdRom, EvSpDR); }

static void def_cbread(u8 intr, u8* result) { DeliverEvent(HwCdRom, EvSpDR); }
