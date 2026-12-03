// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8001C7EC(void) {
    CdlLOC loc;
    s32 status;

    D_80077894 &= ~6;
    goto read;
retry:
    if (func_8001C714() < 0) {
        return -1;
    }
read:
    CdIntToPos(
        CdPosToInt(&D_8007B1A0.pos) + ((D_80077BB4 + 0x7FF) >> 11), &loc);
    if (CdControl(0x1B, (u8*)&loc, NULL) != 1) {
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
    return 0;
}
