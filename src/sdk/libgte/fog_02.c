// SPDX-License-Identifier: AGPL-3.0-or-later
// LIBGTE FOG_02.OBJ.
// Ported from xenogears src/main/psyq/libgte/fog_02.c (GPL-3.0-or-later,
// the xenogears contributors), derived from Sony's PsyQ libraries.

#include "types.h"
#include "functions.h"

/**
 * Sets the GTE depth cueing coefficients for fog from `a` to `b` at
 * projection distance `h`. Leaves them as they are when `b` is less than 100
 * past `a`.
 */
void SetFogNearFar(s32 a, s32 b, s32 h) {
    s32 dqa;
    s32 dqb;
    s32 d = b - a;

    if (d >= 100) {
        dqa = ((-a * b / d) << 8) / h;
        dqb = ((b << 12) / d) << 12;
        //! @bug DQA is clamped but DQB is not adjusted to it, so the fog starts
        //! and ends nearer than asked: 15000 to 24576 at 261 gives about 13000
        //! to 21300.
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
