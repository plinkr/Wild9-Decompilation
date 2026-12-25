// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SCMV.OBJ.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetCommonMasterVolume(s16 left, s16 right) {
    _spu_RXX->rxx.main_vol.left = left & 0x7FFF;
    _spu_RXX->rxx.main_vol.right = right & 0x7FFF;
}
