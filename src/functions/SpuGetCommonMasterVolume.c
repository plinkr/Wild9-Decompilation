// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_gcmv.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

void SpuGetCommonMasterVolume(s16* mvol_left, s16* mvol_right) {
    u16 var_a2;
    u16 var_v1;

    var_v1 = D_80075E68->rxx.main_vol.left;
    var_a2 = D_80075E68->rxx.main_vol.right;

    if (var_v1 & 0x8000) {
        var_v1 &= 0xFFF;
    }

    if (var_a2 & 0x8000) {
        var_a2 &= 0xFFF;
    }

    {
        u32 x = 0x8000;
        u32 y = var_v1;

        if (y >= 0x4000) {
            *mvol_left = y - x;
        } else {
            *mvol_left = var_v1;
        }
    }

    {
        u32 x = 0x8000;
        u32 y = var_a2;

        if (y >= 0x4000) {
            *mvol_right = y - x;
        } else {
            *mvol_right = var_a2;
        }
    }
}
