// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_SVSA.OBJ.
// Ported from psy-q-decomp src/spu/s_svsa.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

void SpuSetVoiceStartAddr(s32 vNum, u32 startAddr) {
    _spu_FsetRXXa(vNum * 8 + 3, startAddr);
    spu_short_delay();
}
