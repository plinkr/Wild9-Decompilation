// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8001D418(void) {
    u8 buf[4];
    s32 value;

    buf[0] = 0xFF;
    buf[1] = 0;
    buf[2] = 0xFF;
    buf[3] = 0;
    CdMix(buf);
    SpuSetCommonCDMix(1);
    value = (D_8007B350.unk0[5] * 0x266600) >> 16;
    SpuSetCommonCDVolume(value, value);
}
