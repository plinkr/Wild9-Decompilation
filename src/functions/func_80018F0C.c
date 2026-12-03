// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"

s32 func_80018F0C(func_80018F0C_Obj* obj, s32* pos) {
    s32 vec[2][3];
    s32 dot;
    s32 dist;

    vec[0][0] = pos[0] - (obj->unk20 >> 12);
    vec[0][2] = pos[2] - (obj->unk28 >> 12);
    vec[1][0] = -(D_8006FE08[obj->unk34 & 0xFFF] >> 16);
    vec[1][2] = -(s16)D_8006FE08[obj->unk34 & 0xFFF];
    dot = vec[0][0] * vec[1][0] + vec[0][2] * vec[1][2];
    dist = func_80022870(vec[0][0], vec[0][2]);
    if (dot < 0) {
        dist = -dist;
    }
    return dist;
}
