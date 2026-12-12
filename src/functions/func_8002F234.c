// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "camera.h"
#include "collision_box.h"

// Adds two boxes (CollisionBoxAdd) at `ent`'s position from the points
// func_8002EF38 computed: one around the middle of points 6 and 9, one
// around the middle of points 0, 3, 6 and 9 with half the size.
void func_8002F234(Entity* ent, EntityData* data, func_8002EF38_Point* points) {
    KxpsBox arg;
    s32 x;
    s32 z;
    s32 size;

    arg.type = 2;
    arg.unk1 = 100;
    arg.centerX.half = x = (points[6].v.vx + points[9].v.vx) >> 1;
    arg.centerY.half = (points[6].v.vy + points[9].v.vy) >> 1;
    arg.centerZ.half = z = (points[6].v.vz + points[9].v.vz) >> 1;
    size = ApproxDist2d(points[6].v.vx - x, points[6].v.vz - z);
    arg.halfY = 0x400;
    arg.halfX = arg.halfZ = size;
    CollisionBoxAdd(data, ent->matrix.t, &arg);
    arg.centerX.half = ((points[6].v.vx + points[9].v.vx) +
                        (points[0].v.vx + points[3].v.vx)) >>
                       2;
    arg.centerZ.half = ((points[6].v.vz + points[9].v.vz) +
                        (points[0].v.vz + points[3].v.vz)) >>
                       2;
    arg.centerY.half = (points[6].v.vy + points[0].v.vy) >> 1;
    arg.halfY = 0x200;
    arg.halfX = arg.halfZ = size - (size >> 1);
    CollisionBoxAdd(data, ent->matrix.t, &arg);
}
