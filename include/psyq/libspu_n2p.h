// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_n2p.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#ifndef WILD9_PSYQ_LIBSPU_N2P_H
#define WILD9_PSYQ_LIBSPU_N2P_H

#include "types.h"

// S_N2P.OBJ's pitch scaling, inlined into _spu_note2pitch: `base` raised by
// `fine` 1/1536 octave steps of 2^(1/12) in 4.12 fixed point.
static inline u32 spu_2pitch(s32 base, u32 fine) {
    u32 sp8;
    s32 var_t0;
    s32 temp_a3;
    u32 var_v1;
    u32 _fine;
    s32 i;

    var_t0 = base << 0xC;
    var_v1 = 0x103B;
    temp_a3 = fine / 32;
    _fine = fine % 32;
    sp8 = base * var_v1;
    for (i = 0; i < temp_a3; i++) {
        var_t0 = base * var_v1;
        var_v1 *= 0x103B;
        var_v1 >>= 0xC;
        sp8 = base * var_v1;
    }
    return (var_t0 + (((sp8 - var_t0) >> 5) * _fine)) >> 0xC;
}

#endif
