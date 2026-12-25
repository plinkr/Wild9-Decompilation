// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SVV.OBJ.
// Ported from psy-q-decomp src/spu/s_svv.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetVoiceVolume(s32 vNum, s16 volL, s16 volR) {
    volL &= 0x7FFF;
    volR &= 0x7FFF;
    _spu_RXX->raw[vNum * 8 + 0] = volL;
    _spu_RXX->raw[vNum * 8 + 1] = volR;
    spu_short_delay();
}
