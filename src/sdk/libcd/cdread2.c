// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBCD CDREAD2.OBJ.
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_cdread2_1.c (MIT, (c) 2026 Bash Alarmist).
// StCdInterrupt2: Ported from psy-q-decomp src/cd/cdread2.c (MIT, (c) 2024 the
// psy-q-decomp contributors). Both derive from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

static void StCdInterrupt2(u8 intr, u8* result);

s32 CdRead2(s32 mode) {
    u8 param = mode;

    CdControl(CdlSetmode, &param, NULL);
    if (mode & CdlModeStream) {
        if (mode & CdlModeSize1) {
            StMode = 0;
        } else {
            StMode = 1;
        }
        CdDataCallback(data_ready_callback);
        CdReadyCallback(StCdInterrupt2);
    }
    return CdControl(CdlReadS, NULL, NULL);
}

static void StCdInterrupt2(u8 intr, u8* result) { StCdInterrupt(); }
