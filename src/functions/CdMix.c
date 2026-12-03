// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

s32 CdMix(CdlATV* vol) {
    CD_vol(vol);
    return 1;
}
