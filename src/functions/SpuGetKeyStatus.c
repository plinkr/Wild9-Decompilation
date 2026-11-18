// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_gks.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

s32 SpuGetKeyStatus(u32 voice_bit) {
    s32 var_a1;
    s32 var_v1;
    u16 temp_a0;

    var_a1 = -1;
    for (var_v1 = 0; var_v1 < 24; var_v1++) {
        if (voice_bit & (1 << var_v1)) {
            var_a1 = var_v1;
            break;
        }
    }

    if (var_a1 == -1) {
        return -1;
    }

    temp_a0 = D_80075E68->raw[var_a1 * 8 + 6];
    if (D_80075DF4 & (1 << var_a1)) {
        if (temp_a0 != 0) {
            return 1;
        } else {
            return 3;
        }
    } else {
        if (temp_a0 != 0) {
            return 2;
        } else {
            return 0;
        }
    }
}
