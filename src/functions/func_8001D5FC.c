// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// CD music, once per frame: reads the drive's report (track and time into
// D_8007752C, D_80077530, D_80077534, end of track detection), recovers
// from errors and starts track D_80077A14 when it changed.
void func_8001D5FC(void) {
    u8 mode[4];
    u8 result[8];
    s32 status;

    if (D_8007752C == -1 || (D_80077894 & 8)) {
        func_8001D344();
        return;
    }
    if (D_8007752C == 0) {
        func_8001D4DC(D_80077A14);
        return;
    }
    status = CdReady(1, result);
    if (status == 1) {
        D_80077538 |= 1;
        if (result[0] & 0x80) {
            func_8001D388();
        }
        if (!(result[4] & 0x80)) {
            D_80077538 |= 4;
            D_8007752C = (result[1] >> 4) * 10 + (result[1] & 0xF);
            D_80077530 = result[3];
            D_80077534 = result[4];
            if (D_80077530 >= D_8007BF68[D_80077A14 + 1].minute &&
                D_80077534 >= D_8007BF68[D_80077A14 + 1].second) {
                D_8007752C = 0;
            }
        }
    } else if (status == 5) {
        if (result[0] & 0x10) {
            func_8001D344();
            D_80077538 |= 2;
        }
        return;
    }
    if ((D_80077538 & 2) && CdControl(1, NULL, result) != 0 &&
        !(result[0] & 0x10)) {
        D_80077538 &= ~0x10;
        func_8001D344();
        D_8007752C = 0;
        func_8001D4DC(D_80077A14);
        D_80077538 &= ~2;
        return;
    }
    if (D_8007752C != D_80077A14 && !(D_80077538 & 2)) {
        D_80077538 &= ~0x10;
        func_8001D344();
        mode[0] = 5;
        D_80077538 |= 8;
        CdControl(0xE, mode, NULL);
        CdControl(3, (u8*)&D_8007BF68[D_80077A14], NULL);
        D_8007752C = D_80077A14;
    }
}
