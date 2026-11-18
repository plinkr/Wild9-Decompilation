// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuGetCommonCDVolume(s16* left, s16* right) {
    *left = D_80075E68->rxx.cd_vol.left;
    *right = D_80075E68->rxx.cd_vol.right;
}
