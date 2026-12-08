// SPDX-License-Identifier: AGPL-3.0-or-later

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "decomp.h"
#include "path.h"

void func_80028754(Entity* arg0, Entity* arg1) {
    EntityData* data0 = arg0->data;
    EntityData* data1 = arg1->data;
    s32 value =
        PathStateMeasure(&data0->pathState, &data1->pathState, &data0->target);
    CollisionBox* box = data0->unk3DC;
    s32 width = (box->bounds.max[0] - box->bounds.min[0]) >> 13;
    s32 angle = (((value >> 12) << 10) / width) & 0xFFF;

    if (func_80027E24(
            arg0, arg1,
            box->bounds.min[1] + (width << 12) - (s16)D_8006FE08[angle] * width,
            box->bounds.max[1])) {
        data1->props.slope = angle;
    }
}
