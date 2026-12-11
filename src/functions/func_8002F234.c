// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "decomp.h"
#include "camera.h"

// Adds two boxes (func_80025304) at `ent`'s position from the points
// func_8002EF38 computed: one around the middle of points 6 and 9, one
// around the middle of points 0, 3, 6 and 9 with half the size.
void func_8002F234(Entity* ent, EntityData* data, func_8002EF38_Point* points) {
    func_80025304_Arg arg;
    s32 x;
    s32 z;
    s32 size;

    arg.unk0 = 2;
    arg.unk1 = 100;
    arg.unk4.half = x = (points[6].v.vx + points[9].v.vx) >> 1;
    arg.unk6.half = (points[6].v.vy + points[9].v.vy) >> 1;
    arg.unk8.half = z = (points[6].v.vz + points[9].v.vz) >> 1;
    size = ApproxDist2d(points[6].v.vx - x, points[6].v.vz - z);
    arg.unkC = 0x400;
    arg.unkA = arg.unkE = size;
    func_80025304(data, ent->matrix.t, &arg);
    arg.unk4.half = ((points[6].v.vx + points[9].v.vx) +
                     (points[0].v.vx + points[3].v.vx)) >>
                    2;
    arg.unk8.half = ((points[6].v.vz + points[9].v.vz) +
                     (points[0].v.vz + points[3].v.vz)) >>
                    2;
    arg.unk6.half = (points[6].v.vy + points[0].v.vy) >> 1;
    arg.unkC = 0x200;
    arg.unkA = arg.unkE = size - (size >> 1);
    func_80025304(data, ent->matrix.t, &arg);
}
