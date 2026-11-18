// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "globals.h"

void SpuSetCommonCDVolume(s16 left, s16 right) {
    D_80075E68->rxx.cd_vol.left = left;
    D_80075E68->rxx.cd_vol.right = right;
}
