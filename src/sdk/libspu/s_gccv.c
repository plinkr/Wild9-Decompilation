// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_GCCV.OBJ.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuGetCommonCDVolume(s16* left, s16* right) {
    *left = _spu_RXX->rxx.cd_vol.left;
    *right = _spu_RXX->rxx.cd_vol.right;
}
