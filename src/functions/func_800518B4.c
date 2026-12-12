// SPDX-License-Identifier: AGPL-3.0-or-later

#include "functions.h"
#include "collision_box.h"

void func_800518B4(func_80051194_Obj* obj, EntityData* data) {
    KxpsBox arg;
    s32 pos[3];
    SVECTOR* pt;
    s32 i;

    pos[0] = obj->pos[0] << 12;
    pos[1] = obj->pos[1] << 12;
    pos[2] = obj->pos[2] << 12;
    arg.type = 1;
    arg.unk1 = 100;
    arg.halfX = 0xC0;
    arg.halfY = 0xC0;
    arg.halfZ = 0xC0;
    pt = obj->pts;
    for (i = 0; i < 17; i++) {
        arg.centerX.half = pt->vx;
        arg.centerY.half = pt->vy;
        arg.centerZ.half = pt->vz;
        pt++;
        CollisionBoxAdd(data, pos, &arg);
    }
}
