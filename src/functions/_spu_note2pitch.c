// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_n2p.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "psyq/libspu_n2p.h"

u16 _spu_note2pitch(u16 arg0, u16 arg1, u16 arg2, u16 arg3) {
    s32 temp_a2;
    s32 var_a0;
    s32 var_a1;
    u16 var_v0_2;
    s32 var_v1;
    u32 var_v0;
    s32 _arg0;
    s32 _arg2;

    _arg0 = (arg0 << 7) + arg1;
    _arg2 = (arg2 << 7) + arg3;
    temp_a2 = _arg2 - _arg0;
    var_a1 = (temp_a2 < 0 ? -temp_a2 : temp_a2);

    var_a0 = var_a1 / 1536;
    var_v1 = var_a1 % 1536;

    if (temp_a2 >= 0) {
        var_v0_2 = 0x1000 << var_a0;
    } else {
        if (var_v1 != 0) {
            var_a0 += 1;
            var_v1 = 0x600 - var_v1;
        }
        var_v0_2 = 0x1000 >> var_a0;
    }

    var_v0 = spu_2pitch(var_v0_2, var_v1 < 0 ? -var_v1 : var_v1);

    if (var_v0 >= 0x4000) {
        var_v0 = 0x3FFF;
    }

    return var_v0;
}
