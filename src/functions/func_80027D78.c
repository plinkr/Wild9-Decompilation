// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "camera.h"

// Distance from `a` to `b` in the xz plane (ApproxDist2d), negated when `b`
// lies on the negative side of the direction `angle`.
s32 func_80027D78(s32* a, s32* b, s32 angle) {
    s32 dx = b[0] - a[0];
    s32 dz = b[2] - a[2];
    s32 dist = ApproxDist2d(dx, dz);
    s32 sc = D_8006FE08[-angle & 0xFFF];

    dx >>= 12;
    dz >>= 12;
    if (dx * (sc >> 20) - dz * ((sc << 16) >> 20) < 0) {
        dist = -dist;
    }
    return dist;
}
