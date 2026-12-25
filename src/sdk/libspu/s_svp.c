// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SVP.OBJ.
// Ported from psy-q-decomp src/spu/s_svp.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuSetVoicePitch(s32 vNum, u16 pitch) {
    _spu_RXX->raw[vNum * 8 + 2] = pitch;
    spu_short_delay();
}
