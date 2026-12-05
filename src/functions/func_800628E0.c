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
    IsoPathRecord* rec;
    s32 i;

    if (func_80062EE4(1, 0x10, D_8007A2E0.data) != 1) {
        if (D_80075FF8 > 0) {
            printf(D_80069B44);
        }
        return 0;
    }
    if (strncmp(D_8007A2E0.pvd.id, D_80069B70, 5) != 0) {
        if (D_80075FF8 > 0) {
            printf(D_80069B78);
        }
        return 0;
    }

    // Upstream's form: pre970318 keeps `lba` in memory for it. `lba.i` misses
    // by 2 lines.
    (&lba)->i = D_8007A2E0.pvd.pathTable;
    if (func_80062EE4(1, lba.addr, D_8007A2E0.data) != 1) {
        if (D_80075FF8 > 0) {
            printf(D_80069BA8, lba.addr);
        }
        return 0;
    }

    p = D_8007A2E0.data;
    if (D_80075FF8 > 1) {
        printf(D_80069BCC);
    }
    i = 0;
    while (p < D_8007A2E0.data + 0x800) {
        rec = (IsoPathRecord*)p;
        if (rec->nameLen == 0) {
            break;
        }
        D_80078CE0[i].lba.i = rec->lba;
        D_80078CE0[i].parent = rec->parent;
        D_80078CE0[i].number = i + 1;
        memcpy(D_80078CE0[i].name, rec->name, rec->nameLen);
        D_80078CE0[i].name[rec->nameLen] = '\0';
        p += 8 + rec->nameLen + rec->nameLen % 2;
        if (D_80075FF8 > 1) {
            printf(D_80069BEC, D_80078CE0[i].lba.addr, D_80078CE0[i].number,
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
