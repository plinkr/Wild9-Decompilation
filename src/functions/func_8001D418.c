// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void func_8001D418(void) {
    CdlATV vol;
    s32 value;

    vol.val0 = 0xFF;
    vol.val1 = 0;
    vol.val2 = 0xFF;
    vol.val3 = 0;
    CdMix(&vol);
    SpuSetCommonCDMix(1);
    value = (D_8007B350.vars.unk14 * 0x266600) >> 16;
    SpuSetCommonCDVolume(value, value);
}
