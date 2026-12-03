// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

// Like func_80027D78, from the state's position (unk20, unk28) along its
// angle unk34.
s32 func_8002AA9C(func_80019718_State* state, s32* pos) {
    s32 dx = pos[0] - state->unk20;
    s32 dz = pos[2] - state->unk28;
    s32 dist = func_80022870(dx, dz);
    s32 sc = D_8006FE08[state->unk34 & 0xFFF];

    dx >>= 12;
    dz >>= 12;
    if (dx * -(sc >> 16) + dz * -(s16)sc < 0) {
        dist = -dist;
    }
    return dist;
}
