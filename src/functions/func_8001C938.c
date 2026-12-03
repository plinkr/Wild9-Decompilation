// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// CD file reader: finds `name` (an ISO 9660 name ending in ";1"), narrows it
// to the range D_800778F4..D_80077B78 when one is set, points D_80077B80 at
// `buf` or a new allocation and starts reading it through func_8001C57C.
u8* func_8001C938(u8* name, u8* buf, s32 size) {
    u32 mode;
    s32 status;
    s32 i;

    if (D_80077894 & 8) {
        return NULL;
    }
    for (i = 0; i < 0x40 && name[i] != 0; i++) {
        D_8007C278[i] = name[i];
    }
    D_8007C278[i] = 0;
    D_80077ADC = 8;
    D_80077BB4 = 0;
    D_80077894 = 0x18;
    goto setmode;
retry:
    if (func_8001C714() < 0) {
        return NULL;
    }
setmode:
    mode = 0xA0;
    if (CdControl(0xE, (u8*)&mode, NULL) != 1) {
        goto retry;
    }
    while (1) {
        status = CdSync(1, NULL);
        if (status == 2) {
            break;
        }
        if (status == 5) {
            goto retry;
        }
    }
    if (CdSearchFile(&D_8007B1A0, D_8007C278) == NULL) {
        goto retry;
    }
    while (1) {
        status = CdSync(1, NULL);
        if (status == 2) {
            break;
        }
        if (status == 5) {
            goto retry;
        }
    }
    if (D_80077B78 != -1) {
        // Sony declares the size u_long; the ROM compares it signed (slt).
        if ((s32)D_8007B1A0.size < D_80077B78) {
            goto fail;
        }
        D_8007B1A0.size = D_80077B78 - D_800778F4;
        CdIntToPos(CdPosToInt(&D_8007B1A0.pos) + ((D_800778F4 + 0x7FF) >> 11),
                   &D_8007B1A0.pos);
    }
    D_80077B80 = buf;
    D_800777DC = D_8007B1A0.size;
    if (D_80077B80 != NULL) {
        if (size < D_800777DC) {
        fail:
            D_80077894 = 0;
            D_80077B80 = NULL;
            return NULL;
        }
    }
    if (buf == NULL) {
        D_80077B80 = func_8001E7BC((D_800777DC + 0x7FF) & ~0x7FF);
        if (D_80077B80 == NULL) {
            D_80077894 = 0;
            return NULL;
        }
    }
    CdReadyCallback(func_8001C57C);
    if (func_8001C7EC() < 0) {
        if (buf == NULL) {
            func_8001EA44(D_80077B80);
        }
        D_80077894 = 0;
        D_80077B80 = NULL;
    }
    return D_80077B80;
}
