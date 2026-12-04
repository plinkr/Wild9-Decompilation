// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_bios_1.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#ifndef WILD9_PSYQ_LIBCD_BIOS_H
#define WILD9_PSYQ_LIBCD_BIOS_H

#include "types.h"
#include "functions.h"
#include "globals.h"

// The helpers BIOS.OBJ inlines into CD_sync, CD_ready, CD_cw and CD_datasync.
// Copies a command result; nothing for a null destination.
static inline void cd_memcpy(void* dst, volatile void* src, u32 n) {
    u8* d = (u8*)dst;
    u8* s = (u8*)src;

    if (d == 0) {
        return;
    }
    while (n--) {
        *d++ = *s++;
    }
}

// Arms the timeout: 960 vertical blanks (16 s at 60 Hz) from now.
static inline void cd_set_alarm(char* name) {
    D_800786C8.time = VSync(-1) + 960;
    D_800786C8.count = 0;
    D_800786C8.name = name;
}

// -1 once the timeout expired or after 0x3C0000 polls, after reporting it
// and flushing the controller.
static inline s32 cd_get_alarm(void) {
    if (D_800786C8.time < VSync(-1) || D_800786C8.count++ > 0x3C0000) {
        puts(D_800699A4);
        printf(D_800699B4, D_800786C8.name, D_80076014[D_8007600D],
               D_80076094[D_800762CC[0]], D_80076094[D_800762CC[1]]);
        CD_flush();
        return -1;
    }
    return 0;
}

// The interrupt callback, run by hand when the caller is itself inside a
// callback and interrupts cannot arrive.
static inline void cd_callback(void) {
    s32 intr;
    u8 reg;

    reg = *D_800762B4 & 3;
    while (1) {
        intr = func_80060E88();
        if (intr == 0) {
            break;
        }
        if ((intr & 4) && D_80075FF0 != 0) {
            D_80075FF0(D_800762CC[1], D_800786B8);
        }
        if ((intr & 2) && D_80075FEC != 0) {
            D_80075FEC(D_800762CC[0], D_800786B0);
        }
    }
    *D_800762B4 = reg;
}

#endif
