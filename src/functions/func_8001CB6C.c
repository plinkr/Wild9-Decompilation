// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 func_8001CB6C(void) {
    s32 temp_s0;

    temp_s0 = D_800777DC;
    if ((D_80077528 == -1) || !(D_80077894 & 8)) {
        return -1;
    }
    while (PCclose(D_80077528) < 0) {
    }
    D_80077528 = -1;
    D_80077894 = 0;
    return temp_s0;
}
