// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/sr_gaks.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 SpuRGetAllKeysStatus(s32 min, s32 max, char* status) {
    s32 voice;
    u16 volume;

    if (min < 0) {
        min = 0;
    }
    if (min >= 24) {
        return -3;
    }
    if (max >= 24) {
        max = 24 - 1;
    }
    if (max < 0) {
        return -3;
    }
    if (max < min) {
        return -3;
    }
    max++;
    for (voice = min; voice < max; voice++) {
        volume = D_80075E68->raw[(8 * voice) + 6];
        if (D_80075DF4 & (1 << voice)) {
            if (volume != 0) {
                status[voice] = 1;
            } else {
                status[voice] = 3;
            }
        } else if (volume != 0) {
            status[voice] = 2;
        } else {
            status[voice] = 0;
        }
    }
    return 0;
}
