// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from eternal-silver-sssc-decomp
// decomp/SLUS_006.28/src/libcd_iso9660.c (MIT, (c) 2026 Bash Alarmist),
// derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
CdlFILE* CdSearchFile(CdlFILE* fp, char* name) {
    s8 buf[32];
    s32 dir;
    s32 i;
    s8* namePtr;
    s8* bufPtr;

    if (D_80076308 != D_80076004) {
        if (func_800628E0() == 0) {
            return 0;
        }
        D_80076308 = D_80076004;
    }
    if (((s8*)name)[0] != '\\') {
        return 0;
    }
    buf[0] = 0;
    dir = 1;
    namePtr = (s8*)name;
    for (i = 0; i < 8; i++) {
        bufPtr = buf;
        while (*namePtr != '\\') {
            if (*namePtr == 0) {
                goto out;
            }
            *bufPtr++ = *namePtr++;
        }
        if (*namePtr == 0) {
            goto out;
        }
        namePtr++;
        *bufPtr = 0;
        dir = func_80062BA4(dir, (char*)buf);
        if (dir == -1) {
            buf[0] = 0;
            break;
        }
    }
out:
    if (i >= 8) {
        if (D_80075FF8 > 0) {
            printf(D_80069AB8, name, i);
        }
        return 0;
    }
    if (buf[0] == 0) {
        if (D_80075FF8 > 0) {
            printf(D_80069AD4, name);
        }
        return 0;
    }
    *bufPtr = 0;
    if (func_80062C48(dir) == 0) {
        if (D_80075FF8 > 0) {
            printf(D_80069AEC);
        }
        return 0;
    }
    if (D_80075FF8 > 1) {
        printf(D_80069B08, buf);
    }
    for (i = 0; i < 64; i++) {
        if ((s8)D_800786E0[i].name[0] == 0) {
            break;
        }
        if (func_800628C0(D_800786E0[i].name, (char*)buf)) {
            if (D_80075FF8 > 1) {
                printf(D_80069B28, buf);
            }
            *fp = D_800786E0[i];
            return &D_800786E0[i];
        }
    }
    if (D_80075FF8 > 0) {
        printf(D_80069B34, buf);
    }
    return 0;
}
