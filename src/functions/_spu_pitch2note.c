// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from psy-q-decomp src/spu/s_n2p.c
// (MIT, (c) 2024 the psy-q-decomp contributors), derived from Sony's PsyQ
// libraries.

#include "types.h"
#include "functions.h"

s32 _spu_pitch2note(u16 arg0, u16 arg1, u16 arg2) {
    s32 lsb;
    s32 i;
    u16 inv;
    s32 octave;
    u32 mask;
    u32 t0;
    u32 val1, val2;
    u32 step;
    s32 j;
    u32 base;
    u32 acc, acc_step;
    s32 val;
    s32 s, f;
    s32 note, fine;

    inv = ~arg2;
    lsb = 0;
    i = 15;
    while (i >= 0) {
        if (!((inv >> i) & 1)) {
            lsb = i;
            break;
        }
        i--;
    }

    octave = lsb - 12;
    mask = 1 << lsb;
    t0 = 0x1000;
    for (i = 0; i < 48; i++) {
        val1 = mask * t0;
        t0 *= 0x103B;
        t0 >>= 12;
        val2 = mask * t0;
        j = 0;
        base = i << 5;
        acc = 0;
        step = (val2 - val1) >> 5;
        acc_step = step;
        for (; j < 32; j++) {
            u32 p0 = val1 + acc;
            u32 p1 = val1 + acc_step;
            p0 >>= 12;
            p1 >>= 12;
            if (arg2 >= p0 && arg2 < p1) {
                val = base + j;
                goto epilogue;
            }
            acc_step += step;
            acc += step;
        }
    }
    val = 0x600;

epilogue:
    s = val / 128;
    f = val % 128;
    note = arg0 + s + octave * 12;
    fine = arg1 + f;
    return (note << 8) | fine;
}
