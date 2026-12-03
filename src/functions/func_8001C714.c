// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

s32 func_8001C714(void) {
    u32 mode;
    s32 status;

    D_80077894 = 0x18;
retry:
    if (--D_80077ADC <= 0) {
        func_8001C694();
        return -1;
    }
    CdInit();
    while (1) {
        status = CdSync(1, NULL);
        if (status == 2) {
            break;
        }
        if (status == 5) {
            goto retry;
        }
    }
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
    CdReadyCallback(func_8001C57C);
    return 0;
}
