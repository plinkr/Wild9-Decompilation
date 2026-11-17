// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

s32 func_8005515C(void) {
    SetRCnt(0xF2000001, 0xFFFF, 0x2000);
    StartRCnt(0xF2000001);
    return 0;
}
