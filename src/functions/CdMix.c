// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

s32 CdMix(void* arg0) {
    CD_vol(arg0);
    return 1;
}
