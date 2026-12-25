// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_GCMV.OBJ.
// Ported from psy-q-decomp src/spu/s_gcmv.c and libspu_40.h (CALC_VOL) (MIT,
// (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

// The register holds 15 bits: from 0x4000 on the volume is negative.
#define CALC_VOL(dst, val)                                                     \
    {                                                                          \
        u32 x = 0x8000;                                                        \
        u32 y = val;                                                           \
                                                                               \
        if (y >= 0x4000) {                                                     \
            dst = y - x;                                                       \
        } else {                                                               \
            dst = val;                                                         \
        }                                                                      \
    }

void SpuGetCommonMasterVolume(s16* mvol_left, s16* mvol_right) {
    u16 left = _spu_RXX->rxx.main_vol.left;
    u16 right = _spu_RXX->rxx.main_vol.right;

    // Bit 15 set is a sweep, whose mode is in bits 12 to 14.
    if (left & 0x8000) {
        left &= 0xFFF;
    }
    if (right & 0x8000) {
        right &= 0xFFF;
    }

    CALC_VOL(*mvol_left, left);
    CALC_VOL(*mvol_right, right);
}
