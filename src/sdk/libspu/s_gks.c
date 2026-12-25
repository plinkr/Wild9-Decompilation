// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_GKS.OBJ.
// Ported from psy-q-decomp src/spu/s_gks.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 SpuGetKeyStatus(u32 voice_bit) {
    s32 voice = -1;
    s32 i;
    u16 volume;

    for (i = 0; i < 24; i++) {
        if (voice_bit & (1 << i)) {
            voice = i;
            break;
        }
    }

    if (voice == -1) {
        return -1;
    }

    volume = _spu_RXX->raw[voice * 8 + 6];
    if (_spu_keystat & (1 << voice)) {
        if (volume != 0) {
            return SPU_ON;
        } else {
            return SPU_ON_ENV_OFF;
        }
    } else {
        if (volume != 0) {
            return SPU_OFF_ENV_ON;
        } else {
            return SPU_OFF;
        }
    }
}
