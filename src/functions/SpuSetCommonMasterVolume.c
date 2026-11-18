// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void SpuSetCommonMasterVolume(s32 left, s32 right) {
    D_80075E68->rxx.main_vol.left = left & 0x7FFF;
    D_80075E68->rxx.main_vol.right = right & 0x7FFF;
}
