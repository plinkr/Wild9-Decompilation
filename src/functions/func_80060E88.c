// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/cd/bios.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "psyq/libcd_bios.h"

// BIOS.OBJ's getintr: reads and acknowledges one CD interrupt, stores the
// sync and ready states and their results, and returns which of them changed.
s32 func_80060E88(void) {
    volatile u8 nReg;
    volatile u8 buf[8];
    s32 i;
    s32 j;
    s32 bHasError;

    *D_800762B4 = 1;

    nReg = *D_800762C0 & 7;

    if (nReg == 0) {
        return 0;
    }

    bHasError = 0;

    while (nReg != (*D_800762C0 & 7)) {
        nReg = *D_800762C0 & 7;
    }

    for (i = 0; i < 8; i++) {
        if ((*D_800762B4 & 0x20) == 0) {
            break;
        }
        buf[i] = *D_800762B8;
    }
    for (j = i; j < 8; j++) {
        buf[j] = 0;
    }

    *D_800762B4 = 1;
    *D_800762C0 = 7;
    *D_800762BC = 7;
    if (nReg != 3 || D_800760B4[2][D_8007600D]) {
        // BIOS.OBJ reads the drive status as a word; SYS.OBJ as a byte.
        if (!(*(s32*)&D_80075FFC & CdlStatShellOpen) &&
            (buf[0] & CdlStatShellOpen)) {
            D_80076004++;
        }
        *(s32*)&D_80075FFC = buf[0];
        D_80076000 = buf[1];
        bHasError = *(s32*)&D_80075FFC & (CdlStatError | CdlStatSeekError |
                                          CdlStatIdError | CdlStatShellOpen);
    }
    if (nReg == 5) {
        if (D_80075FF8 > 0) {
            printf(D_800699D0);
        }
        if (D_80075FF8 > 0) {
            printf(D_800699DC, D_80076014[D_8007600D], *(s32*)&D_80075FFC,
                   D_80076000);
        }
    }
    switch (nReg) {
    case 3:
        if (bHasError) {
            D_800762CC[0] = CdlDiskError;
            cd_memcpy(D_800786B0, buf, 8);
            return 2;
        }
        if (D_800760B4[0][D_8007600D]) {
            D_800762CC[0] = CdlAcknowledge;
            cd_memcpy(D_800786B0, buf, 8);
            return 1;
        }
        D_800762CC[0] = CdlComplete;
        cd_memcpy(D_800786B0, buf, 8);
        return 2;
    case 2:
        D_800762CC[0] = bHasError ? CdlDiskError : CdlComplete;
        cd_memcpy(D_800786B0, buf, 8);
        return 2;
    case 1:
        if (bHasError && i == 1) {
            bHasError = 0;
        }
        D_800762CC[1] = bHasError ? CdlDiskError : CdlDataReady;
        cd_memcpy(D_800786B8, buf, 8);
        *D_800762B4 = 0;
        *D_800762C0 = 0;
        return 4;
    case 4:
        D_800762CC[1] = D_800762CC[2] = CdlDataEnd;
        cd_memcpy(D_800786C0, buf, 8);
        cd_memcpy(D_800786B8, buf, 8);
        return 4;
    case 5:
        D_800762CC[0] = D_800762CC[1] = CdlDiskError;
        cd_memcpy(D_800786B0, buf, 8);
        cd_memcpy(D_800786B8, buf, 8);
        return 6;
    default:
        puts(D_800699F8);
        printf(D_80069A0C, nReg);
        return 0;
    }
}
