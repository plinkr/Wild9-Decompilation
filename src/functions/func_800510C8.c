// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"

// Starts the trail of func_80051194 at `from`, pointing toward `to`.
void func_800510C8(func_80051194_Obj* obj, s32* from, s32* to) {
    s32 i;

    obj->pos[0] = from[0] >> 12;
    obj->pos[1] = from[1] >> 12;
    obj->pos[2] = from[2] >> 12;
    obj->pts[0].vx = 0;
    obj->pts[0].vy = 0;
    obj->pts[0].vz = 0;
    obj->pts[16].vx = (to[0] - from[0]) >> 12;
    obj->pts[16].vy = (to[1] - from[1]) >> 12;
    obj->pts[16].vz = (to[2] - from[2]) >> 12;
    func_800509E8(obj->pts, 500, 0, 16);
    for (i = 0; i < 17; i++) {
        obj->vel[i].vx = 0;
        obj->vel[i].vy = 0;
        obj->vel[i].vz = 0;
    }
    obj->timer = 0;
}
