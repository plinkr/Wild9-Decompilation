// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBSPU S_N2P.OBJ.
// Ported from psy-q-decomp src/spu/s_n2p.c (MIT, (c) 2024 the psy-q-decomp
// contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

// Raises `base` by `fine` steps of 1/1536 octave: 0x103B is 2^(1/48), a quarter
// of a semitone (32 steps), in 4.12 fixed point, and between two of its powers
// it interpolates. Inlined into _spu_note2pitch.
inline u32 _spu_2pitch(s32 base, u32 fine) {
    u32 next;
    s32 cur;
    s32 count;
    u32 ratio;
    u32 rest;
    s32 i;

    cur = base << 12;
    ratio = 0x103B;
    count = fine / 32;
    rest = fine % 32;
    next = base * ratio;
    for (i = 0; i < count; i++) {
        cur = base * ratio;
        ratio *= 0x103B;
        ratio >>= 12;
        next = base * ratio;
    }
    return (cur + (((next - cur) >> 5) * rest)) >> 12;
}

//! @bug Four octaves or more above the centre note `base` overflows its 16
//! bits and the pitch is 0, not the maximum.
u16 _spu_note2pitch(u16 cen_note, u16 cen_fine, u16 note, u16 fine) {
    s32 diff;
    s32 octave;
    s32 dist;
    u16 base;
    s32 rest;
    u32 pitch;
    s32 from;
    s32 to;

    from = (cen_note << 7) + cen_fine;
    to = (note << 7) + fine;
    diff = to - from;
    // ABS, the built-in, gives other code here.
    dist = diff < 0 ? -diff : diff;

    octave = dist / 1536;
    rest = dist % 1536;

    if (diff >= 0) {
        base = 0x1000 << octave;
    } else {
        if (rest != 0) {
            octave += 1;
            rest = 1536 - rest;
        }
        base = 0x1000 >> octave;
    }

    pitch = _spu_2pitch(base, ABS(rest));

    if (pitch >= 0x4000) {
        pitch = 0x3FFF;
    }

    return pitch;
}

//! @bug A fine part of 128 or more is not carried into the note.
s32 _spu_pitch2note(u16 cen_note, u16 cen_fine, u16 pitch) {
    s32 msb;
    s32 i;
    u16 inv;
    s32 octave;
    u32 mask;
    u32 ratio;
    u32 val1, val2;
    u32 step;
    s32 j;
    u32 base;
    u32 acc, accStep;
    s32 val;
    s32 semitones, rest;
    s32 note, fine;

    inv = ~pitch;
    msb = 0;
    i = 15;
    while (i >= 0) {
        if (!((inv >> i) & 1)) {
            msb = i;
            break;
        }
        i--;
    }

    octave = msb - 12;
    mask = 1 << msb;
    ratio = 0x1000;
    for (i = 0; i < 48; i++) {
        val1 = mask * ratio;
        ratio *= 0x103B;
        ratio >>= 12;
        val2 = mask * ratio;
        j = 0;
        base = i << 5;
        acc = 0;
        step = (val2 - val1) >> 5;
        accStep = step;
        for (; j < 32; j++) {
            u32 p0 = val1 + acc;
            u32 p1 = val1 + accStep;
            p0 >>= 12;
            p1 >>= 12;
            if ((pitch >= p0) && (pitch < p1)) {
                val = base + j;
                goto found;
            }
            accStep += step;
            acc += step;
        }
    }
    val = 1536;

found:
    semitones = val / 128;
    rest = val % 128;
    note = cen_note + semitones + octave * 12;
    fine = cen_fine + rest;
    return (note << 8) | fine;
}
