// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "camera.h"

// Like SignedDist2d, from the state's position to `pos` along its angle.
s32 func_8002AA9C(PathState* state, s32* pos) {
    s32 dx = pos[0] - state->x;
    s32 dz = pos[2] - state->z;
    s32 dist = ApproxDist2d(dx, dz);
    s32 sc = D_8006FE08[state->angle & 0xFFF];

    dx >>= 12;
    dz >>= 12;
    if (dx * -(sc >> 16) + dz * -(s16)sc < 0) {
        dist = -dist;
    }
    return dist;
}
