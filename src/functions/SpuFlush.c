// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_f.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"
#include "globals.h"

u32 SpuFlush(u32 ev) {
    s32 i;
    u32 var_a2;
    u32 var_a1;

    var_a2 = 0;
    var_a1 = ev;

    if (((var_a1 == 0) || (var_a1 & 2)) && (D_80075E20 & 2)) {
        D_80075E20 &= ~2;
        var_a2 = 2;
        D_80075E68->rxx.chan_fm[0] = D_8007C8A8[4];
        D_80075E68->rxx.chan_fm[1] = D_8007C8A8[5];
    }

    if (((var_a1 == 0) || (ev & 4)) && (D_80075E20 & 4)) {
        D_80075E20 &= ~4;
        var_a2 |= 4;
        D_80075E68->rxx.noise_mode[0] = D_8007C8A8[6];
        D_80075E68->rxx.noise_mode[1] = D_8007C8A8[7];
    }

    if (((var_a1 == 0) || (ev & 8)) && (D_80075E20 & 8)) {
        D_80075E20 &= ~8;
        var_a2 |= 8;
        D_80075E68->rxx.rev_mode[0] = D_8007C8A8[8];
        D_80075E68->rxx.rev_mode[1] = D_8007C8A8[9];
    }

    if (((var_a1 == 0) || (ev & 1)) && (D_80075E20 & 1)) {
        D_80075E20 &= ~1;
        D_80075E68->rxx.key_on[0] = D_8007C8A8[0];
        D_80075E68->rxx.key_on[1] = D_8007C8A8[1];
        D_80075E68->rxx.key_off[0] = D_8007C8A8[2];
        D_80075E68->rxx.key_off[1] = D_8007C8A8[3];

        for (i = 0; i < 4; i++) {
            D_8007C8A8[i] = 0;
        }

        var_a2 |= 1;

        if (D_80075E54 & 1) {
            D_80075DF4 = D_80075E1C;
        }
    }

    return var_a2;
}
