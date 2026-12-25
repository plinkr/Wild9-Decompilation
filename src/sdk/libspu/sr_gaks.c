// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU SR_GAKS.OBJ.
// Ported from psy-q-decomp src/spu/sr_gaks.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// Inlined into SpuGetAllKeysStatus.
inline s32 SpuRGetAllKeysStatus(s32 min, s32 max, char* status) {
    s32 voice;
    u16 volume;

    if (min < 0) {
        min = 0;
    }
    if (min >= 24) {
        return SPU_INVALID_ARGS;
    }
    if (max >= 24) {
        max = 23;
    }
    // One test with || is an instruction shorter here.
    if (max < 0) {
        return SPU_INVALID_ARGS;
    }
    if (max < min) {
        return SPU_INVALID_ARGS;
    }
    max++;
    for (voice = min; voice < max; voice++) {
        volume = _spu_RXX->raw[(8 * voice) + 6];
        if (_spu_keystat & (1 << voice)) {
            if (volume != 0) {
                status[voice] = SPU_ON;
            } else {
                status[voice] = SPU_ON_ENV_OFF;
            }
        } else if (volume != 0) {
            status[voice] = SPU_OFF_ENV_ON;
        } else {
            status[voice] = SPU_OFF;
        }
    }
    return 0;
}

void SpuGetAllKeysStatus(char* status) { SpuRGetAllKeysStatus(0, 24, status); }
