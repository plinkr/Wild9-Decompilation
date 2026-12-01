// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

// The four volumes sit behind register indexes 2 and 3 (selected through
// 0x1F801800); bit 5 of the last write applies them.
s32 CD_vol(CdlATV* vol) {
    *D_800762B4 = 2;
    *D_800762BC = vol->val0;
    *D_800762C0 = vol->val1;
    *D_800762B4 = 3;
    *D_800762B8 = vol->val2;
    *D_800762BC = vol->val3;
    *D_800762C0 = 0x20;
    return 0;
}
