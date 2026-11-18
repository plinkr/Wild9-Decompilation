// SPDX-License-Identifier: AGPL-3.0-or-later
// Ported from xenogears src/main/psyq/libgte/fog_02.c (GPL-3.0-or-later,
// the xenogears contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

/**
 * Sets the GTE depth cueing coefficients for fog from `a` to `b` at
 * projection distance `h`; ignores ranges shorter than 100.
 */
void SetFogNearFar(s32 a, s32 b, s32 h) {
    s32 dqa;
    s32 dqb;
    s32 d;

    d = b - a;
    if (d >= 100) {
        dqa = ((-a * b / d) << 8) / h;
        dqb = ((b << 12) / d) << 12;
        if (dqa < -0x8000) {
            dqa = -0x8000;
        }
        if (dqa > 0x7FFF) {
            dqa = 0x7FFF;
        }
        SetDQA(dqa);
        SetDQB(dqb);
    }
}
