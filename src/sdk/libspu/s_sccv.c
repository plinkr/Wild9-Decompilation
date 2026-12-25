// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SCCV.OBJ.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetCommonCDVolume(s16 left, s16 right) {
    _spu_RXX->rxx.cd_vol.left = left;
    _spu_RXX->rxx.cd_vol.right = right;
}
