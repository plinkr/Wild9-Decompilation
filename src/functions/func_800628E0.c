// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_iso9660.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
s32 func_800628E0(void) {
    CdlLBA lba;
    u8* p;
    s32 i;

    if (func_80062EE4(1, 0x10, D_8007A2E0) != 1) {
        if (D_80075FF8 > 0) {
            printf(D_80069B44);
        }
        return 0;
    }
    if (strncmp((char*)&D_8007A2E0[1], D_80069B70, 5) != 0) {
        if (D_80075FF8 > 0) {
            printf(D_80069B78);
        }
        return 0;
    }

    (&lba)->i = ((CdlLBA*)&D_8007A2E0[0x8C])->i;
    if (func_80062EE4(1, lba.addr, D_8007A2E0) != 1) {
        if (D_80075FF8 > 0) {
            printf(D_80069BA8, lba.addr);
        }
        return 0;
    }

    p = D_8007A2E0;
    if (D_80075FF8 > 1) {
        printf(D_80069BCC);
    }
    i = 0;
    while (p < D_8007A2E0 + 0x800) {
        if (p[0] == 0) {
            break;
        }
        ((CdlLBA*)&D_80078CE0[i].lba)->i = ((CdlLBA*)&p[2])->i;
        D_80078CE0[i].parent = p[6];
        D_80078CE0[i].number = i + 1;
        memcpy((u8*)D_80078CE0[i].name, &p[8], p[0]);
        D_80078CE0[i].name[p[0]] = '\0';
        p += 8 + p[0] + p[0] % 2;
        if (D_80075FF8 > 1) {
            printf(D_80069BEC, D_80078CE0[i].lba, D_80078CE0[i].number,
                   D_80078CE0[i].parent, D_80078CE0[i].name);
        }
        if (++i >= 128) {
            break;
        }
    }
    if (i < 128) {
        D_80078CE0[i].parent = 0;
    }

    D_80076304 = 0;
    if (D_80075FF8 > 1) {
        printf(D_80069C00, i);
    }
    return 1;
}
