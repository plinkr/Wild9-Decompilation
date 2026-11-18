// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_iso9660.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
// ISO9660.OBJ was compiled with the builtin memcpy, which inlines the
// constant size copies.
s32 func_80062C48(s32 arg0) {
    s32 lba;
    u8* ptr;
    s32 i;

    if (arg0 == D_80076304) {
        return 1;
    }
    if (func_80062EE4(1, (D_80078CE0 - 1)[arg0].lba, D_8007A2E0) != 1) {
        if (D_80075FF8 > 0) {
            printf(D_80069C24);
        }
        return -1;
    }
    if (D_80075FF8 > 1) {
        printf(D_80069C44);
    }
    i = 0;
    ptr = D_8007A2E0;
    while (ptr < D_8007A2E0 + 0x800) {
        if (ptr[0] == 0) {
            break;
        }
        __builtin_memcpy(&lba, &ptr[2], 4);
        CdIntToPos(lba, &D_800786E0[i].pos);
        __builtin_memcpy(&D_800786E0[i].size, &ptr[10], 4);
        switch (i) {
        case 0:
            __builtin_memcpy(D_800786E0[0].name, D_80069C60, 2);
            break;
        case 1:
            __builtin_memcpy(D_800786E0[1].name, D_80069C64, 3);
            break;
        default:
            memcpy((u8*)D_800786E0[i].name, &ptr[0x21], ptr[0x20]);
            D_800786E0[i].name[ptr[0x20]] = '\0';
            break;
        }
        if (D_80075FF8 > 1) {
            printf(D_80069C68, D_800786E0[i].pos.minute,
                   D_800786E0[i].pos.second, D_800786E0[i].pos.sector,
                   D_800786E0[i].size, D_800786E0[i].name);
        }
        ptr += ptr[0];
        if (++i >= 64) {
            break;
        }
    }
    D_80076304 = arg0;
    if (i < 64) {
        D_800786E0[i].name[0] = '\0';
    }
    if (D_80075FF8 > 1) {
        printf(D_80069C84, i);
    }
    return 1;
}
