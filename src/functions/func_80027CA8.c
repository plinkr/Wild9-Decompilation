// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"

// Approximate length of `v`: sorts the absolute components so that z is the
// largest and x the smallest, then returns z + 5/16 y + 1/4 x.
s32 func_80027CA8(VECTOR* v) {
    s32 x;
    s32 y;
    s32 z;
    s32 t;

    x = v->vx;
    if (x < 0) {
        x = -x;
    }
    y = v->vy;
    if (y < 0) {
        y = -y;
    }
    z = v->vz;
    if (z < 0) {
        z = -z;
    }
    if (z < y) {
        if (x < z) {
            t = z;
            z = y;
            y = t;
        } else if (y < x) {
            t = z;
            z = x;
            x = t;
        } else {
            t = z;
            z = y;
            y = x;
            x = t;
        }
    } else if (z < x) {
        t = z;
        z = x;
        x = y;
        y = t;
    } else if (y < x) {
        t = y;
        y = x;
        x = t;
    }
    return z + ((y * 5) >> 4) + (x >> 2);
}
